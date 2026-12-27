#!/usr/bin/env python3
"""Collects the files of the original game that a package of the port needs into one folder.

    python3 tools/game_data.py <folder of the original game> <folder for the result>

The web build runs it, and Emscripten turns the folder into a part of index.data. A release for
Windows or Linux has the folder next to the program. For Android tools/android.py takes the same
files. Files that have not changed are not copied again. At the end the size is printed.
"""
import gzip
import shutil
import sys
from pathlib import Path

FOLDERS = ('Data', 'Library', 'Roster', 'Tomes', 'World')
# The port has its own copies of the films. The logo of the former publisher is not ours to show.
SKIPPED_EXTENSIONS = {'.avi', '.db', '.exe', '.txt'}
SKIPPED_FILES = {'shrapnel.bmp', 'muppet.bmp'}
# Never package the old recordings, even when building from the complete release of 2004.
# Their replacements have the same paths under assets/. Other skins have their own click4.
REPLACED_SOUNDS = {
    'Data/Interface/Standard/click4.WAV',
    *(f'Data/Sounds/{name}' for name in (
        'Magic.wav', 'Magic2.wav', 'Magic3.wav', 'Magic4.wav', 'Magic5.wav', 'Magic6.wav',
        'Magic7.wav', 'Step3.WAV', 'Step4.WAV', 'Zap11.wav', 'Zap12.wav', 'Zap13.wav')),
}
SKIPPED_PATHS = {name.lower() for name in REPLACED_SOUNDS}


def is_needed(path):
    return (path.suffix.lower() not in SKIPPED_EXTENSIONS and path.name.lower() not in SKIPPED_FILES
            and path.as_posix().lower() not in SKIPPED_PATHS)


def needed_files(source):
    """Their names from the folder of the game on."""
    files = (path.relative_to(source) for folder in FOLDERS
             for path in (source / folder).rglob('*') if path.is_file())
    names = [name for name in files if is_needed(name)]
    if not names:
        sys.exit(f'No files of the game in {source}')
    return names


def is_same(source, target):
    if not target.exists():
        return False
    a, b = source.stat(), target.stat()
    return a.st_size == b.st_size and int(a.st_mtime) == int(b.st_mtime)


def main():
    source, target = Path(sys.argv[1]), Path(sys.argv[2])
    names = needed_files(source)
    target.mkdir(parents=True, exist_ok=True)
    wanted = {target / name for name in names}
    for old in target.rglob('*'):
        if old.is_file() and old not in wanted:
            old.unlink()
    for name in names:
        if not is_same(source / name, target / name):
            (target / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source / name, target / name)

    size = sum(path.stat().st_size for path in wanted)
    packed = sum(len(gzip.compress(path.read_bytes(), 6)) for path in wanted)
    print(f'Files of the game: {len(wanted)}, {size / 1e6:.1f} MB, '
          f'{packed / 1e6:.1f} MB after gzip')


if __name__ == '__main__':
    main()
