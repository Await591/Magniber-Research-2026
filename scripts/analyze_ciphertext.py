"""只读分析三份 .cigoues 密文的密码结构。只用 Python 标准库，不联网，不改写输入。

检验：长度与填充、首尾十六进制、正文前 1 MiB 与尾部 256 字节的熵、对齐块碰撞（ECB 迹象）、
逐字节异或后的“密钥流”是否重复（弱流密码迹象）、跨文件是否复用密钥流或 IV。
符合某项检验只说明“存在这种迹象”，不等于已认定算法。
"""

from __future__ import annotations

import argparse
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_SAMPLES = ROOT / "data" / "samples"
DEFAULT_PDFS = ROOT / "data" / "pdfs"

NAMES = (
    "Emotional Viola Manual.pdf",
    "Emotional Cello V.1.5 Manual.pdf",
    "Emotiona_Violin_Manual.pdf",
)
TRAILER = 256
BLOCK = 16
RANDOM_EQUAL = 1 / 256  # 两个无关字节相等的概率
ENTROPY_PREFIX = 1 << 20  # 正文熵只取前 1 MiB，避免把整份大文件反复传入 Python 循环


def entropy(data: bytes) -> float:
    n = len(data)
    if not n:
        return 0.0
    counts = [0] * 256
    for x in data:
        counts[x] += 1
    return -sum(c / n * math.log2(c / n) for c in counts if c)


def hexdump(data: bytes, base: int, width: int = 16) -> list[str]:
    lines = []
    for i in range(0, len(data), width):
        chunk = data[i:i + width]
        asc = "".join(chr(x) if 32 <= x < 127 else "." for x in chunk)
        lines.append(f"{base + i:08x}  {chunk.hex(' '):<{width * 3}}  {asc}")
    return lines


def xor_bytes(a: bytes, b: bytes) -> bytes:
    n = min(len(a), len(b))
    if not n:
        return b""
    value = int.from_bytes(a[:n], "little") ^ int.from_bytes(b[:n], "little")
    return value.to_bytes(n, "little")


def equal_fraction(a: bytes, b: bytes) -> float | None:
    n = min(len(a), len(b))
    if not n:
        return None
    return xor_bytes(a, b).count(0) / n


def lag_repeats(stream: bytes, max_lag: int, window: int) -> list[dict]:
    """密钥流在间隔 lag 处字节相等的比例；只报告明显高于随机(1/256)的 lag。"""
    w = stream[:window]
    hits = []
    for lag in range(1, max_lag):
        n = len(w) - lag
        diff = (int.from_bytes(w[:n], "little") ^ int.from_bytes(w[lag:], "little")).to_bytes(n, "little")
        frac = diff.count(0) / n
        if frac > 0.05:
            hits.append({"lag": lag, "equal_fraction": round(frac, 4)})
    return hits


def aligned_blocks(data: bytes) -> set[bytes]:
    return {data[i:i + BLOCK] for i in range(0, len(data) - BLOCK + 1, BLOCK)}


def analyze(name: str, c: bytes, p: bytes) -> dict:
    body = c[:-TRAILER]
    trailer = c[-TRAILER:]
    pad = BLOCK - len(p) % BLOCK
    # 若是逐字节异或或流密码，这个差值就是密钥流；若是 AES-CBC，它应是杂乱无章的。
    stream = xor_bytes(c, p)
    return {
        "file": name,
        "cipher_bytes": len(c),
        "plain_bytes": len(p),
        "extra_bytes": len(c) - len(p),
        "pkcs7_padding_expected": pad,
        "body_multiple_of_16": len(body) % BLOCK == 0,
        "cipher_head_hex": c[:32].hex(),
        "plain_head_hex": p[:32].hex(),
        "cipher_last_block_before_trailer_hex": body[-BLOCK:].hex(),
        "trailer_hexdump": hexdump(trailer, len(body)),
        "trailer_entropy_bits_per_byte": round(entropy(trailer), 4),
        "trailer_entropy_per_32_bytes": [round(entropy(trailer[i:i + 32]), 3) for i in range(0, TRAILER, 32)],
        "trailer_zero_bytes": trailer.count(0),
        "body_entropy_bits_per_byte": round(entropy(body[:ENTROPY_PREFIX]), 4),
        "aligned_block_collisions_plain_vs_cipher": len(aligned_blocks(p) & aligned_blocks(body)),
        "stream_lag_repeats": lag_repeats(stream, 8192, 16384),
        "stream_equal_fraction_lag_16": round(equal_fraction(stream, stream[16:]), 5),
        "stream_entropy_bits_per_byte": round(entropy(stream[:ENTROPY_PREFIX]), 4),
    }


def cross_file(data: dict[str, tuple[bytes, bytes]]) -> list[dict]:
    out = []
    for i in range(len(NAMES)):
        for j in range(i + 1, len(NAMES)):
            ci, pi = data[NAMES[i]]
            cj, pj = data[NAMES[j]]
            ki, kj = xor_bytes(ci, pi), xor_bytes(cj, pj)
            out.append({
                "pair": [NAMES[i], NAMES[j]],
                "plain_first_16_equal": pi[:BLOCK] == pj[:BLOCK],
                "cipher_first_16_equal": ci[:BLOCK] == cj[:BLOCK],
                "plain_first_16_hex": [pi[:BLOCK].hex(), pj[:BLOCK].hex()],
                "cipher_first_16_hex": [ci[:BLOCK].hex(), cj[:BLOCK].hex()],
                # 同一密钥流（同密钥同 IV 的 CTR/OFB，或同密钥固定明文）时接近 1；随机约 0.0039
                "stream_equal_fraction": round(equal_fraction(ki, kj), 5),
                "stream_equal_fraction_first_4096": round(equal_fraction(ki[:4096], kj[:4096]), 5),
                "cipher_trailer_equal_fraction": round(equal_fraction(ci[-TRAILER:], cj[-TRAILER:]), 5),
            })
    return out


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("samples", nargs="?", type=Path, default=DEFAULT_SAMPLES,
                        help="包含三份 .pdf.cigoues 密文的目录（默认：data/samples）")
    parser.add_argument("--pdfs", type=Path, default=DEFAULT_PDFS,
                        help="三份官方 PDF 所在目录（默认：data/pdfs）")
    parser.add_argument("--json", type=Path, help="同时把完整结果写成 JSON")
    args = parser.parse_args()
    try:
        data = {n: ((args.samples / (n + ".cigoues")).read_bytes(), (args.pdfs / n).read_bytes()) for n in NAMES}
    except OSError as exc:
        parser.error(str(exc))

    per_file = [analyze(n, c, p) for n, (c, p) in data.items()]
    cross = cross_file(data)

    print(f"参考值：两个无关字节的相等概率约 {RANDOM_EQUAL:.4f}；随机数据熵接近 8.0 bits/byte\n")
    for r in per_file:
        print(f"== {r['file']}")
        for key, value in r.items():
            if key == "file":
                continue
            if key == "trailer_hexdump":
                print("  trailer_hexdump:")
                for line in value:
                    print("    " + line)
            else:
                print(f"  {key}: {value}")
        print()
    print("== cross_file")
    for item in cross:
        print(json.dumps(item, ensure_ascii=False, indent=2))

    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps({"per_file": per_file, "cross_file": cross},
                                        ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
