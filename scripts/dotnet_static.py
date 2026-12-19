"""纯字节级静态解析 .NET 程序集：PE 头、COR20 头、元数据流、#Strings / #US 堆。

只用 Python 标准库读取文件字节；不加载程序集、不调用任何 .NET/反射 API、不执行目标代码。
"""

import argparse
import json
import struct
from pathlib import Path


def u16(b, o): return struct.unpack_from("<H", b, o)[0]
def u32(b, o): return struct.unpack_from("<I", b, o)[0]


def parse_pe(b):
    if b[:2] != b"MZ":
        raise ValueError("不是 MZ 文件")
    pe = u32(b, 0x3C)
    if b[pe:pe + 4] != b"PE\0\0":
        raise ValueError("没有 PE 签名")
    machine, nsec = u16(b, pe + 4), u16(b, pe + 6)
    opt = pe + 24
    magic = u16(b, opt)
    ddir = opt + (96 if magic == 0x10B else 112)
    sections = []
    sec = opt + u16(b, pe + 20)
    for i in range(nsec):
        o = sec + i * 40
        name = b[o:o + 8].rstrip(b"\0").decode("latin1")
        vsize, va, rsize, roff = struct.unpack_from("<IIII", b, o + 8)
        sections.append((name, va, max(vsize, rsize), roff, rsize))
    return {
        "machine": {0x14C: "x86", 0x8664: "x64", 0x1C0: "arm", 0xAA64: "arm64"}.get(machine, hex(machine)),
        "pe32plus": magic == 0x20B,
        "com_descriptor": struct.unpack_from("<II", b, ddir + 14 * 8),
        "sections": sections,
    }


def rva_to_off(sections, rva):
    for name, va, size, roff, rsize in sections:
        if va <= rva < va + size:
            return roff + (rva - va)
    raise ValueError(f"RVA {rva:#x} 不在任何节内")


def read_com(b, sections, rva):
    o = rva_to_off(sections, rva)
    cb, maj, minr, md_rva, md_size, flags, ep = struct.unpack_from("<IHHIIII", b, o)
    return {"size": cb, "runtime": f"{maj}.{minr}", "metadata_rva": md_rva, "metadata_size": md_size,
            "flags": flags, "ilonly": bool(flags & 1), "entrypoint_token_or_rva": hex(ep)}


def read_metadata(b, sections, rva, size):
    o = rva_to_off(sections, rva)
    if u32(b, o) != 0x424A5342:
        raise ValueError("没有 BSJB 元数据签名")
    vlen = u32(b, o + 12)
    version = b[o + 16:o + 16 + vlen].rstrip(b"\0").decode("latin1")
    p = o + 16 + vlen
    flags, nstreams = u16(b, p), u16(b, p + 2)
    p += 4
    streams = {}
    for _ in range(nstreams):
        off, sz = u32(b, p), u32(b, p + 4)
        q = p + 8
        name = b[q:b.index(b"\0", q)].decode("latin1")
        q += len(name) + 1
        q = (q + 3) & ~3
        streams[name] = (o + off, sz)
        p = q
    return version, streams


def us_strings(heap):
    """#US 堆：压缩长度 + UTF-16LE，偶数标志位表示含非 ASCII。"""
    out, i = [], 0
    while i < len(heap):
        start = i
        first = heap[i]
        if first == 0:
            i += 1
            continue
        if first & 0x80 == 0:
            length, i = first, i + 1
        elif first & 0xC0 == 0x80:
            length, i = ((first & 0x3F) << 8) | heap[i + 1], i + 2
        else:
            length, i = ((first & 0x1F) << 24) | (heap[i + 1] << 16) | (heap[i + 2] << 8) | heap[i + 3], i + 4
        raw = heap[i:i + length]
        if length and heap[i + length - 1] == 1 and length % 2 == 1:  # 末尾 1 表示含特殊字符
            raw = heap[i:i + length - 1]
        out.append({"offset": start, "text": raw.decode("utf-16-le", "replace")})
        i += length
    return out


def strings_heap(heap):
    return [s.decode("utf-8", "replace") for s in heap.split(b"\0") if s]


INTERESTING = ("aes", "rijndael", "rsa", "random", "crypto", "key", "iv", "cipher", "encrypt", "decrypt",
               "sha", "md5", "base64", "readme", "html", "tor", "btc", "bitcoin", "wallet", "extension",
               "getstring", "getbytes", "tickcount", "datetime", "guid", "path", "file", "stream", "padding",
               "mode", "block", "transform", "create", "import", "export", "modulus", "parameter", "xml",
               "environment", "machine", "user", "directory", "process", "window", "service", "shadow", "vss",
               "delete", "command", "cmd", "powershell", "shell", "registry", "encoding", "convert", "memory",
               "marshal", "delegate", "reflection", "assembly", "module", "resource", "gzip", "deflate", "zip")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("path", type=Path, help="待解析的 PE/.NET 文件（只读；不会加载或执行）")
    parser.add_argument("--all-strings", action="store_true", help="打印完整 #Strings 堆（默认只显示前 60 项）")
    parser.add_argument("--max-us", type=int, default=400, help="最多输出的 #US 字符串条数（默认：400）")
    args = parser.parse_args()
    if args.max_us < 0:
        parser.error("--max-us 不能为负数")
    try:
        b = args.path.read_bytes()
    except OSError as exc:
        parser.error(f"读取输入失败：{exc}")

    info = {"file": str(args.path), "bytes": len(b)}
    try:
        pe = parse_pe(b)
    except ValueError as exc:
        raise SystemExit(f"{exc}；前 64 字节: {b[:64].hex()}")
    info.update({"machine": pe["machine"], "pe32plus": pe["pe32plus"],
                 "sections": [f"{n} va={va:#x} size={sz}" for n, va, sz, _, _ in pe["sections"]]})
    rva, size = pe["com_descriptor"]
    if not rva:
        info["dotnet"] = None
        print(json.dumps(info, ensure_ascii=False, indent=1))
        return
    com = read_com(b, pe["sections"], rva)
    info["cor20"] = com
    version, streams = read_metadata(b, pe["sections"], com["metadata_rva"], com["metadata_size"])
    info["runtime_version"] = version
    info["streams"] = {k: v[1] for k, v in streams.items()}
    heap = lambda name: b[streams[name][0]:streams[name][0] + streams[name][1]] if name in streams else b""
    names = strings_heap(heap("#Strings"))
    info["strings_count"] = len(names)
    interesting = sorted({s for s in names if any(k in s.lower() for k in INTERESTING)})
    info["strings_interesting"] = interesting
    info["strings_sample"] = names[:60] if not args.all_strings else names
    us = us_strings(heap("#US"))
    info["us_count"] = len(us)
    info["us_strings"] = us[:args.max_us]
    print(json.dumps(info, ensure_ascii=False, indent=1))


if __name__ == "__main__":
    main()
