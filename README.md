# OpenRuneSword

A cross-platform port of **RuneSword II**, the turn-based party RPG by CrossCut Games (2001), from Visual Basic 6 to C++20 and SDL3.

**[Play in the browser](https://suvitruf.github.io/openrunesword/)** or [download the game](https://github.com/Suvitruf/openrunesword/releases/latest) for Windows, Linux, macOS or Android.

<p>
  <a href="https://projects.cdn.aapanasik.com/openrunesword/01-port.png"><img src="https://projects.cdn.aapanasik.com/openrunesword/01-port.png" width="32%" alt="The party in a port on an island"></a>
  <a href="https://projects.cdn.aapanasik.com/openrunesword/03-dragon.png"><img src="https://projects.cdn.aapanasik.com/openrunesword/03-dragon.png" width="32%" alt="A fight with an acid dragon"></a>
  <a href="https://projects.cdn.aapanasik.com/openrunesword/09-shop.png"><img src="https://projects.cdn.aapanasik.com/openrunesword/09-shop.png" width="32%" alt="The shop of a weapon merchant"></a>
</p>

**Status: early development.** All five original adventures, *The Ninth Mirror*, *The Dragon Merchant*, *The Hunt*, *The Land Beyond* and *Wumpus Games*, can be played from the beginning to the end on Windows, Linux, macOS, Android and in the browser: scripts, conversations, shops, items, skills, fights, spells, maps that are different in every game, music and saved games work. A wizard makes new adventures out of a village and random dungeons, and an [editor](#the-editor-of-tomes) makes any others.

## Goals

- Run the original adventures ("tomes") with the original rules.
- Build natively for Windows, Linux, macOS and Android and as WebAssembly. iOS comes later.
- Keep the game logic independent of graphics, so it can be tested without a window.
- Support English and Russian from day one.

## What is here

| Path | Contents |
|---|---|
| [`src/`](src) | The port: `core` (rules, no SDL), `l10n` (phrases in English and Russian), `engine` (window, drawing, files), `app` (the game), `creator` (the editor of tomes) |
| [`assets/`](assets/README.md), [`web/`](web), [`android/`](android), [`windows/`](windows) | Files that ship with the port, the web page, the Android package and the icons for Windows around it |
| [`tests/`](tests) | Unit tests and a check of the web page |
| [`third_party/`](third_party) | SDL and other libraries |
| [`original/RS2v2116/`](original/README.md) | The public release of 2004: the data of the game and its old source code |
| [`tools/`](tools) | Python scripts that build the port |
| [`.github/workflows/`](.github/workflows/build.yml) | Builds and tests everything when it is started by hand. If all is fine, the programs become a new release and the web page is updated |

Comments like `2004:Item.cls:601` name the file and the line of the original code that a rule comes from. The files are in `original/RS2v2116/Source`. Without `2004:` it is the code of version 2.6.4, from the CVS archive of [the project on SourceForge](https://sourceforge.net/projects/runesword/).

## Building

```bash
git submodule update --init
git -C third_party/SDL_ttf submodule update --init --depth 1 external/freetype
python3 tools/build.py          # every platform this computer can build for
python3 tools/build.py linux    # or choose linux, macos, web, windows or android
python3 tools/build.py --release    # folders with the game and the editor that can be copied to other computers
python3 tools/android.py --install    # build the package and put it on the phone that is connected
```

On Windows the command is `python` instead of `python3`. The script configures, builds and runs the tests. Use `--jobs 4` to limit parallel builds and tests. The build needs Python 3.9 or newer, CMake 3.25 or newer and clang. The macOS presets use Make. The other presets use Ninja. The settings are in [`CMakePresets.json`](CMakePresets.json).

| Platform | Also needed | Result |
|---|---|---|
| Linux | Development packages for SDL, see below | `~/build/openrunesword/linux/bin/openrunesword` |
| macOS | Xcode with Apple Clang and Make. Tested with Xcode 26.5 | `build/macos/bin/openrunesword` |
| Windows | Visual Studio Build Tools 2022 with the C++ workload | `build\windows\bin\openrunesword.exe` |
| Browser, built on Linux | Emscripten 7.0.5 in `~/emsdk-7.0.5`, or in the folder from `ORS_EMSDK` | `~/build/openrunesword/web/bin/index.html` |
| Android | Android SDK with an NDK 28 or newer and Java, see [`tools/android.py`](tools/android.py) | `build/android/openrunesword.apk`, with the data of the game inside |

In desktop development builds the editor `openrunesword-creator` lies in the same folder as the game.

The packages for SDL on Ubuntu 24.04:

```bash
sudo apt install \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev \
  libxi-dev libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev \
  libdecor-0-dev libegl1-mesa-dev libgl1-mesa-dev libgles2-mesa-dev libasound2-dev \
  libpulse-dev libpipewire-0.3-dev libdbus-1-dev libibus-1.0-dev libudev-dev \
  libfribidi-dev
```

The default desktop builds are for developers and run the full test suite. The option `--release` makes folders for playing, `~/build/openrunesword/linux-release/bin` and `build\windows-release\bin`. Everything is inside, the data of the game too. `LICENSES.txt` has the licences of all libraries, fonts and music, the game shows it with its credits.

On a Mac, run `python3 tools/build.py macos` to build and test. To make the two standalone apps, run `python3 tools/build.py --release macos`. The folder `build/macos-release/bin` contains `OpenRuneSword.app` and `OpenRuneSword Creator.app`. Each works on its own and targets macOS 14 or newer on Apple silicon and Intel. The apps have ad hoc signatures without Apple notarization. macOS may block the first launch of a downloaded app.

The game needs the folders `Data`, `Roster`, `Tomes`, `Library` and `World` of RuneSword II. A program built here takes them from [`original/RS2v2116`](original/README.md). Otherwise put them into the folder `data` next to the program, or start it with `--data <folder>`. The game and the editor use [new sound effects](assets/README.md#sound-effects) for the 13 recordings left out of the public repository.

If you have RuneSword 2.6.x, the later version made by fans, its worlds and tomes appear in the menu too: open Options, choose "Worlds of 2.6" and press Connect. The option `--community <folder of RuneSword 2.6>` does the same for one time, and a folder called `community` next to the program is found by itself. On macOS, use Options to select the folder outside the app. The port only reads these files. These tomes follow the rules of 2.6.4, and the wizard makes new ones out of the libraries of these worlds. Dragon Merchant, The Hunt, The Land Beyond and Elwyn's Sanctuary can be played to the end. Dovan Torr, Mines of Mintor and Claiming Dereth stop halfway, because their authors never finished them.

Tomes by other authors come as ZIP files. Press Import in the list of tomes, or drop the file on the window of the game.

```bash
openrunesword                                 # open the menu
openrunesword --lang ru                       # the same in Russian
openrunesword --tome "The Hunt"               # begin this tome at once with a ready party
openrunesword --community "C:\RuneSword 2.6"  # with the worlds of an installed 2.6.x
openrunesword --player "D:\RuneSword"         # keep characters and saved games in this folder
```

The keys are those of the original: arrows walk, E opens the things of the hero, K the skills, S searches, T talks, O opens doors, J is the journal and Escape the menu. A touch screen works too: a long touch is the right button, two fingers bring the picture closer. With a gamepad:

| Button (Xbox) | On the map | In a battle | In a window |
|---|---|---|---|
| Left stick | Moves the pointer | The same | The same |
| Cross | Walks | Goes to the next fighter | Goes to the next button, row or thing |
| A | Click, hold it and move the stick to drag | The same | The same |
| B | Menu | Cancel, menu | Close |
| X | Search | Defend | Examine a thing |
| Y | Open a door or leave | Wait | Turn a check box |
| LB, RB | Previous, next hero | | The same as on the map |
| LT, RT | Things, skills | The same | The same |
| Right stick | Moves the map | | Moves the list |
| Start | Menu | Menu | Agree |
| Back | Journal | Journal | |
| Press the left or the right stick | Talk or listen | | |

If the program is closed in the middle of a tome, next time it goes on from the same place.

Characters, saved games and settings are in the folder of the player: `%APPDATA%\OpenRuneSword` on Windows, `~/.local/share/OpenRuneSword` on Linux and `~/Library/Application Support/OpenRuneSword` on macOS. A browser and Android keep them in a storage of their own. Characters made by the original game work too, put their `.rsc` files into the folder `Roster` there.

Music: the release of 2004 has none, so the port brings nine pieces by Kevin MacLeod ([incompetech.com](https://incompetech.com)), licensed under [Creative Commons: By Attribution 4.0](https://creativecommons.org/licenses/by/4.0/). The list is in [`assets/README.md`](assets/README.md#music). Your own OGG, MP3 or WAV files in `Data/Music/Adventure` and `Data/Music/Combat` are played instead.

A browser does not run the web version from a file, so serve its folder and open `http://localhost:8000/?tome=The Hunt&lang=ru`:

```bash
python3 -m http.server --bind 127.0.0.1 -d ~/build/openrunesword/web/bin 8000
```

## The editor of tomes

<a href="https://projects.cdn.aapanasik.com/openrunesword/14-creator-map.png"><img src="https://projects.cdn.aapanasik.com/openrunesword/14-creator-map.png" width="100%" alt="The editor with the map of an island"></a>

`openrunesword-creator` is a port of RuneSword Creator, for Windows, Linux and macOS: maps, encounters, creatures, things, scripts and conversations. It reads and writes the files of the original, and the [old manuals](https://sourceforge.net/projects/runesword/files/Runesword%20II%20-%20Documentation/Manuals%20-%202.3.2116/) still help. Begin with `Tome Tutorial.PDF`: every step of it works in this editor too.

- **A new tome** begins with one small map, or the wizard builds a whole one out of the library.
- **The tomes of the game** open too. Save As puts your copy into the folder of the player, and the game has it in its list at once.
- **Play**, F5, saves the tome and begins it with ready characters. Your own characters and adventures stay as they are.
- **The library**, Ctrl+L, has creatures, things, maps and stories, also those of RuneSword 2.6.x if the game knows its folder. "Add…" brings objects by other authors, single files or a whole ZIP archive.
- **Pack the tome** makes a ZIP file with everything that the tome needs. The game opens it with Import. It can also be unpacked into the folder of the original game.
- Every change works at once, and Ctrl+Z takes it back.
- **What you have not saved** is copied every ten seconds. If the editor falls, it offers the copy the next time.

**Files for a tome.** Drop them on the window, or press "Add files…" in the window with the files of the tome, Ctrl+Shift+F. The editor takes what the game can read:

| | Format |
|---|---|
| Pictures | BMP, for cut scenes also JPG and GIF. The colour of the bottom left pixel is transparent |
| Sounds | WAV |
| Music | MP3, OGG or WAV |
| Films | MPG with MPEG-1 inside |

The port plays neither MIDI nor AVI, but old tomes need no change: if a tome names `spring.mid` or `chest.avi`, put `spring.ogg` or `chest.mpg` into its folder. The free program ffmpeg can make films for the game, and the editor shows this command with the names of your files:

```bash
ffmpeg -i film.mp4 -vf "scale=640:-2" -r 25 -c:v mpeg1video -q:v 4 -c:a mp2 -ar 44100 -ac 2 -f mpeg film.mpg
```

The language is that of the game, and the menu Options can change it. On a Mac, shortcuts marked Ctrl use the Control key.

```bash
openrunesword-creator                      # a new tome
openrunesword-creator --tome "The Hunt"    # open this one
```

## License

The original code written for OpenRuneSword and the replacement sound effects
in `assets/Data` are licensed under the MIT License. The effects were generated
with OpenAI Sound and edited for the game.

RuneSword II was developed by CrossCut Games, who released it together with its
source code in 2004. The materials of that release, including source code,
artwork, audio and adventure data, are not under the MIT License. They are here
with the permission of CrossCut Games. Adam West gave it on 27 December 2026,
when he was asked about the code, graphics, sounds, videos, texts and adventures
of the release:

> I agree that you may copy, change, translate, and redistribute Runesword
> including everything in it.

He is also fine with the name OpenRuneSword. He could not tell where the sounds
and the videos came from, so files that name other authors are left out of
the public repository. If something there is yours and should not be, please
open an issue.

Third-party libraries, fonts and music remain subject to their respective
licenses.

This is an independent, community-driven project and is not affiliated with or
endorsed by CrossCut Games.
