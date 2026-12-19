"""用公开泄露的 Magniber RSA 私钥（NTT SH-SOC 研究仓库，2023 年 locker）尝试解封本地 trailer。

只做 RSA 私钥运算与结构检查，不运行任何样本；私钥文件只从 GitHub 公开仓库下载，
保存在本地 data/ntt-keys（已在 .gitignore 中排除，请勿把私钥文件提交到仓库）。
对每个 trailer 测试 c 的两种字节序，结果按 PKCS#1 v1.5 type 2 检查：
    00 02 ‖ 非零填充(>=8 字节) ‖ 00 ‖ M   ，M = key(16) ‖ IV(16) 位于块末尾 32 字节
"""

from __future__ import annotations

import argparse
import hashlib
import json
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_KEYS = ROOT / "data" / "ntt-keys"
DEFAULT_SAMPLES = ROOT / "data" / "samples"

API = "https://api.github.com/repos/NTTSH-SOC/Threat_Research/contents/Magniber/keys"
HEADERS = {"User-Agent": "magniber-recovery-research", "Accept": "application/vnd.github+json"}
HASHAREZADE_N = "c6c2f73c03463d1b4e3ea903bb4d3a6ccbf388cf535b43cb7517978a73c6880146bacd6569bfef20f00ab2a7996d3c87f1a52194c1531f8cb6693d7ed0d4a4ba63d1378e0faf4bb5714e58d07e64a02f4d1643fa9f5119b3995d7c7d66e06206d3cd1c63765e256484a1dc1e0984e676e348aaa7c366e2289f3c81645b6a043d92e7bfe96539c3f653fa70961115a5507576e73194537ce65abb75197a6f213be0db42cb9fc7d2048070e883d5351ea740efd6428c2e5edef0c951fe800f6b0b16133e2bf1e212d9588b184777b22f8353d6a9749918e2ec1436d16abd5c0077ae7f52267be90402a8e11253506cb8342dda11bdc6c4b7d91902169b32b41f15"


# ---------- 极简 DER 解析（只用标准库） ----------
def der_read(buf: bytes, pos: int):
    tag = buf[pos]
    pos += 1
    length = buf[pos]
    pos += 1
    if length & 0x80:
        k = length & 0x7F
        length = int.from_bytes(buf[pos:pos + k], "big")
        pos += k
    return tag, buf[pos:pos + length], pos + length


def der_int(buf: bytes) -> int:
    return int.from_bytes(buf, "big") if buf else 0


def parse_rsa_private_key(data: bytes):
    """支持 PKCS#1 RSAPrivateKey 与 PKCS#8 PrivateKeyInfo。返回 (n, e, d)。"""
    tag, body, _ = der_read(data, 0)
    if tag != 0x30:
        raise ValueError("不是 SEQUENCE")
    pos = 0
    fields = []
    while pos < len(body) and len(fields) < 4:
        t, v, pos = der_read(body, pos)
        fields.append((t, v))
    version = der_int(fields[0][1])
    if version == 0 and fields[1][0] == 0x02:          # PKCS#1
        n, e, d = der_int(fields[1][1]), der_int(fields[2][1]), der_int(fields[3][1])
        return n, e, d
    # PKCS#8：SEQUENCE { version, AlgorithmIdentifier SEQUENCE, OCTET STRING privateKey }
    pos = 0
    _t, _v, pos = der_read(body, pos)                   # version
    t, v, pos = der_read(body, pos)                     # algorithm
    if t != 0x30:
        raise ValueError("PKCS#8 结构异常")
    t, v, pos = der_read(body, pos)
    if t != 0x04:
        raise ValueError("PKCS#8 缺少 privateKey OCTET STRING")
    return parse_rsa_private_key(v)


