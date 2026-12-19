"""候选密钥验证器：用 Windows 自带的 CNG (bcrypt.dll) 做 AES，不依赖第三方库。

已知明文对照的价值在这里体现：
- 最后一块的 PKCS#7 填充是一个不依赖明文的校验（随机密钥通过率约 0.4%）；
- 有原文时再比对若干中间块，全部通过即可确认密钥，并反推首块所需的 IV。
只读取输入文件；解密输出必须显式指定一个新路径，绝不覆盖已有文件。

仅支持 Windows；其它系统会在启动时给出明确提示。
"""

from __future__ import annotations

import argparse
import ctypes
import json
import secrets
import sys
from ctypes import wintypes
from pathlib import Path

TRAILER = 256
BLOCK = 16

if sys.platform != "win32":
    raise SystemExit("verify_key.py 使用 Windows CNG (bcrypt.dll)，只能在 Windows 上运行。")

bcrypt = ctypes.WinDLL("bcrypt.dll")
bcrypt.BCryptOpenAlgorithmProvider.argtypes = [ctypes.POINTER(ctypes.c_void_p), ctypes.c_wchar_p, ctypes.c_wchar_p, wintypes.ULONG]
bcrypt.BCryptSetProperty.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_char_p, wintypes.ULONG, wintypes.ULONG]
bcrypt.BCryptGetProperty.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_void_p, wintypes.ULONG, ctypes.POINTER(wintypes.ULONG), wintypes.ULONG]
bcrypt.BCryptGenerateSymmetricKey.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_void_p), ctypes.c_char_p, wintypes.ULONG, ctypes.c_char_p, wintypes.ULONG, wintypes.ULONG]
_crypt_args = [ctypes.c_void_p, ctypes.c_char_p, wintypes.ULONG, ctypes.c_void_p, ctypes.c_char_p, wintypes.ULONG,
               ctypes.c_char_p, wintypes.ULONG, ctypes.POINTER(wintypes.ULONG), wintypes.ULONG]
bcrypt.BCryptEncrypt.argtypes = _crypt_args
bcrypt.BCryptDecrypt.argtypes = _crypt_args
bcrypt.BCryptDestroyKey.argtypes = [ctypes.c_void_p]
bcrypt.BCryptCloseAlgorithmProvider.argtypes = [ctypes.c_void_p, wintypes.ULONG]

MODE_ECB = "ChainingModeECB".encode("utf-16-le")


def _check(status: int, what: str) -> None:
    if status < 0:  # NTSTATUS，负值表示失败
        raise OSError(f"{what} 失败: NTSTATUS 0x{status & 0xffffffff:08x}")


def xor(a: bytes, b: bytes) -> bytes:
    n = min(len(a), len(b))
    return (int.from_bytes(a[:n], "little") ^ int.from_bytes(b[:n], "little")).to_bytes(n, "little")


class Aes:
    """AES-128/192/256 的 ECB 单块原语；CBC 链接在 Python 里做。"""

    def __init__(self) -> None:
        self.h = ctypes.c_void_p()
        _check(bcrypt.BCryptOpenAlgorithmProvider(ctypes.byref(self.h), "AES", None, 0), "BCryptOpenAlgorithmProvider")
        _check(bcrypt.BCryptSetProperty(self.h, "ChainingMode", MODE_ECB, len(MODE_ECB), 0), "BCryptSetProperty")
        obj_len, cb = wintypes.ULONG(), wintypes.ULONG()
        _check(bcrypt.BCryptGetProperty(self.h, "ObjectLength", ctypes.byref(obj_len), ctypes.sizeof(obj_len),
                                        ctypes.byref(cb), 0), "BCryptGetProperty")
        self.obj_len = obj_len.value

    def __del__(self) -> None:
        h = getattr(self, "h", None)
        if h:
            bcrypt.BCryptCloseAlgorithmProvider(h, 0)
            self.h = ctypes.c_void_p()

    def _crypt(self, key: bytes, data: bytes, encrypt: bool) -> bytes:
        if len(key) not in (16, 24, 32):
            raise ValueError("密钥长度必须是 16/24/32 字节")
        if len(data) % BLOCK or not data:
            raise ValueError("数据长度必须是 16 的非零倍数")
        h_key = ctypes.c_void_p()
        obj = ctypes.create_string_buffer(self.obj_len)
        kb = ctypes.create_string_buffer(bytes(key), len(key))
        _check(bcrypt.BCryptGenerateSymmetricKey(self.h, ctypes.byref(h_key), obj, self.obj_len, kb, len(key), 0),
               "BCryptGenerateSymmetricKey")
        try:
            inp = ctypes.create_string_buffer(bytes(data), len(data))
            out = ctypes.create_string_buffer(len(data))
            done = wintypes.ULONG()
            fn = bcrypt.BCryptEncrypt if encrypt else bcrypt.BCryptDecrypt
            _check(fn(h_key, inp, len(data), None, None, 0, out, len(data), ctypes.byref(done), 0),
                   "BCryptEncrypt" if encrypt else "BCryptDecrypt")
            return out.raw[:done.value]
        finally:
            bcrypt.BCryptDestroyKey(h_key)

    def encrypt_ecb(self, key: bytes, data: bytes) -> bytes:
        return self._crypt(key, data, True)

    def decrypt_ecb(self, key: bytes, data: bytes) -> bytes:
        return self._crypt(key, data, False)

    def cbc_decrypt(self, key: bytes, body: bytes, iv: bytes) -> bytes:
        """P_i = D_K(C_i) XOR C_{i-1}；一次调用解密全部块，再做整体异或。"""
        d = self.decrypt_ecb(key, body)
        return xor(d, iv + body[:-BLOCK])

    def cbc_encrypt(self, key: bytes, padded: bytes, iv: bytes) -> bytes:
        out, prev = [], iv
        for i in range(0, len(padded), BLOCK):
            prev = self.encrypt_ecb(key, xor(padded[i:i + BLOCK], prev))
            out.append(prev)
        return b"".join(out)


