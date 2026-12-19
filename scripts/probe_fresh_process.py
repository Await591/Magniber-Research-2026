"""对照探针：相同种子在全新干净进程中调用 RtlRandomEx，返回值是否相同？

每个子进程都是全新的干净 Python 进程，只调用微软 ntdll；不加载或执行任何样本代码。
直接运行即可派生 3 个干净子进程。
"""

from __future__ import annotations

import ctypes
import os
import subprocess
import sys
from pathlib import Path

SEED = 0x12345678


def require_windows() -> None:
    if sys.platform != "win32":
        raise SystemExit("该探针只调用 Windows ntdll.RtlRandomEx；只支持 Windows。")


def child() -> None:
    require_windows()
    ntdll = ctypes.WinDLL("ntdll")
    fn = ntdll.RtlRandomEx
    fn.argtypes = [ctypes.POINTER(ctypes.c_ulong)]
    fn.restype = ctypes.c_ulong
    seed = ctypes.c_ulong(SEED)
    ret = fn(ctypes.byref(seed))
    print(f"pid={os.getpid()} seed_in={SEED:#010x} ret={ret:#010x} seed_after={seed.value:#010x}")


def main() -> None:
    if "--child" in sys.argv:
        child()
        return
    require_windows()
    script = Path(__file__).resolve()
    for _ in range(3):
        subprocess.run([sys.executable, "-B", "-X", "utf8", str(script), "--child"], check=True)


if __name__ == "__main__":
    main()
