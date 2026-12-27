#!/usr/bin/env python3
"""Makes the package of the game for Android.

    python3 tools/android.py                 build/android/openrunesword.apk
    python3 tools/android.py --abi x86_64    only for one kind of processors, for example the emulator
    python3 tools/android.py --install       and puts it on the phone that is connected
    python3 tools/android.py --fresh         starts the configuration from scratch

There is no Gradle: the script calls the programs of the Android SDK one after another. It looks
for the SDK in ANDROID_HOME and in the usual folders and needs an NDK, build-tools and a platform
in it. WSL can use an SDK of Windows. Java comes from JAVA_HOME, PATH or Android Studio.

The package has the files of the original game inside. The key that signs it is only for tests: it
is made once and stays in build/android. A phone takes a new version only with the same key, so
a package for other people needs a key of its own: ORS_ANDROID_KEY is the file and
ORS_ANDROID_KEY_PASSWORD its password. Such a package cannot be debugged.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

sys.dont_write_bytecode = True

from computer import jobs_at_once  # noqa: E402
from game_data import needed_files  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
FOLDER = ROOT / 'build' / 'android'
PACKAGE = FOLDER / 'openrunesword.apk'
SDL_CLASSES = ROOT / 'third_party' / 'SDL' / 'android-project' / 'app' / 'src' / 'main' / 'java'
ABIS = ('arm64-v8a', 'x86_64')  # the names of the presets too
OLDEST_NDK = 28  # it knows the pages of 16 KB that new phones have
OLDEST_ANDROID = 21  # as in android/AndroidManifest.xml
PACKED_ALREADY = {'.mpg', '.ogg', '.png'}


def version(path):
    return [int(number) for number in re.findall(r'\d+', path.name)]


def newest(folder, wanted=lambda path: True):
    return max(filter(wanted, folder.glob('*')), key=version, default=None)


def program(path):
    """On Windows its name has an ending."""
    return next((found for found in (path, path.with_suffix('.exe')) if found.exists()), None)


def as_windows_knows_it(path):
    """/mnt/c/Users becomes C:/Users."""
    disk = re.match(r'/mnt/([a-z])/(.*)', str(path))
    return f'{disk[1].upper()}:/{disk[2]}' if disk else str(path)


def run(command, *arguments, **options):
    """Paths are written so that the program understands them. If it fails, so does the script."""
    of_windows = os.name != 'nt' and command.suffix == '.exe'
    words = [as_windows_knows_it(word) if of_windows and isinstance(word, Path) else str(word)
             for word in arguments]
    return subprocess.run([command, *words], cwd=ROOT, check=True, stdin=subprocess.DEVNULL,
                          **options)


class Sdk:
    """The programs that turn sources into a package."""

    def __init__(self):
        self.folder = next(filter(self._has_ndk, self._usual_folders()), None)
        if self.folder is None:
            raise LookupError(f'No Android SDK with an NDK {OLDEST_NDK} or newer')
        self.ndk = newest(self.folder / 'ndk')
        self.tools = newest(self.folder / 'build-tools')
        platform = newest(self.folder / 'platforms')
        cmake = newest(self.folder / 'cmake')
        self.android_jar = platform / 'android.jar' if platform else None
        self.cmake = program(cmake / 'bin' / 'cmake') if cmake else self._from_path('cmake')
        self.ninja = program(cmake / 'bin' / 'ninja') if cmake else self._from_path('ninja')
        if not (self.tools and self.android_jar and self.cmake and self.ninja):
            raise LookupError(f'Build-tools, a platform or CMake is missing in {self.folder}')
        self.adb = program(self.folder / 'platform-tools' / 'adb')
        self.java = self._find_java()
        if self.java is None:
            raise LookupError('No Java. Set JAVA_HOME')

    @staticmethod
    def _usual_folders():
        yield from (Path(os.environ[name]) for name in ('ANDROID_HOME', 'ANDROID_SDK_ROOT')
                    if name in os.environ)
        yield from (Path.home() / name for name in ('Android/Sdk', 'Library/Android/sdk',
                                                    'AppData/Local/Android/Sdk'))
        if 'WSL_DISTRO_NAME' in os.environ and ROOT.parts[1:2] == ('mnt',):
            yield from Path('/mnt/c/Users').glob('*/AppData/Local/Android/Sdk')

    @staticmethod
    def _has_ndk(folder):
        ndk = newest(folder / 'ndk') if (folder / 'ndk').is_dir() else None
        return ndk is not None and version(ndk)[0] >= OLDEST_NDK

    @staticmethod
    def _from_path(name):
        found = shutil.which(name)
        return Path(found) if found else None

    def _find_java(self):
        """The folder with all its programs."""
        homes = [Path(os.environ['JAVA_HOME']) / 'bin'] if 'JAVA_HOME' in os.environ else []
        found = shutil.which('javac')
        homes += [Path(found).parent] if found else []
        studio = Path(os.environ.get('ProgramFiles', '/mnt/c/Program Files'))
        homes += [studio / 'Android' / 'Android Studio' / 'jbr' / 'bin']
        return next((home for home in homes if program(home / 'javac')), None)

    def run_java(self, name, *arguments, **options):
        return run(program(self.java / name), *arguments, **options)

    def run_tool(self, name, *arguments):
        return run(program(self.tools / name), *arguments, stdout=subprocess.DEVNULL)

    def strip(self, library, target):
        host = newest(self.ndk / 'toolchains' / 'llvm' / 'prebuilt')
        run(program(host / 'bin' / 'llvm-strip'), '--strip-unneeded', '-o', target, library)


def build_library(sdk, abi, extra):
    """Runs CMake. Its settings are in CMakePresets.json."""
    toolchain = sdk.ndk / 'build' / 'cmake' / 'android.toolchain.cmake'
    ninja = as_windows_knows_it(sdk.ninja) if sdk.cmake.suffix == '.exe' else sdk.ninja
    run(sdk.cmake, '--preset', abi, '--toolchain', toolchain, f'-DCMAKE_MAKE_PROGRAM={ninja}',
        *extra)
    jobs = os.environ.get('CMAKE_BUILD_PARALLEL_LEVEL') or max(1, jobs_at_once())
    run(sdk.cmake, '--build', FOLDER / abi, '--target', 'openrunesword', '--parallel', str(jobs))
    return FOLDER / abi / 'src' / 'app' / 'libmain.so'


def compile_classes(sdk, folder):
    """The window that SDL has in Java and our own part of it."""
    classes = folder / 'classes.jar'
    sources = [*SDL_CLASSES.rglob('*.java'), ROOT / 'android' / 'GameActivity.java']
    shutil.rmtree(folder / 'classes', ignore_errors=True)
    sdk.run_java('javac', '-nowarn', '-Xlint:-options', '-encoding', 'utf-8', '-source', '8',
                 '-target', '8', '-bootclasspath', sdk.android_jar, '-d', folder / 'classes',
                 *sources, stderr=subprocess.DEVNULL)
    sdk.run_java('jar', '--create', '--file', classes, '-C', folder / 'classes', '.')
    sdk.run_java('java', '-cp', sdk.tools / 'lib' / 'd8.jar', 'com.android.tools.r8.D8',
                 '--release', '--min-api', OLDEST_ANDROID, '--lib', sdk.android_jar,
                 '--output', folder, classes)
    return folder / 'classes.dex'


def key_for_people():
    return os.environ.get('ORS_ANDROID_KEY')


def key_and_password(sdk):
    if key := key_for_people():
        return Path(key), 'env:ORS_ANDROID_KEY_PASSWORD'
    key = FOLDER / 'test.keystore'
    if not key.exists():
        sdk.run_java('keytool', '-genkeypair', '-keystore', key, '-storepass', 'android', '-alias',
                     'test', '-keyalg', 'RSA', '-keysize', '2048', '-validity', '10000',
                     '-dname', 'CN=OpenRuneSword for tests', stderr=subprocess.DEVNULL)
    return key, 'pass:android'


def files_of_the_game():
    """Where they are and where the game looks for them, see src/engine/storage.cpp."""
    assets = ROOT / 'assets'
    original = ROOT / 'original' / 'RS2v2116'
    for path in assets.rglob('*'):
        name = path.relative_to(assets)
        if path.is_file() and name.parts[0] != 'creator':  # the editor of tomes is not for phones
            yield path, Path('assets') / name
    for name in needed_files(original):
        yield original / name, 'data' / name


def make_package(sdk, libraries):
    folder = FOLDER / 'package'
    folder.mkdir(parents=True, exist_ok=True)
    resources, draft, aligned = (folder / name for name in ('resources.zip', 'draft.apk',
                                                            'aligned.apk'))
    number = re.search(r'VERSION (\d+)\.(\d+)\.(\d+)', (ROOT / 'CMakeLists.txt').read_text())
    code = sum(int(part) * weight for part, weight in zip(number.groups(), (10000, 100, 1)))
    sdk.run_tool('aapt2', 'compile', '--dir', ROOT / 'android' / 'res', '-o', resources)
    debug = [] if key_for_people() else ['--debug-mode']
    sdk.run_tool('aapt2', 'link', *debug, '-I', sdk.android_jar, '--manifest',
                 ROOT / 'android' / 'AndroidManifest.xml', '--version-code', code, '--version-name',
                 '.'.join(number.groups()), '-o', draft, resources)

    with zipfile.ZipFile(draft, 'a', zipfile.ZIP_DEFLATED, compresslevel=6) as package:
        package.write(compile_classes(sdk, folder), 'classes.dex')
        for abi, library in libraries.items():
            stripped = folder / f'libmain-{abi}.so'
            sdk.strip(library, stripped)
            # Not packed: then the system reads it right from the package.
            package.write(stripped, f'lib/{abi}/libmain.so', zipfile.ZIP_STORED)
        for path, name in files_of_the_game():
            packed = zipfile.ZIP_STORED if path.suffix in PACKED_ALREADY else None
            package.write(path, Path('assets') / name, packed)
    sdk.run_tool('zipalign', '-f', '-P', '16', '4', draft, aligned)
    key, password = key_and_password(sdk)
    sdk.run_java('java', '-jar', sdk.tools / 'lib' / 'apksigner.jar', 'sign', '--ks', key,
                 '--ks-pass', password, '--out', PACKAGE, aligned)
    for file in (draft, aligned):
        file.unlink()


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--abi', action='append', choices=ABIS)
    parser.add_argument('--install', action='store_true')
    parser.add_argument('--fresh', action='store_true')
    arguments = parser.parse_args()
    try:
        sdk = Sdk()
        extra = ['--fresh'] if arguments.fresh else []
        make_package(sdk, {abi: build_library(sdk, abi, extra) for abi in arguments.abi or ABIS})
        print(f'{PACKAGE.relative_to(ROOT)}: {PACKAGE.stat().st_size / 1e6:.1f} MB')
        if arguments.install:
            run(sdk.adb, 'install', '-r', PACKAGE)
    except LookupError as error:
        sys.exit(str(error))
    except subprocess.CalledProcessError as error:
        sys.exit(f'{Path(error.cmd[0]).name} has failed')


if __name__ == '__main__':
    main()
