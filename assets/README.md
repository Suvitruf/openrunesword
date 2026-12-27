# Assets of OpenRuneSword

Files that come with the port. Every file has a line here: who made it, under which licence, where
it came from. Files without a line are not accepted.

| File | Author | Licence | Source |
|---|---|---|---|
| `LICENSES.txt` | The authors of all libraries | The texts are their licences | |
| `l10n/en.json`, `l10n/ru.json` | OpenRuneSword | MIT, like the code | |
| `l10n/ru/*.json`, English texts | CrossCut Games, authors of the tomes | Like the release of 2004, see [License](../README.md#license) | `original/RS2v2116` |
| `l10n/ru/*.json`, translations | OpenRuneSword | MIT, like the code | |
| `fonts/Philosopher-Bold.ttf` | The Philosopher Project Authors | SIL OFL 1.1, `fonts/Philosopher-OFL.txt` | [google/fonts](https://github.com/google/fonts/tree/main/ofl/philosopher), not changed |
| `fonts/PTSerif-Regular.ttf` | ParaType Ltd. | SIL OFL 1.1, `fonts/PTSerif-OFL.txt`. The names "PT Serif" and "ParaType" are reserved, so do not change the file | [google/fonts](https://github.com/google/fonts/tree/main/ofl/ptserif), not changed |
| `Data/Sounds/Magic.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Magic2.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Magic3.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Magic4.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Magic5.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Magic6.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Magic7.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Zap11.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Zap12.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Zap13.wav` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Step3.WAV` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `Data/Sounds/Step4.WAV` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects), same recording as Step3 |
| `Data/Interface/Standard/click4.WAV` | OpenRuneSword | [MIT](../LICENSE) | [OpenAI Sound](#sound-effects) |
| `music/battle/Crossing the Chasm.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1700026), changed: see below |
| `music/battle/Darkling.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1700050), changed: see below |
| `music/battle/Five Armies.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1100875), changed: see below |
| `music/map/Lord of the Land.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1400022), changed: see below |
| `music/map/Teller of the Tales.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1400020), changed: see below |
| `music/map/Temple of the Manes.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1100053), changed: see below |
| `music/map/The Path of the Goblin King.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1100873), changed: see below |
| `music/map/Willow and the Light.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1100591), changed: see below |
| `music/menu/Long Road Ahead.ogg` | Kevin MacLeod | CC BY 4.0 | [incompetech.com](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1100588), changed: see below |
| `video/*.mpg` | Unknown, released by CrossCut Games | Like the release of 2004, see [License](../README.md#license) | `original/RS2v2116/Tomes/The Hunt/*.avi`, changed: see below |

Files in `creator/` are for the editor of tomes only, the page for browsers and the package for
Android do not have them:

| File | Author | Licence | Source |
|---|---|---|---|
| `creator/l10n/en.json`, `creator/l10n/ru.json` | OpenRuneSword | MIT, like the code | |
| `creator/fonts/PTMono-Regular.ttf` | ParaType Ltd. | SIL OFL 1.1, `creator/fonts/PTMono-OFL.txt`. The names "PT Mono" and "ParaType" are reserved, so do not change the file | [google/fonts](https://github.com/google/fonts/tree/main/ofl/ptmono), `PTM55FT.ttf`, not changed |
| `creator/fonts/PTSans-Regular.ttf` | ParaType Ltd. | SIL OFL 1.1, `creator/fonts/PTSans-OFL.txt`. The names "PT Sans" and "ParaType" are reserved, so do not change the file | [google/fonts](https://github.com/google/fonts/tree/main/ofl/ptsans), `PT_Sans-Web-Regular.ttf`, not changed |

The icon of the program is drawn for the port: OpenRuneSword, MIT. The drawing itself is
`android/res/drawable/*.xml`; `icon.png` and `windows/openrunesword.ico` are made out of it, and
`creator/icon.png` and `windows/creator.ico` for the editor of tomes.

## Sound effects

These 13 WAV files replace the [recordings omitted from the public repository](../original/README.md).
We generated the effects from text with [OpenAI Sound](https://help.openai.com/en/articles/20001764-generating-sound-in-chatgpt-and-codex)
and edited the pitch, timing, layers, echoes and levels. All samples come from the new recordings.
The MIT licence is the project's choice for these files.

The game and editor read `assets/Data` over the game's `Data` folder. Each file keeps its old
name and duration because a script can wait for playback to finish. All are mono PCM, 16 bits,
22,050 Hz. Step3 and Step4 share one pair of footsteps. Only the Standard skin uses this click.

## Music

All pieces are by Kevin MacLeod (incompetech.com), licensed under Creative Commons: By Attribution
4.0, https://creativecommons.org/licenses/by/4.0/. The author has to be named where the player can
see it: the names are in the tags of the files, the screen of options shows them while a piece
plays, and the credits at the end list all of them (`src/app/windows/credits_window.cpp`).

Changes: MP3 is converted to OGG Vorbis, and the volume is even now, -19 LUFS for the menu,
-22 for the map and -18 for battles.

Any OGG, MP3 or WAV in these three folders takes part in the game. A new file needs its line in
the table and its name in the credits, a test checks both.

## Video

The four films of The Hunt use the old codec Indeo that nobody plays any more. Here they are
MPEG-1:

    ffmpeg -i chest.avi -an -c:v mpeg1video -pix_fmt yuv420p -qscale:v 4 -g 30 -bf 2 -f mpeg chest.mpg

Frame 60 of `walking.avi` is damaged, and so frames 61-74 are not right either. All of them are
replaced by a slow change from frame 59 to frame 75.

The game sees them in `Data/Video`, next to the films that the player may have there. A tome can
name them as they are, and the old names work too: `PlayVideo "chest.avi"` shows `chest.mpg`.