def pkcs7_pad(data: bytes) -> bytes:
    k = BLOCK - len(data) % BLOCK
    return data + bytes([k]) * k


def check_candidate(alg: Aes, key: bytes, cipher: bytes, plain: bytes | None = None) -> dict:
    """返回候选密钥的检验结果。padding_ok 不依赖明文；key_confirmed 仅在有明文时给出。"""
    body = cipher[:-TRAILER]
    n = len(body) // BLOCK
    if n < 3 or len(body) % BLOCK:
        raise ValueError("密文结构不符合 16 字节块 + 256 字节尾部")
    idx = sorted({0, 1, n - 2, n - 1})
    dec = alg.decrypt_ecb(key, b"".join(body[i * BLOCK:(i + 1) * BLOCK] for i in idx))
    d = {i: dec[k * BLOCK:(k + 1) * BLOCK] for k, i in enumerate(idx)}
    last_plain = xor(d[n - 1], body[(n - 2) * BLOCK:(n - 1) * BLOCK])
    k = last_plain[-1]
    padding_ok = 1 <= k <= BLOCK and last_plain[BLOCK - k:] == bytes([k]) * k
    result = {"padding_ok": padding_ok, "padding_len": k if padding_ok else None}
    if plain is not None:
        checks = {}
        for i in (1, n - 2):
            if i == 0:
                continue
            checks[f"block_{i}"] = xor(d[i], body[(i - 1) * BLOCK:i * BLOCK]) == plain[i * BLOCK:(i + 1) * BLOCK]
        if padding_ok:
            expected = plain[(n - 1) * BLOCK:n * BLOCK - k] + bytes([k]) * k
            checks["last_block"] = last_plain == expected
            checks["original_length_consistent"] = len(plain) == n * BLOCK - k
        result["plaintext_checks"] = checks
        result["key_confirmed"] = padding_ok and bool(checks) and all(checks.values())
        if result["key_confirmed"]:
            result["iv_hex"] = xor(d[0], plain[:BLOCK]).hex()
    return result


def selftest(alg: Aes, plain: bytes) -> list[dict]:
    """用随机密钥把明文片段做 AES-CBC 加密，确认验证器能认出正确密钥、拒绝错误密钥。"""
    sample = pkcs7_pad(plain[:80] + plain[-48:])
    report = []
    for size in (32, 16):
        key, iv = secrets.token_bytes(size), secrets.token_bytes(BLOCK)
        cipher = alg.cbc_encrypt(key, sample, iv) + secrets.token_bytes(TRAILER)
        original = sample[:len(sample) - sample[-1]]
        good = check_candidate(alg, key, cipher, original)
        bad = check_candidate(alg, secrets.token_bytes(size), cipher, original)
        roundtrip = alg.cbc_decrypt(key, cipher[:-TRAILER], iv) == sample
        report.append({"key_bits": size * 8, "correct_key_confirmed": good.get("key_confirmed"),
                       "iv_recovered": good.get("iv_hex") == iv.hex(), "wrong_key_rejected": not bad.get("key_confirmed"),
                       "roundtrip": roundtrip})
    return report


