"""只读核对三份 Kontakt 手册：大小、SHA-256、PDF 标记、额外字节与 16 字节共享片段。

默认从仓库根目录的 data/samples 与 data/pdfs 读取；这两个目录不入库。
只用 Python 标准库，不联网、不修改输入文件。
"""

from __future__ import annotations

import argparse
import hashlib
import json
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_SAMPLES = ROOT / "data" / "samples"
DEFAULT_PDFS = ROOT / "data" / "pdfs"

NAMES = (
    "Emotional Viola Manual.pdf",
    "Emotional Cello V.1.5 Manual.pdf",
    "Emotiona_Violin_Manual.pdf",
)


def shared_16(a: bytes, b: bytes) -> bool:
    """判断两个文件的任意位置是否有完全相同的连续 16 字节。"""
    if min(len(a), len(b)) < 16:
        return False
    # a 中任意 16 字节片段必含一个从 9 的倍数位置开始的完整 8 字节串。
    # 对 b 逐字节查找这些短串，命中后用原始字节做完整确认。
    anchors = {a[i:i + 8] for i in range(0, len(a) - 7, 9)}
    for i in range(len(b) - 7):
        if b[i:i + 8] in anchors:
            for start in range(max(0, i - 8), min(i, len(b) - 16) + 1):
                if b[start:start + 16] in a:
                    return True
    return False


def describe(data: bytes) -> dict:
    markers = (b"%PDF-", b"startxref", b"%%EOF", b"endstream")
    return {
        "bytes": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "pdf_markers": {m.decode(): data.count(m) for m in markers},
    }


def compare(original: Path, published: Path) -> dict:
    encrypted = original.read_bytes()
    reference = published.read_bytes()
    # 仅检验长度是否符合一种公开格式。符合不代表已经认定算法或文件版本。
    padding = 16 - len(reference) % 16
    return {
        "filename": original.name,
        "local_mtime": datetime.fromtimestamp(original.stat().st_mtime).astimezone().isoformat(),
        "encrypted": describe(encrypted),
        "published": describe(reference),
        "extra_bytes": len(encrypted) - len(reference),
        "expected_extra_if_padded_plus_256": padding + 256,
        "shares_any_16_consecutive_bytes": shared_16(reference, encrypted),
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("samples", nargs="?", type=Path, default=DEFAULT_SAMPLES,
                        help="包含三份 .pdf.cigoues 密文的目录（默认：data/samples）")
    parser.add_argument("--pdfs", type=Path, default=DEFAULT_PDFS,
                        help="三份官方 PDF 所在目录（默认：data/pdfs）")
    parser.add_argument("--json", type=Path, help="可选：把结果另存为 JSON 文件")
    args = parser.parse_args()
    try:
        results = [compare(args.samples / (name + ".cigoues"), args.pdfs / name) for name in NAMES]
    except OSError as exc:
        parser.error(str(exc))
    text = json.dumps(results, indent=2, ensure_ascii=False)
    print(text)
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(text + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
