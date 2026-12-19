"""静态检查 decoded_stage1.bin 尾部（0x4A5D+）与 stage1_preblob.bin。

只对文件做字节变换、正则与熵统计，不执行任何样本代码。
默认读取 data/malware 下的解码派生文件；这些文件不入库，先用 decode_stage1.py 生成。
"""

from __future__ import annotations

import argparse
import collections
import math
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_STAGE1 = ROOT / "data" / "malware" / "decoded_stage1.bin"
DEFAULT_PREBLOB = ROOT / "data" / "malware" / "stage1_preblob.bin"
DEFAULT_OUTER = ROOT / "data" / "malware" / "magniber_payload_14dbcc8f.bin"


def chain(src: bytes) -> bytes:
    out = bytearray(len(src))
    prev = 0
    for i, x in enumerate(src):
        v = (x ^ prev ^ 0xC2) & 0xFF
        out[i] = v
        prev = v
    return bytes(out)


def inspect_stage1(s: bytes) -> None:
    print("decoded_stage1 len", len(s), hex(len(s)))
    for kw in [b"regsvr32", b"fodhelper", b"compmgmt", b"scrobj", b"http", b"README",
               b"gdecwhw", b"WScript", b"ActiveXObject", b"GetObject", b"public", b"Users"]:
        pos = [hex(m.start()) for m in re.finditer(re.escape(kw), s, re.I)]
        print(f"{kw.decode():16s} {pos[:12]}")

    print("\n--- printable strings in 0x4A5D..end ---")
    reg = s[0x4A5D:]
    for m in re.finditer(rb"[\x20-\x7e]{8,}", reg):
        txt = m.group()[:180].decode("latin1")
        print(f"{0x4A5D + m.start():06x}: {txt}")

    print("\n--- UTF-16LE strings in 0x4A5D..end ---")
    for m in re.finditer(rb"(?:[\x20-\x7e]\x00){6,}", reg):
        txt = m.group().decode("utf-16-le")[:180]
        print(f"{0x4A5D + m.start():06x}: {txt}")

    # Entropy profile in 512-byte windows across stage1
    print("\n--- stage1 entropy windows (nonzero high entropy / text regions) ---")
    for off in range(0, len(s), 512):
        w = s[off:off + 512]
        c = collections.Counter(w)
        H = -sum(n / len(w) * math.log2(n / len(w)) for n in c.values())
        pr = sum(32 <= b < 127 or b in (9, 10, 13) for b in w) / len(w)
        print(f"{off:05x} H={H:5.2f} printable={pr:4.2f} {w[:12].hex(' ')}")


def inspect_preblob(p: bytes, outer: bytes | None) -> None:
    print("\n--- preblob ---")
    print("preblob len", len(p), hex(len(p)))
    print("head", p[:64].hex(" "))
    print("tail", p[-48:].hex(" "))
    # 检查 preblob 套用同一链式公式后是否出现 MZ/常见函数头
    dec = chain(p)
    for sig in (b"MZ", b"\x48\x89", b"\xe9"):
        print("preblob", "chain-decoded starts", sig, dec[:16].hex(" "), "count", dec.count(sig))
    if outer is not None:
        print("outer len", len(outer), hex(len(outer)))
        # decoded_stage1 的源数据位于外层文件偏移 0x8761B，长度 0xB234
        print("src end offset", hex(0x8761B + 0xB234), "outer len", hex(len(outer)))
        print("preblob offset range?", hex(0x873F6), hex(0x873F6 + len(p)))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--stage1", type=Path, default=DEFAULT_STAGE1)
    ap.add_argument("--preblob", type=Path, default=DEFAULT_PREBLOB)
    ap.add_argument("--outer", type=Path, default=DEFAULT_OUTER,
                    help="原始外层 DLL（.bin）；文件不存在时跳过相关检查")
    args = ap.parse_args()
    try:
        inspect_stage1(args.stage1.read_bytes())
        preblob = args.preblob.read_bytes()
    except OSError as exc:
        ap.error(f"读取失败：{exc}（请先运行 decode_stage1.py 生成派生文件）")
    outer = args.outer.read_bytes() if args.outer.exists() else None
    inspect_preblob(preblob, outer)


if __name__ == "__main__":
    main()
