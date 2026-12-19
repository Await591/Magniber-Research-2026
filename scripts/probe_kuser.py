"""只读探针：读取本进程 KUSER_SHARED_DATA 的版本字段、TickCount 偏移与变化速度。

不接触任何样本；只读取映射到每个进程的共享用户数据页，以确认 0x7FFE0320
是毫秒级 TickCount（每 15.625 ms 加 1），而不是 100 ns 单位的时间戳。
"""

from __future__ import annotations

import ctypes
import struct
import sys
import time

BASE = 0x7FFE0000


def rd(off: int, n: int) -> bytes:
    return ctypes.string_at(BASE + off, n)


def show(label: str, off: int, n: int = 12) -> None:
    raw = rd(off, n)
    lo, h1, h2 = struct.unpack_from("<III", raw)
    print(f"{label:28s} +0x{off:03X}: {raw.hex(' ')}  LowPart=0x{lo:08X} ({lo}) High1=0x{h1:X}")


def main() -> None:
    if sys.platform != "win32":
        raise SystemExit("该探针只读取 Windows KUSER_SHARED_DATA；只支持 Windows。")
    print("NtBuildNumber       :", hex(struct.unpack_from("<I", rd(0x260, 4))[0]))
    print("NativeProcessorArch :", hex(struct.unpack_from("<H", rd(0x26A, 2))[0]))
    print("NtMajorVersion/Minor:", struct.unpack_from("<II", rd(0x26C, 8)))
    print("PF_RDRAND_INSTRUCTION_AVAILABLE (+0x290):", rd(0x290, 1)[0])

    # 24 bytes copied by the sample (0x7FFE0320 .. +0x18)
    show("sample copy [0x320..]", 0x320, 24)
    show("InterruptTime", 0x008)
    show("SystemTime", 0x014)
    print("TickCountLowDeprecated  +0x000:", rd(0x000, 4).hex(" "))
    print("TickCountMultiplier     +0x004:", rd(0x004, 4).hex(" "))

    samples = []
    t0 = time.perf_counter()
    for _ in range(200):
        now = time.perf_counter() - t0
        lo = struct.unpack_from("<I", rd(0x320, 4))[0]
        samples.append((now, lo))
        time.sleep(0.001)
    print("\n[0x320] LowPart over %.3f s: first=%d last=%d delta=%d" %
          (samples[-1][0], samples[0][1], samples[-1][1], samples[-1][1] - samples[0][1]))
    # distinct step sizes observed
    steps: dict[int, int] = {}
    prev = None
    for _, v in samples:
        if prev is not None and v != prev:
            steps[v - prev] = steps.get(v - prev, 0) + 1
        prev = v
    print("step sizes seen (tick units, 15.625 ms each):", dict(sorted(steps.items())))
    print("avg counts per second = %.1f" % ((samples[-1][1] - samples[0][1]) / (samples[-1][0] - samples[0][0])))

    # same for InterruptTime / SystemTime low parts over 0.2 s
    for label, off in (("InterruptTime", 0x008), ("SystemTime", 0x014)):
        a = struct.unpack_from("<I", rd(off, 4))[0]
        time.sleep(0.2)
        b = struct.unpack_from("<I", rd(off, 4))[0]
        print(f"{label:13s} low32 delta over 0.2 s = {b - a}  (expected ~2,000,000 if 100ns units)")


if __name__ == "__main__":
    main()
