"""静态解析 Stage1 使用的 ROR13 API 哈希，并映射到本机 Windows DLL 的导出名。

哈希方案（由 blob+0x08 的解析器还原，已对 10 个调用点全部唯一命中）：

    module_part = ror13(UTF-16LE(module name) + b"\\0\\0", fold_ascii_upper=True)
                  # 按 UNICODE_STRING.MaximumLength 的字节数循环；每个 >= 0x61 的字节减 0x20
    name_part   = ror13(ASCII export name + b"\\0")
                  # 循环到 NUL，且 NUL 字节本身也参与旋转和累加；导出名不做大小写折叠
    hash        = (module_part + name_part) & 0xFFFFFFFF
    ROR13 step  : h = (h >> 13 | h << 19) + byte      (32-bit wrap)

输入是 evidence/ida/stage1_hashes.json（[[call_offset, hash], ...]，由 IDA 静态收集）。
只读取本机干净 Windows DLL 的导出表；不运行任何样本。
"""

from __future__ import annotations

import argparse
import json
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_HASHES = ROOT / "evidence" / "ida" / "stage1_hashes.json"

MODULES = ["ntdll.dll", "kernel32.dll", "KernelBase.dll", "advapi32.dll", "msvcrt.dll", "user32.dll",
           "shell32.dll", "ole32.dll", "oleaut32.dll", "shlwapi.dll", "wininet.dll", "winhttp.dll",
           "ws2_32.dll", "crypt32.dll", "bcrypt.dll", "cryptbase.dll", "rpcrt4.dll", "sechost.dll",
           "imagehlp.dll", "version.dll", "mpr.dll", "psapi.dll", "iphlpapi.dll", "wintrust.dll",
           "ucrtbase.dll", "gdi32.dll", "imm32.dll", "mscoree.dll", "oleacc.dll", "apphelp.dll",
           "cryptsp.dll", "bcryptprimitives.dll", "combase.dll", "msvcp_win.dll", "setupapi.dll"]


def default_system32() -> Path:
    windows = os.environ.get("SystemRoot") or os.environ.get("WINDIR") or r"C:\Windows"
    return Path(windows) / "System32"


def ror13(data: bytes, fold_ascii_upper: bool = False) -> int:
    h = 0
    for b in data:
        h = ((h >> 13) | (h << 19)) & 0xFFFFFFFF
        if fold_ascii_upper and b >= 0x61:
            b -= 0x20
        h = (h + b) & 0xFFFFFFFF
    return h


def u16(d: bytes, o: int) -> int:
    return struct.unpack_from("<H", d, o)[0]


def u32(d: bytes, o: int) -> int:
    return struct.unpack_from("<I", d, o)[0]


def pe_exports(path: Path) -> list[tuple[str, int]]:
    d = path.read_bytes()
    pe = u32(d, 0x3C)
    assert d[pe:pe + 4] == b"PE\0\0", path
    coff = pe + 4
    nsec = u16(d, coff + 2)
    optsize = u16(d, coff + 16)
    opt = coff + 20
    p64 = u16(d, opt) == 0x20B
    dd = opt + (112 if p64 else 96)
    exp_rva = u32(d, dd)
    if not exp_rva:
        return []
    secs = []
    so = opt + optsize
    for i in range(nsec):
        vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", d, so + 40 * i + 8)
        secs.append((vaddr, max(vsize, rsize), raddr))

    def r2o(rva: int) -> int:
        for va, sz, ra in secs:
            if va <= rva < va + sz:
                return rva - va + ra
        raise ValueError(hex(rva))

    eo = r2o(exp_rva)
    _nfun, nnames, _afun, anames, aords = struct.unpack_from("<IIIII", d, eo + 0x14)
    no, oo = r2o(anames), r2o(aords)
    out = []
    for i in range(nnames):
        off = r2o(u32(d, no + 4 * i))
        end = d.index(b"\0", off)
        out.append((d[off:end].decode("latin1"), u16(d, oo + 2 * i)))
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--hashes", type=Path, default=DEFAULT_HASHES,
                        help="IDA 收集的调用点/哈希 JSON（默认：evidence/ida/stage1_hashes.json）")
    parser.add_argument("--system32", type=Path, default=default_system32(),
                        help="包含 Windows DLL 的目录（默认：%%SystemRoot%%\\System32）")
    parser.add_argument("--out", type=Path, help="可选：把映射写入该文本文件；默认只打印到 stdout")
    args = parser.parse_args()

    try:
        pairs = json.loads(args.hashes.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        parser.error(f"读取 {args.hashes} 失败：{exc}")
    if not args.system32.is_dir():
        parser.error(f"System32 目录不存在：{args.system32}（本脚本需要 Windows 系统 DLL）")

    by_hash: dict[int, list[int]] = {}
    for off, h in pairs:
        by_hash.setdefault(h, []).append(off)
    print(f"{len(pairs)} resolve sites, {len(by_hash)} distinct hashes")

    table: dict[int, list[str]] = {}
    n_names = 0
    for m in MODULES:
        p = args.system32 / m
        if not p.exists():
            continue
        try:
            mh = ror13(m.encode("utf-16-le") + b"\0\0", fold_ascii_upper=True)
            for name, _ord in pe_exports(p):
                n_names += 1
                table.setdefault((mh + ror13(name.encode() + b"\0")) & 0xFFFFFFFF, []).append(f"{m}.{name}")
        except Exception as e:  # noqa: BLE001 - 单个 DLL 解析失败时继续其它 DLL
            print("skip", m, e, file=sys.stderr)
    print(f"{n_names} export names hashed")

    lines = []
    unresolved = []
    for h, offs in sorted(by_hash.items(), key=lambda kv: kv[1][0]):
        names = table.get(h)
        locs = ", ".join(f"+{o:05X}" for o in offs)
        if names:
            lines.append(f"0x{h:08X}  {', '.join(sorted(set(names)))}   [{locs}]")
        else:
            lines.append(f"0x{h:08X}  ???  [{locs}]")
            unresolved.append(h)
    txt = "\n".join(lines) + "\n"
    print(txt, end="")
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(txt, encoding="utf-8")
    print("unresolved:", [hex(h) for h in unresolved])
    return 1 if unresolved else 0


if __name__ == "__main__":
    sys.exit(main())
