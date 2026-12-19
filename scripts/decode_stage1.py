"""复现 MSI 载荷 DLL 的第一阶段解码（纯字节变换，不运行样本）。

静态分析得到的解码循环（入口 tptp4b6571 → 0x180001507 → 0x1800012CC）：
    rsi = 返回地址 = ImageBase + 0x178F
    src = rsi + 0x86A8C           ; = ImageBase + 0x8821B
    for i in 0..0xB233:
        out[i] = src[i] ^ out[i-1] ^ 0xC2      (out[-1] = 0)
    写入 NtAllocateVirtualMemory 申请的 0x122C4D 字节 RWX 缓冲区，然后 call 进去。

输入是 MalwareBazaar 样本归档解压出的 DLL（不入库）。请把文件放在隔离目录并保持 .bin 扩展名，
不要运行、双击或用任何方式加载它。
"""

from __future__ import annotations

import argparse
import hashlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_INPUT = ROOT / "data" / "malware" / "magniber_payload_14dbcc8f.bin"
DEFAULT_OUTPUT = ROOT / "data" / "malware" / "decoded_stage1.bin"

RET_ADDR_RVA = 0x178F
DISP = 0x86A8C
SRC_RVA = RET_ADDR_RVA + DISP  # 0x8821B
LENGTH = 0xB234
XOR_CONST = 0xC2


def sections(b: bytes) -> list[tuple[str, int, int, int, int]]:
    if b[:2] != b"MZ":
        raise ValueError("不是 MZ/PE 文件")
    pe = struct.unpack_from("<I", b, 0x3C)[0]
    if b[pe:pe + 4] != b"PE\x00\x00":
        raise ValueError("缺少 PE 签名")
    nsec = struct.unpack_from("<H", b, pe + 6)[0]
    opt = pe + 24
    sec = opt + struct.unpack_from("<H", b, pe + 20)[0]
    out = []
    for i in range(nsec):
        o = sec + i * 40
        name = b[o:o + 8].rstrip(b"\0").decode("latin1")
        vsize, va, rsize, roff = struct.unpack_from("<IIII", b, o + 8)
        out.append((name, va, vsize, roff, rsize))
    return out


def rva_to_off(secs: list[tuple[str, int, int, int, int]], rva: int) -> int:
    for name, va, vsize, roff, rsize in secs:
        if va <= rva < va + max(vsize, rsize):
            return roff + (rva - va)
    raise ValueError(f"RVA {rva:#x} 不在任何节内")


def decode(src: bytes) -> bytes:
    out = bytearray(len(src))
    prev = 0
    for i, c in enumerate(src):
        prev = c ^ prev ^ XOR_CONST
        out[i] = prev
    return bytes(out)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("dll", nargs="?", type=Path, default=DEFAULT_INPUT,
                    help="MalwareBazaar 归档中解压出的载荷 DLL（已改名为 .bin；默认：data/malware/magniber_payload_14dbcc8f.bin）")
    ap.add_argument("--out", type=Path, default=DEFAULT_OUTPUT,
                    help="解码后的 Stage1 输出路径（默认：data/malware/decoded_stage1.bin）")
    ap.add_argument("--preblob-out", type=Path, default=None,
                    help="源数据之前非零区域的输出路径（默认与 --out 同目录的 stage1_preblob.bin）")
    args = ap.parse_args()
    try:
        b = args.dll.read_bytes()
        secs = sections(b)
        off = rva_to_off(secs, SRC_RVA)
    except (OSError, ValueError, struct.error) as exc:
        ap.error(f"无法读取或解析输入：{exc}")
    if off + LENGTH > len(b):
        ap.error(f"输入文件过短：需要偏移 {off + LENGTH:#x}，实际 {len(b):#x}")
    src = b[off:off + LENGTH]
    blob = decode(src)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(blob)
    # 附带：数据区里位于源之前的 0x873F6..0x8821B 也是非零，单独存一份看看是什么
    try:
        pre_off = rva_to_off(secs, 0x873F6)
    except ValueError:
        pre_off = off
    pre = b[pre_off:off]
    pre_out = args.preblob_out or args.out.with_name("stage1_preblob.bin")
    pre_out.parent.mkdir(parents=True, exist_ok=True)
    pre_out.write_bytes(pre)
    print(f"src file offset {off:#x}, len {LENGTH:#x}, decoded sha256 {hashlib.sha256(blob).hexdigest()}")
    print(f"first 64 bytes: {blob[:64].hex()}")
    print(f"pre-blob ({len(pre)} bytes) sha256 {hashlib.sha256(pre).hexdigest()} first 64: {pre[:64].hex()}")
    print(f"saved {args.out} and {pre_out}")


if __name__ == "__main__":
    main()
