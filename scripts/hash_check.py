"""早期探索：枚举模块名编码、大小写折叠与结尾 NUL 方式，反推解析器的哈希输入。

保留此脚本是为了记录哈希方案的推导过程。它在 8 个不同的目标哈希上给出命中
（对应 10 个解析调用点，其中 CryptImportKey / CryptSetKeyParam 共用 0x24FFC058
的推导当时尚未完善）；最终的 10/10 映射请以 api_hash_map.py 为准。
"""

from __future__ import annotations

TARGETS = {
    0x07D6774C: "+00186",
    0x70C084FF: "+015D3",
    0x6BCED369: "+01613",
    0x42131B45: "+01A54",
    0x24FFC058: "+01A68/+01A76",
    0x0ED7C652: "+01A83",
    0x0E95AC43: "+01A91",
    0x2733D478: "+01AA2",
}


def ror13(bs, upper=False):
    h = 0
    for b in bs:
        h = ((h >> 13) | (h << 19)) & 0xFFFFFFFF
        if upper and b >= 0x61:
            b -= 0x20
        h = (h + b) & 0xFFFFFFFF
    return h


MODS = ["ntdll.dll", "kernel32.dll", "KernelBase.dll", "advapi32.dll", "msvcrt.dll",
        "user32.dll", "shell32.dll", "ole32.dll", "oleaut32.dll", "shlwapi.dll"]
NAMES = """LoadLibraryW LoadLibraryA GetProcAddress GetModuleHandleW GetModuleHandleA
RtlRandomEx RtlRandom RtlUniform rand srand
CryptAcquireContextW CryptAcquireContextA CryptImportKey CryptEncrypt CryptDecrypt
CryptSetKeyParam CryptDestroyKey CryptReleaseContext CryptGenRandom
CreateFileW CreateFileA ReadFile WriteFile SetFilePointer SetFilePointerEx GetFileSizeEx
GetFileSize FindFirstFileW FindFirstFileExW FindNextFileW FindClose
GetTickCount GetTickCount64 QueryPerformanceCounter NtQuerySystemInformation
NtQueryVolumeInformationFile NtCreateFile NtWriteFile NtReadFile NtClose
DeleteFileW MoveFileW CreateDirectoryW GetVolumeInformationW GetLogicalDrives
SetFileAttributesW GetFileAttributesW FlushFileBuffers CloseHandle
VirtualAlloc VirtualFree NtAllocateVirtualMemory Sleep GetCurrentProcessId
GetComputerNameW GetUserNameW WideCharToMultiByte MultiByteToWideChar lstrcatW lstrcpyW
CryptBinaryToStringW CryptStringToBinaryW GetLastError OpenProcessToken""".split()


def main() -> None:
    hits = []
    for mod in MODS:
        for enc in ("ascii", "utf16"):
            base = mod.encode() if enc == "ascii" else mod.encode("utf-16-le")
            for suffix in (b"", b"\0", b"\0\0", b"\0\0\0\0"):
                for upper in (True, False):
                    mh = ror13(base + suffix, upper)
                    for n in NAMES:
                        nh0 = ror13(n.encode(), False)
                        for ntail in (0, 1):   # 0: no NUL rotate, 1: includes NUL byte rotate
                            nh = nh0 if ntail == 0 else ror13(n.encode() + b"\0", False)
                            for nupper in (False, True):
                                nhh = nh if not nupper else ror13(n.encode() + (b"\0" if ntail else b""), True)
                                h = (mh + nhh) & 0xFFFFFFFF
                                if h in TARGETS:
                                    hits.append((mod, enc, suffix.hex(), upper, n, ntail, nupper, h))
    for hit in hits:
        mod, enc, suf, upper, n, ntail, nupper, h = hit
        print(f"HIT {enc:5s} suffix={suf!r:10s} fold={upper!s:5s} | {n:26s} nul={ntail} nfold={nupper!s:5s} -> {h:#010x} [{TARGETS[h]}]")
    print("hits:", len(hits))


if __name__ == "__main__":
    main()
