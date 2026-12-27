"""How much this computer can do now, besides everything else that runs on it."""
import os
import re
import shutil
import subprocess
from pathlib import Path

JOB = 1  # GB. The longest tests take that much, a compiler takes half of it
RESERVE = 12  # GB. Other programs may need more in the meantime


def free_memory():
    """How many GB programs can still take, None if it is not known. When Windows has nothing left
    to give away, any program may crash, not only ours. Under WSL its limit counts too."""
    found = []
    if (file := Path('/proc/meminfo')).exists():
        found.append(re.search(r'MemAvailable:\s+(\d+)', file.read_text())[1])
    if shell := shutil.which('powershell.exe'):
        question = '(Get-CimInstance Win32_OperatingSystem).FreeVirtualMemory'
        found.append(subprocess.run([shell, '-NoProfile', '-Command', question], text=True,
                                    stdin=subprocess.DEVNULL, capture_output=True).stdout)
    return min((int(kilobytes) / 2**20 for kilobytes in found if kilobytes.strip()), default=None)


def jobs_at_once():
    """How many compilers or tests may run side by side. None at all if there is no memory."""
    cores = os.cpu_count() or 1
    free = free_memory()
    return cores if free is None else max(0, min(cores, int((free - RESERVE) / JOB)))