def parse_hex_bytes(value: str, what: str) -> bytes:
    try:
        return bytes.fromhex(value)
    except ValueError as exc:
        raise SystemExit(f"{what} 不是合法 hex：{exc}") from exc


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("selftest", help="用随机密钥自检验证器")
    p.add_argument("--plain", type=Path, help="任意已知明文文件；省略则使用内置合成数据")

    p = sub.add_parser("check", help="检验一个或一批候选密钥")
    p.add_argument("cipher", type=Path, help=".cigoues 密文")
    p.add_argument("--plain", type=Path, help="对应的已知明文（可选；给出后才可能 key_confirmed）")
    key_group = p.add_mutually_exclusive_group(required=True)
    key_group.add_argument("--key", help="单个密钥，hex")
    key_group.add_argument("--keys-file", type=Path, help="每行一个 hex 密钥")

    p = sub.add_parser("decrypt", help="用已确认的密钥解密到新文件")
    p.add_argument("cipher", type=Path)
    p.add_argument("--key", required=True, help="AES 密钥（hex）")
    p.add_argument("--iv", help="首块 IV（16 字节 hex）。省略则首块无法还原，以 0 占位")
    p.add_argument("--out", type=Path, required=True, help="输出新文件路径（不会覆盖已存在的文件）")

    args = parser.parse_args()
    alg = Aes()

    if args.cmd == "selftest":
        if args.plain:
            try:
                data = args.plain.read_bytes()
            except OSError as exc:
                parser.error(str(exc))
            if len(data) < 128:
                parser.error("--plain 至少需要 128 字节")
        else:
            data = bytes((i * 37 + 11) & 0xFF for i in range(4096))
        print(json.dumps(selftest(alg, data), indent=2))
        return

    try:
        cipher = args.cipher.read_bytes()
    except OSError as exc:
        parser.error(str(exc))
    plain = None
    if args.cmd == "check" and args.plain:
        try:
            plain = args.plain.read_bytes()
        except OSError as exc:
            parser.error(str(exc))

    if args.cmd == "check":
        if args.key is not None:
            keys = [parse_hex_bytes(args.key, "--key")]
        else:
            try:
                keys = [parse_hex_bytes(line.strip(), f"{args.keys_file} 第 {i} 行")
                        for i, line in enumerate(args.keys_file.read_text(encoding="utf-8").splitlines(), 1)
                        if line.strip()]
            except OSError as exc:
                parser.error(str(exc))
        if not keys:
            parser.error("没有可测试的密钥")
        hits = 0
        for key in keys:
            try:
                r = check_candidate(alg, key, cipher, plain)
            except ValueError as exc:
                parser.error(str(exc))
            if r["padding_ok"]:
                hits += 1
                print(json.dumps({"key": key.hex(), **r}, ensure_ascii=False))
        print(json.dumps({"tested": len(keys), "padding_hits": hits, "confirmed_with_plaintext": plain is not None}))
        return

    # decrypt
    key = parse_hex_bytes(args.key, "--key")
    if len(key) not in (16, 24, 32):
        parser.error("--key 必须是 16/24/32 字节")
    if len(cipher) < TRAILER + 3 * BLOCK:
        parser.error("密文过短，不符合“AES 正文 + 256 字节尾部”的结构")
    body = cipher[:-TRAILER]
    if len(body) % BLOCK:
        parser.error("去掉 256 字节尾部后的正文不是 16 字节的倍数")
    if args.iv is not None:
        iv = parse_hex_bytes(args.iv, "--iv")
        if len(iv) != BLOCK:
            parser.error("--iv 必须是 16 字节")
    else:
        iv = bytes(BLOCK)
    padded = alg.cbc_decrypt(key, body, iv)
    k = padded[-1]
    if not 1 <= k <= BLOCK or padded[-k:] != bytes([k]) * k:
        raise SystemExit("解密结果没有合法的 PKCS#7 填充，密钥或 IV 可能不对")
    data = padded[:-k]
    if args.iv is None:
        data = bytes(BLOCK) + data[BLOCK:]  # 首块未知，置零以免误读
    args.out.parent.mkdir(parents=True, exist_ok=True)
    try:
        with args.out.open("xb") as fh:  # x 模式：已存在则拒绝覆盖
            fh.write(data)
    except FileExistsError:
        parser.error(f"输出文件已存在，拒绝覆盖：{args.out}")
    except OSError as exc:
        parser.error(f"写入输出文件失败：{exc}")
    report = {"written": str(args.out), "bytes": len(data), "first_block_recovered": args.iv is not None}
    if args.iv is None:
        report["warning"] = "未提供 --iv，首块 16 字节以 0 占位"
    print(json.dumps(report, ensure_ascii=False))


if __name__ == "__main__":
    main()
