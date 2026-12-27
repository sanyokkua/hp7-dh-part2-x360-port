# Development

Build, run, test and release. How the parts fit together: [Architecture](architecture.md). Rules: [AGENTS.md](../AGENTS.md).

## What you need

- A Mac with Apple Silicon, macOS 15 or newer, Apple's Command Line Tools and [Homebrew](https://brew.sh).
- Your own disc image of a supported version ([game notes](games/hp7b.md#supported-discs)).

## Build and run

From the root of the repository. Disc files go to the ignored folder `game/<id>/`.

```sh
brew install cmake ninja                                     # for SDL3, which the build makes into build/deps
/usr/bin/python3 -IB mac/copy_disc.py --game hp7b <disc image> game/hp7b
tools/build.sh hp7b                                     # translate and build, as the installer does; TRANSLATE=1: translate again
tools/play.sh hp7b                                      # play this build, with a player folder of its own
```

## Tests

```sh
tests/host_test.py build/host-test                           # the window, the settings menu and a pad without a game
games/hp7b/tests/levels_test.sh build/levels-test            # the reader of the level files; level files may follow
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
```

## Diagnostics

| Variable | What it does |
|---|---|
| `GAME_DIR`, `BUILD_DIR`, `DEPS_DIR` | `tools/build.sh`: the disc's files, the build folder, the libraries |
| `TRANSLATE=1` | `tools/build.sh`: translate again |
| `PLAYER_DIR` | `tools/play.sh`: the player folder (default `<BUILD_DIR>/player`) |
| `X360_BUILD_JOBS=<n>` | how many compilers run at a time |
| `HP7B_NO_UI=1` | the installer without a window |
| `HP7B_IMPORT_ISO`, `HP7B_INSTALL_DIR`, `HP7B_DATA_DIR` | its disc image, app folder, data folder |
| `HP7B_ACTION` | `install`, `rebuild` or `remove` |
| `HP7B_DELETE_SAVES=1` | `remove` also deletes saves and settings |
| `HP7B_STOP_AFTER=<step>` | stop after an install step |
| `HP7B_OVERLAY_SCRIPT="<seconds>:<action>,..."` | drive the settings menu |
| `HP7B_OVERLAY_SHOT=<prefix>` | save pictures of it |
| `X360_PAD="8:START,14-62/4:A"` | presses buttons at these seconds (`engine/x360/host/pad_script.cpp`) |
| `X360_NO_PREPARE=1` | starts without prepared graphics: they are compiled when they come |
| `X360_GPU_STATS=<n>` | logs every n pictures how long they took, and what the graphics chip did |
| `X360_GPU_DUMP=<n>` | saves every n-th picture into `X360_DUMP_DIR`; each one costs a slow picture |
| `HP7B_FRAME_RATE=60` | the settings row, for one run; every row has such a name |
| `HP7B_TEST_CLOCK=1` | logs how far the game's clock and its steps go against the real time |
| `HP7B_TEST_OLD_CLOCK=1` | runs without the clock hook, to compare |
| `HP7B_TEST_GOD=1` | the player cannot die |
| `HP7B_TEST_FINISH="90,150"` | ends the running mission at these seconds |

With a throwaway `HOME` the installer refuses `/Applications`: set `HP7B_INSTALL_DIR` too.

## Make the installer

```sh
tools/make_dmg.sh <disc image> build/release/hp7b   # into build/dmg/; checks that no game code is inside
```

## Release

1. Change `VERSION`, `installer/installer.json` and `CHANGELOG.md`. The newest section of the changelog becomes the release page: its form is in the
   porting kit's [release notes rules](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md#10-release-notes).
2. `python3 tools/kit_check.py .` and `tools/publish_check.sh`.
3. In the porting kit: `/usr/bin/python3 -IB tools/docs_check.py --release <this repo>`.
4. Make the installer, install from it with a throwaway `HOME` and `HP7B_INSTALL_DIR`, play.
5. Make the text of the release page, in the porting kit: `/usr/bin/python3 -IB tools/release_notes.py <this repo> <the .dmg>`.
6. Push, tag and release only after explicit approval.

The full list: the porting kit's [release-and-installer.md](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md).
