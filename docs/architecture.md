# Architecture

How the port works. Building it: [Development](development.md). Facts about one game: [game notes](games/hp7b.md).

## In short

The game's program was written for the Xbox 360: a PowerPC processor, its own graphics chip and its own system. The installer
translates the program once into C++ and compiles it for the Mac. It is not an emulator: there is no virtual console. The
runtime in `engine/x360` answers what the program asks of the console: memory, files, threads, graphics, sound and
controllers. Hand-written code in `games/hp7b` changes only what a Mac needs.

## From your disc to the app

Once, when the player installs:

```mermaid
flowchart LR
    ISO["disc image<br/>(Xbox 360)"] -->|"check, copy"| GAME["the disc's files"]
    GAME -->|"the game's program"| RC["translator"]
    RC --> SRC["the program as C/C++"]
    SRC --> CLANG["clang<br/>(Command Line Tools)"]
    KIT["from the installer: runtime,<br/>settings menu, libraries"] --> CLANG
    CLANG --> APP["the app"]
    GAME -->|"title picture"| APP
```

## While you play

```mermaid
flowchart TB
    INPUT["controller, keyboard"] --> MAIN["main thread: window, pads,<br/>settings menu"]
    MAIN --> CODE["game threads: the translated program<br/>and hand-written hooks"]
    CODE --> SYS["system: memory, files, threads, time"]
    CODE --> GFX["graphics (Metal)"]
    CODE --> SND["sound (FFmpeg decoder, SDL3)"]
    GFX --> PIC["picture thread"]
    PIC --> SCREEN["screen"]
    MAIN -->|"menu"| SCREEN
```

The window runs on the main thread, as macOS wants. The game runs on the threads that it asks the system for. The picture has
a thread of its own.

## Parts

| Part | Where | What it does |
|---|---|---|
| Translator | `tools/recomp` | XenonRecomp with our changes, and the analysis that finds the program's functions |
| System | `engine/x360/cpu`, `engine/x360/kernel` | processor operations, memory, files, threads, saves |
| Graphics | `engine/x360/gpu` | the console's graphics chip, drawn with Metal; its shaders translated to Metal |
| Sound | `engine/x360/audio`, `third_party/ffmpeg` | XMA decoding in `libxma.dylib`, output |
| Window and input | `engine/x360/host` | window, picture, controllers, keys, the player's folder, the common settings rows |
| This game | `games/hp7b` | disc check, hooks, settings, the reader of the level files' shaders, tests |
| Settings menu | `overlay/`, `games/hp7b/game.cpp` | our own menu core, drawn with Dear ImGui over Metal |
| Installer | `installer/`, `mac/` | the installer app (SwiftUI) and the steps it runs on the player's Mac |

The files listed in `kit.lock` are the porting kit's and are the same in every port.

## Different from the console

- The game draws 30 pictures a second, as on the console. Frame Rate can set 60; films, the title and the main menu stay at 30.
- At 60 a hook lets the game's clock run at the speed it has at 30. The game rounds the time of each picture down, which would
  make it slower at 60.
- A film can be skipped with B the first time, too. The console let the player skip only films this save had seen.
- The installer prepares the graphics (shaders) from the disc's files. The game does it again before the menu after an update of macOS or another
  choice of Anti-Aliasing. What that misses is compiled when it comes first.
