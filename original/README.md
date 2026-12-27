# The original game

`RS2v2116` is RuneSword II 2.3.2116, the public release of 2004 by CrossCut Games: [`RS2v2116.zip`](https://sourceforge.net/projects/runesword/files/Runesword%20II/2.3.2116/) on SourceForge. The port reads the data of the game from here, and `Source` is the old code in Visual Basic 6. The files are not changed. About the permission to share them see [License](../README.md#license).

Some files of the release are not in the public repository:

| File | Why |
|---|---|
| `Data/Sounds/Magic.wav`, `Magic2.wav` to `Magic7.wav`, `Zap11.wav` to `Zap13.wav` | The files name another author: "1996 Quality Audio" |
| `Data/Sounds/Step3.WAV`, `Step4.WAV`, `Data/Interface/Standard/click4.WAV` | The files name another author: Arjan R. Brussee |
| `Data/Graphics/Creatures/muppet.BMP` | It may show a puppet from television. No adventure uses it |
| `Data/Stock/shrapnel.BMP` | The logo of the former publisher |
| `RuneSword2.exe`, `Creator2.exe`, `Thumbs.db` | The port does not need them |

The port has [new sounds](../assets/README.md#sound-effects) with the same names, and it plays them even if somebody puts the old ones back.

The [manuals of the original](https://sourceforge.net/projects/runesword/files/Runesword%20II%20-%20Documentation/Manuals%20-%202.3.2116/) are not there either: a part of them belongs to fans of the game. Three tests do the tutorial from these manuals. They run if `RS2Docs.zip` is unpacked into `original/RS2Docs`, otherwise they do nothing.
