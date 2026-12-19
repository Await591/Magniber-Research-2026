"""对照探针：在本机干净进程中调用微软 ntdll 的 PRNG 导出函数，观察输出性质。

只运行微软自带的 ntdll 导出函数；绝不加载、映射或执行任何样本代码。

目的：确认 RtlRandomEx 是种子的纯函数（无状态），还是带可变全局状态的函数，
并按样本的调用模式复现：
    seed = tick_low32
    seed = RtlRandomEx(&seed)
    x    = RtlRandomEx(&seed)
"""

from __future__ import annotations

import ctypes
import sys


def get_export(nt, name: str):
    fn = getattr(nt, name, None)
    if fn is None:
        print(f"{name}: MISSING")
        return None
    fn.argtypes = [ctypes.POINTER(ctypes.c_ulong)]
    fn.restype = ctypes.c_ulong
    return fn


def call(fn, seed: int) -> tuple[int, int]:
    s = ctypes.c_ulong(seed)
    ret = fn(ctypes.byref(s))
    return ret, s.value


def main() -> None:
    if sys.platform != "win32":
        raise SystemExit("该探针只读取 Windows ntdll.dll；请勿在非 Windows 系统运行。")
    nt = ctypes.WinDLL("ntdll")
    for name in ("RtlRandomEx", "RtlRandom", "RtlUniform"):
        fn = get_export(nt, name)
        if fn is None:
            continue
        print(f"== {name} ==")
        # (a) 返回值是否等于写回后的 *Seed？
        for seed0 in (0x12345678, 0x0055592F):
            ret, seed = call(fn, seed0)
            print(f"  seed={seed0:#010x}: ret={ret:#010x} *seed={seed:#010x} ret==seed? {ret == seed}")

        # (b) 同一输入种子连续 10 次重新传入：输出都相同 => 是种子的纯函数
        for seed0 in (0, 1, 0x12345678, 0x0055592F):
            outs = [call(fn, seed0)[0] for _ in range(10)]
            print(f"  seed={seed0:#010x} x10 fresh: {[hex(x) for x in outs]}")

        # (c) 样本式链式调用：s = f(&s); x = f(&s)
        s = 0x0055592F
        v1, s = call(fn, s)
        v2, _s2 = call(fn, s)
        print(f"  chained from 0x0055592F: v1={v1:#010x} v2={v2:#010x} v2%255={v2 % 255}")

        # (d) 样本式逐字节生成：每轮重设种子 t，再连续调用两次（共 10 轮）
        t = 0x0055592F
        vals = []
        for _ in range(10):
            v1, _s = call(fn, t)
            v2, _s = call(fn, v1)
            vals.append(v2 % 255)
        print(f"  per-iteration reseed t: b_k={vals}")
        print(f"    sum%250+3 = {(sum(vals) % 250) + 3}   distinct b_k = {len(set(vals))}")


if __name__ == "__main__":
    main()
