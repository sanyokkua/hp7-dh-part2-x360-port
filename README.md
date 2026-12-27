<p align="center"><img src="docs/screenshots/hp7b/logo.webp" alt="Harry Potter and the Deathly Hallows - Part 2 title screen" width="640"></p>

# Harry Potter and the Deathly Hallows - Part 2 for Mac

*Harry Potter and the Deathly Hallows - Part 2* (Xbox 360, 2011) as a native app for Apple Silicon Macs.

**[Download](https://github.com/sanyokkua/hp7-dh-part2-x360-port/releases/latest)** · [Install](#install) · [Controls and settings](#controls-and-settings) · [Player guide](docs/player-guide.md) · [Problems?](docs/troubleshooting.md)

More games ported to the Mac are on this site: **[Mac Game Ports](https://sanyokkua.github.io/porting-kit/)**

> [!IMPORTANT]
> This is an unofficial fan project, made in free time. No game files are included: you need your own copy of the game.

| | |
|---|---|
| Game | Harry Potter and the Deathly Hallows - Part 2 |
| Developer, publisher | EA Bright Light, Electronic Arts |
| Year, genre | 2011, action (third-person shooter with spells) |
| Ported from | Xbox 360, USA disc |
| Runs on | Macs with Apple Silicon (M1 or newer), macOS 15 or newer |
| Status | **Partly tested**, version 0.2.0. Played by hand: Gringotts |

## About

You play Harry and his friends from the Gringotts vaults to the battle of Hogwarts. Besides the story there are challenges.

This port turns the original Xbox 360 program into a Mac program. It is not an emulator. An installer on your Mac builds the game from your own disc image. The levels, music and movies come from your disc, and the game plays the same as on the Xbox 360.

What is added:

- 60 pictures a second at the game's own speed, or 30 as on the Xbox 360;
- a sharper picture, up to 5 times the original resolution, and a wider one for 16:10 and 21:9 screens;
- brightness, contrast, sharpening and more;
- films can be skipped with B, the first time too;
- controllers and the keyboard.

The project is worked on when there is free time, so answers and fixes can take a while.

## Screenshots

| | |
|---|---|
| ![The main menu over Hogwarts at night, with Story Mode, Challenge Mode, Options and Extras](docs/screenshots/hp7b/01-menu-main.webp) | ![Harry stands in a cave below Gringotts with waterfalls and goblins on the path](docs/screenshots/hp7b/02-gameplay-gringotts.webp) |
| Main menu | The vaults of Gringotts |
| ![Hermione casts a spell in the ruined courtyard of Hogwarts while the castle burns](docs/screenshots/hp7b/03-gameplay-courtyard.webp) | ![The settings menu over the game, open at Graphics](docs/screenshots/hp7b/04-settings-graphics.webp) |
| The battle of Hogwarts | Settings menu |

**The macOS security warning.** It comes once, when you open the installer ([what to do](docs/troubleshooting.md#macos-blocks-the-installer)). The picture is an example: your installer has another name.

<img src="docs/screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

**Resolution Scale**, the same place (middle of the picture):

| 1x (original) | 2x | 4x |
|---|---|---|
| ![Harry in front of a waterfall, drawn at 1x](docs/screenshots/hp7b/compare-scale-1x.webp) | ![The same place at 2x](docs/screenshots/hp7b/compare-scale-2x.webp) | ![The same place at 4x, with finer stones and smooth edges](docs/screenshots/hp7b/compare-scale-4x.webp) |

**Aspect Ratio**, the same place:

| 16:9 (original) | 16:10 (close to a MacBook screen) | 21:9 |
|---|---|---|
| ![The scene in 16:9](docs/screenshots/hp7b/compare-picture-16x9.webp) | ![The scene in 16:10, with more above and below](docs/screenshots/hp7b/compare-picture-16x10.webp) | ![The scene in 21:9, with more at the sides](docs/screenshots/hp7b/compare-picture-21x9.webp) |

## Install

**You need:**

- a Mac with Apple Silicon and macOS 15 or newer;
- your own disc image (ISO) of the **USA** Xbox 360 version. Other versions do not work;
- about 7 GB of free disk space;
- Apple's free Command Line Tools. The installer tells you if they are missing and how to get them.

**Steps:**

1. Download [`Harry-Potter-and-the-Deathly-Hallows-Part-2.dmg`](https://github.com/sanyokkua/hp7-dh-part2-x360-port/releases/latest/download/Harry-Potter-and-the-Deathly-Hallows-Part-2.dmg), always the newest version, and open it. What is new and the checksum: [Releases](https://github.com/sanyokkua/hp7-dh-part2-x360-port/releases/latest).
2. Open the installer in the window that appears. macOS blocks it the first time, because the app is not checked by Apple. Close the message, open **System Settings > Privacy & Security**, scroll down and click **Open Anyway** ([steps with pictures](docs/troubleshooting.md#macos-blocks-the-installer)).
3. Drop your disc image on the window. The installer shows which game it found. Click **Continue**.
4. Check the folders, click **Install** and wait: about 3 minutes on an M1 Pro. A busy Mac takes longer.
5. Play. **Harry Potter and the Deathly Hallows - Part 2** is in your Applications folder.

**First start:** quick, because the installer has prepared the graphics (shaders). After an update of macOS the game prepares them again before its menu, once: about 30 seconds on an M1 Pro, longer on a busy Mac.

To update, download the new installer, open it and choose **Rebuild**. From version 0.1, run the new installer with your disc image instead. To remove the game, open the installer and choose **Remove**. Your saves are kept unless you choose to delete them. More: [Player guide](docs/player-guide.md#update-and-remove).

## Controls and settings

| Action | Controller (Xbox / PlayStation) | Keyboard |
|---|---|---|
| Move | Left stick | W, A, S, D |
| Look | Right stick | I, J, K, L |
| Cast | Right trigger (R2) | Space |
| Lock on | Left trigger (L2) | Left Shift |
| Accept | **A** (Cross) | F |
| Back, skip a film | **B** (Circle) | Backspace |
| Pause | **Start** (Options) | Return |
| **Open the settings menu** | **Back + Start** (Share + Options) | **F1** or **Cmd+,** |

On a MacBook, press **fn+F1**.

The settings menu opens over the game.

| Section | What you can change |
|---|---|
| Graphics | full screen, VSync, picture shape, resolution, anti-aliasing, filtering, sharpening, colors, frame rate, FPS numbers |
| Sound | volume, mute, silence while another app is in front |
| Controls | vibration, dead zones, keyboard, your own keys, a controller test |
| Other | open the folders with game files, saves and logs; reset all settings |

All settings, saves and folders are described in the [Player guide](docs/player-guide.md).

## Known issues

- With **Frame Rate** 60, busy places can fall below 60 at **Resolution Scale** 3x on an M1 Pro. Choose 2x.
- At 2x, the dragon's fire in Gringotts briefly drops to about 45.
- Fine dark stripes can show on clothes.
- After an update of macOS, one start takes longer: see [Install](#install).
- The settings menu does not pause the game.
- The missions after Gringotts were not played by hand.

Full list and solutions: [Troubleshooting](docs/troubleshooting.md).

## Build the installer yourself

You need the items from [Install](#install), plus [Homebrew](https://brew.sh). Get the source of this port, then run these commands
in its folder:

```sh
brew install cmake ninja
/usr/bin/python3 -IB mac/copy_disc.py --game hp7b <your disc image> game/hp7b
tools/build.sh hp7b
tools/make_dmg.sh <your disc image> build/release/hp7b
```

The last command writes the installer (`.dmg`) into `build/dmg/`. Each step, tests and debugging: [Development](docs/development.md).

## What is in this repository

| Folder | What is inside |
|---|---|
| `games/hp7b/` | code and settings made for this game |
| `engine/` | the replacement for the Xbox 360: system, graphics, sound, controllers |
| `overlay/` | the settings menu |
| `installer/`, `mac/` | the installer and the steps it runs on your Mac |
| `tools/`, `tests/` | build tools and checks |
| `third_party/` | the sound decoder |
| `docs/` | documentation |

| Document | For |
|---|---|
| [Player guide](docs/player-guide.md) | all controls and settings, saves, folders, update, remove |
| [Troubleshooting](docs/troubleshooting.md) | known issues, solutions, reports |
| [Architecture](docs/architecture.md) | how the port works |
| [Development](docs/development.md) | build, run, test, release |
| [Game notes](docs/games/hp7b.md) | supported disc, checksums, facts |
| [All documents](docs/README.md) | the full list |
| [Changelog](CHANGELOG.md) | what changed in each version |

This port is made with the [porting kit](https://github.com/sanyokkua/porting-kit), shared by all ports in this series.

## Credits

| Project | Author | Used for | License |
|---|---|---|---|
| [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) | hedge-dev and contributors | translating the Xbox 360 program | MIT (its disassembler GPL-2.0-or-later) |
| [Xenia](https://github.com/xenia-canary/xenia-canary) | Ben Vanik and contributors | reading the Xbox 360 program | BSD-3-Clause |
| [simde](https://github.com/simd-everywhere/simde) | simde contributors | vector instructions of the translated program | MIT |
| [FFmpeg](https://ffmpeg.org) | FFmpeg team | decoding the game's sound | LGPL-2.1-or-later |
| [SDL3](https://github.com/libsdl-org/SDL) | SDL team | window, sound, controllers | Zlib |
| [Dear ImGui](https://github.com/ocornut/imgui) | Omar Cornut | drawing the settings menu | MIT |
| [Roboto](https://fonts.google.com/specimen/Roboto) | Google | font of the settings menu | Apache-2.0 |

Full list with license texts: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

The project is under the [MIT license](LICENSE). The translator, a build tool of its own, holds one GPL part and one LGPL part. Details: [NOTICE](NOTICE). The license covers this project's code only, not the game.

## Legal notice

This project is not affiliated with or endorsed by Warner Bros., Electronic Arts or Microsoft. Harry Potter characters, names and related indicia are trademarks of Warner Bros. Entertainment Inc. Electronic Arts is a trademark of Electronic Arts Inc. Xbox 360 is a trademark of Microsoft. All other trademarks belong to their owners.

This repository and its downloads contain no game code and no game files. You need your own legally obtained copy of the game. Please do not ask for game files.