# ---------- 拉取公开私钥 ----------
def fetch_keys(dest: Path):
    dest.mkdir(parents=True, exist_ok=True)
    req = urllib.request.Request(API, headers=HEADERS)
    with urllib.request.urlopen(req, timeout=60) as r:
        listing = json.loads(r.read())
    files = [it for it in listing if it.get("name", "").endswith(".der")]
    report = []
    for it in files:
        target = dest / it["name"]
        if not target.exists():
            req = urllib.request.Request(it["download_url"], headers={"User-Agent": HEADERS["User-Agent"]})
            with urllib.request.urlopen(req, timeout=60) as r:
                target.write_bytes(r.read())
        report.append(it["name"])
    return report


# ---------- 结构检查 ----------
def looks_like_pkcs1_v15_type2(block: bytes) -> bool:
    if len(block) != 256 or block[0] != 0 or block[1] != 2:
        return False
    try:
        sep = block.index(0, 2)
    except ValueError:
        return False
    return sep >= 10 and (256 - sep - 1) in (32, 48)   # key‖IV 为 32 字节（AES-128）或 48 字节（AES-256）


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("samples", nargs="?", type=Path, default=DEFAULT_SAMPLES,
                        help="包含 .cigoues 密文的目录（默认：data/samples）")
    parser.add_argument("--keys", type=Path, default=DEFAULT_KEYS,
                        help="本地 .der 私钥目录（默认：data/ntt-keys）")
    parser.add_argument("--fetch", action="store_true", help="从 GitHub 公开仓库下载私钥文件")
    parser.add_argument("--save-moduli", type=Path, help="把全部模数写成 JSON（供与样本提取的模数比对）")
    args = parser.parse_args()

    try:
        sample_paths = sorted(args.samples.glob("*.cigoues"))
    except OSError as exc:
        parser.error(str(exc))
    if not sample_paths:
        parser.error(f"{args.samples} 中没有 .cigoues 文件（请把本地密文放到 data/samples）")

    if args.fetch or not any(args.keys.glob("*.der")):
        try:
            names = fetch_keys(args.keys)
        except Exception as exc:  # noqa: BLE001
            parser.error(f"下载公开私钥失败：{exc}（可手动下载 .der 到 {args.keys}）")
        print(f"已下载/确认 {len(names)} 个私钥文件")

    keys, moduli = [], {}
    for path in sorted(args.keys.glob("*.der")):
        try:
            n, e, d = parse_rsa_private_key(path.read_bytes())
        except Exception as exc:  # noqa: BLE001
            print(f"解析失败 {path.name}: {exc}")
            continue
        keys.append({"file": path.name, "n": n, "e": e, "d": d, "bits": n.bit_length()})
        moduli.setdefault(f"{n:064x}", []).append(path.name)

    print(json.dumps({"keys_parsed": len(keys), "bits": sorted({k['bits'] for k in keys}),
                      "e_values": sorted({k['e'] for k in keys}),
                      "distinct_moduli": len(moduli),
                      "contains_hasherezade_modulus": HASHAREZADE_N in moduli}, ensure_ascii=False))
    if args.save_moduli:
        args.save_moduli.parent.mkdir(parents=True, exist_ok=True)
        args.save_moduli.write_text(json.dumps(sorted(moduli), indent=0) + "\n", encoding="utf-8")

    hits = []
    tested = 0
    for sample in sample_paths:
        trailer = sample.read_bytes()[-256:]
        for k in keys:
            for order in ("big", "little"):
                c = int.from_bytes(trailer if order == "big" else trailer[::-1], "big")
                if c >= k["n"]:
                    continue
                tested += 1
                m = pow(c, k["d"], k["n"]).to_bytes(256, "big")
                for m_order, block in (("big", m), ("little", m[::-1])):
                    if looks_like_pkcs1_v15_type2(block):
                        sep = block.index(0, 2)
                        hits.append({"sample": sample.name, "key_file": k["file"], "c_order": order, "m_order": m_order,
                                     "tail_hex": block[sep + 1:].hex()})
    print(json.dumps({"rsa_operations": tested, "structural_hits": hits}, ensure_ascii=False, indent=1))


if __name__ == "__main__":
    main()
