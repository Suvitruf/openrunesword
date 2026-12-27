#!/usr/bin/env python3
"""Configures, builds and tests the port. The settings are in CMakePresets.json.

    python3 tools/build.py              every platform this computer can build for
    python3 tools/build.py linux web    only these
    python3 tools/build.py --fresh web  start the configuration from scratch
    python3 tools/build.py --release    folders with the game and the editor of tomes for other
                                        computers: linux, macos, windows
    python3 tools/build.py --jobs 4     not more than 4 compilers or tests at once

Without --jobs the script looks how much memory is free and leaves some of it to other programs.
If there is enough, platforms are built side by side.

Windows can be built from Windows or from WSL, in the second case the project has to be on
a Windows drive. For the browser the script looks for emsdk in ~/emsdk-<version> or in the folder
from ORS_EMSDK, for Android see tools/android.py. The package for Android is only built:
its tests need a phone or an emulator.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

sys.dont_write_bytecode = True

from android import Sdk  # noqa: E402
from computer import RESERVE, free_memory, jobs_at_once  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
LOGS = ROOT / 'build' / 'logs'
EMSDK = Path(os.environ.get('ORS_EMSDK', Path.home() / 'emsdk-7.0.5'))
PLATFORMS = ('linux', 'macos', 'web', 'windows', 'android')
RELEASES = ('linux', 'macos', 'windows')  # web and Android builds are releases anyway
HOME_BUILDS = Path.home() / 'build' / 'openrunesword'
WEB_PAGE = HOME_BUILDS / 'web' / 'bin'
JOBS_OF_PLATFORM = 8  # with fewer jobs for each it is better to build one after another


def is_available(platform):
    if platform == 'linux':
        return sys.platform == 'linux'
    if platform == 'macos':
        return sys.platform == 'darwin'
    if platform == 'web':
        return os.name != 'nt' and EMSDK.is_dir()
    if platform == 'android':
        try:
            return bool(Sdk())
        except LookupError:
            return False
    return os.name == 'nt' or (shutil.which('cmd.exe') is not None and ROOT.parts[1:2] == ('mnt',))


def build_environment(platform, jobs):
    # These are for cmake --build and for ctest. Programs of Windows see only what WSLENV names.
    limits = {'CMAKE_BUILD_PARALLEL_LEVEL': str(jobs), 'CTEST_PARALLEL_LEVEL': str(jobs)}
    result = os.environ | limits
    result['WSLENV'] = ':'.join([*filter(None, [os.environ.get('WSLENV')]), *limits])
    if platform != 'windows' and 'WSL_DISTRO_NAME' in result:
        # WSL adds the folders of Windows to PATH, and they are slow to search.
        # Without them SDL is configured three times faster.
        folders = result['PATH'].split(os.pathsep)
        result['PATH'] = os.pathsep.join(f for f in folders if not f.startswith('/mnt/'))
    if platform == 'web':
        # The same as emsdk_env.sh. Another emsdk may be active already, it must not get in the way.
        result = {k: v for k, v in result.items() if not k.startswith(('EMSDK', 'EM_'))}
        result['EMSDK'] = str(EMSDK)
        result['EM_CONFIG'] = str(EMSDK / '.emscripten')
        result['PATH'] = f"{EMSDK / 'upstream' / 'emscripten'}{os.pathsep}{result['PATH']}"
    return result


def build(platform, preset, extra, jobs):
    if platform == 'windows':
        shell = 'cmd' if os.name == 'nt' else 'cmd.exe'
        command = [shell, '/c', r'tools\build_windows.bat', preset, *extra]
    elif platform == 'android':
        command = [sys.executable, '-u', 'tools/android.py', *extra]
    else:
        command = ['cmake', '--workflow', '--preset', preset, *extra]

    started = time.monotonic()
    log = LOGS / f'{preset}.log'
    with log.open('wb') as output:
        code = subprocess.run(command, cwd=ROOT, env=build_environment(platform, jobs),
                              stdin=subprocess.DEVNULL, stdout=output,
                              stderr=subprocess.STDOUT).returncode
    return platform, code, time.monotonic() - started, log


def web_size():
    """What the browser downloads. The largest part is the data of the game."""
    files = [WEB_PAGE / f'index.{extension}' for extension in ('html', 'js', 'wasm', 'data')]
    size = sum(file.stat().st_size for file in files)
    return f'the page is {size / 1e6:.1f} MB, {files[-1].stat().st_size / 1e6:.1f} MB of it are data'


def release_folder(platform):
    """Everything that another computer needs."""
    builds = HOME_BUILDS if platform == 'linux' else ROOT / 'build'
    folder = builds / f'{platform}-release' / 'bin'
    size = sum(file.stat().st_size for file in folder.rglob('*') if file.is_file())
    return f'{folder}, {size / 1e6:.1f} MB'


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('platforms', nargs='*', metavar='platform', help=', '.join(PLATFORMS))
    parser.add_argument('--fresh', action='store_true', help='forget the previous configuration')
    parser.add_argument('--release', action='store_true',
                        help='for other computers. The only test is that the programs start')
    parser.add_argument('--jobs', type=int, help='how many compilers or tests may run at once')
    arguments = parser.parse_args()

    possible = RELEASES if arguments.release else PLATFORMS
    unknown = set(arguments.platforms) - set(possible)
    if unknown:
        parser.error(f"unknown platform: {', '.join(sorted(unknown))}")
    for platform in arguments.platforms:
        if not is_available(platform):
            parser.error(f'{platform} cannot be built on this computer')
    platforms = arguments.platforms or [p for p in possible if is_available(p)]
    jobs = arguments.jobs or jobs_at_once()
    if jobs < 1:
        parser.error(f'only {free_memory():.0f} GB of memory are free, and {RESERVE} of them are '
                     'for other programs. Close some of them, or choose the number of --jobs')
    side_by_side = min(len(platforms), max(1, jobs // JOBS_OF_PLATFORM))
    print(f'{jobs} jobs at once, platforms side by side: {side_by_side}', flush=True)

    LOGS.mkdir(parents=True, exist_ok=True)
    failed = False
    with ThreadPoolExecutor(side_by_side) as pool:
        extra = ['--fresh'] if arguments.fresh else []
        suffix = '-release' if arguments.release else ''
        builds = [pool.submit(build, platform, platform + suffix, extra, jobs // side_by_side)
                  for platform in dict.fromkeys(platforms)]
        for done in as_completed(builds):
            platform, code, seconds, log = done.result()
            text = log.read_text(encoding='utf-8', errors='replace')
            tests = re.search(r'\d+% tests passed.*', text)
            print(f"{platform}: {'ok' if code == 0 else 'FAILED'}, {seconds:.0f} s"
                  f"{', ' + tests[0].strip() if tests else ''}", flush=True)
            if arguments.release and code == 0:
                print(f'{platform}: {release_folder(platform)}', flush=True)
            if platform == 'web' and code == 0:
                print(f'web: {web_size()}', flush=True)
            if platform == 'android' and code == 0:
                print(f'android: {text.splitlines()[-1]}', flush=True)
            if code != 0:
                failed = True
                print('\n'.join(text.splitlines()[-40:]))
                print(f'Full log: {log}', flush=True)
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
