# Harry Potter and the Deathly Hallows - Part 2 port notes

What was found while Harry Potter and the Deathly Hallows - Part 2 (Xbox 360) became a native Mac app on the porting kit's own Xbox 360 layer: cause, fix
and evidence. Every number is measured. The state is that of version 0.2.0. Speeds and times are from a Mac with an M1 Pro.

## Sources (pinned)

| What | Where | Pin |
|---|---|---|
| Runtime, Metal renderer, settings menu, installer | the porting kit, `shared/xbox360` and `shared/common` | `kit.lock` |
| Recompiler | XenonRecomp with our changes, `tools/recomp` | `kit.lock` |
| Disc | Xbox 360, USA, title 45410955, `default.xex` 7,479,296 bytes | the hash is in `games/hp7b/game.json` |

Read for facts, no code taken:

| Link | What it gives | Checked how |
|---|---|---|
| [HPDH2iOS](https://github.com/ibuhs/HPDH2iOS) | an iOS build of the same disc; three facts: the long jumps, the green first picture of films, a way to load each level | its README only; the long jumps checked in the program |
| [Xenia, game compatibility](https://github.com/xenia-project/game-compatibility) | a strange sound over the whole game in the emulator | the issue's text only |

## 1. The disc and the program

145 files, 5,473,867,610 bytes. The program: XDK 2.0.20500, 166 imports. Without code in the runtime are KeInitializeDpc, KeInsertQueueDpc and
MmMapIoSpace (one call site each); they answer 0 and say so once in the log.

## 2. Recompile

- Four places use `lvehx`, and six jump tables have a `nop` between the read and the jump. The kit's recompiler knows both (Part 1 has them too: the same
  engine).
- The game's own long jumps are named in `games/hp7b/recomp.toml`.
- Result: 17,281 functions, 74 source files (91 MB), no unknown instruction, every called function exists. 131 jump tables. Another 196 jumps through a
  register have no table: virtual calls; a wrong one says "bad call" in the log.
- 21 addresses inside functions are the compiler's exception handlers, reached only when an exception is raised; two (823BC078, 82545560) are labels inside
  their own function. None is needed as an entry.
- The program's memset (82541260) was run alone from the translation: 9,632 cases of length and alignment, none wrong.

## 3. The graphics are prepared ahead

Every shader lies in the level files. The installer reads them from the disc's files and makes 2,562 pipelines from 416 shaders, as its last long step. The
game opens them in 0.1 to 0.2 s at each start.

| When | Time until the graphics are ready |
|---|---|
| In the installer | 30 to 34 s |
| First start after the installation | nothing to do: the first picture after 0.7 s; at the second start after 0.5 s |
| At a start without prepared graphics, on a very busy Mac | 92 s; the start after it 0.5 s |

The game prepares them itself, before the first picture and with a progress bar, when they do not fit: after an update of macOS, after another choice of
**Anti-Aliasing**, or when `cache/` is gone. The mark that decides it holds the program, the build of macOS, the graphics chip and the anti-aliasing
(`engine/x360/gpu/prepare.mm`).

No pipeline is compiled in play in the runs of section 6 and 8. Three kinds are easy to miss, and `games/hp7b/levels.cpp` and `shaders.cpp` make them
all:

- level passes without a pixel shader and without "Depth" in the technique's name;
- the light volumes drawn without a pixel shader;
- blend techniques with the alpha test, and the film's shaders (82149F50) with it (seen in Hogsmeade).

## 4. Fixes found while playing

- **The clock at 60.** 821CC870 rounds the time of a picture down to whole milliseconds and hands it to 821CC558, so all game time is
  rounded: 1.4 % slow at 30 pictures a second (the console rounds the same way), 2.8 % at 57 without a hook. With the hook of 821CC558:
  1.3 to 1.5 % slow at 59.8 (main menu, `HP7B_TEST_CLOCK=1`), the same as at 30.
- **B skips a film the first time.** 8236F438 answers that every film was seen. Seen: the first film of a new save skipped with B.
- **Level files.** A file is measured before it is read; a cut header and a far too large file are refused (`games/hp7b/tests/levels_test.sh`).
- **Aspect Ratio.** The angle and the shape of the world's cameras (82188E08), of the status display's (82152428 from 822CD050) and of what the
  shadows cover (82198660) are fitted to the picture. The main menu's backdrop ends unevenly beyond 16:9, so films and the main menu keep 16:9
  with bars until the world's camera runs again (`HostSettings::own_shape`). Seen at 21:9 and 16:10.

Seen: Gringotts from its start past the dragon into the snowy village, played by hand; all later levels to the end of the story, reached by ending the missions with
`HP7B_TEST_FINISH`.

## 5. The settings menu

The shared rows and one of this game: Frame Rate, 30 (Original) or 60. Proofs: [settings-audit-hp7b.md](settings-audit-hp7b.md).

## 6. The installer

Run from the DMG with a player folder of its own, on a busy Mac:

| Case | Result |
|---|---|
| Install from the disc image | 178 s |
| Two starts: new game to the autosave, **Continue Game** | the level comes up; no pipeline compiled in play, one sound gap each |
| **Exit Game** in play, three times | the game ends by itself, no crash report |
| Rebuild | 171 s; save and settings byte for byte the same |
| Remove | leaves `saves/` and `player/` |
| The disc of Part 1 | refused, nothing written |
| Over version 0.1.0 | 229 s; **Continue Game** loads the save written by 0.1.0; its files stay byte for byte the same; three quits by **Exit Game** without a crash report; Remove keeps saves and settings |

- The installer of 0.1.0 for the last case was built from the tag v0.1.0: the same source, not the very file of the release, which macOS stops until it is
  allowed by hand.
- **Remove** leaves the `game/` folder of 0.1.0 (5.2 GB): the installer deletes only what it made.
- Changed settings of 0.1.0 come over: volume 70 as 50 (0.1.0 used its square), vibration off, brightness 2 as gamma 115.
- While other windows cover the game, it runs on but draws nothing, and the settings menu's test script (`HP7B_OVERLAY_SCRIPT`) stands still. Set
  `HP7B_OVERLAY_SHOT` in such a run: then it draws.

## 7. Not checked

- The missions after Gringotts, played by hand, and the speed there.
- The cause of sound gaps on a very busy Mac: up to 1,275 in one start.
- The cause of the fine dark stripes on clothes.

## 8. Speed

Standing at the start of Gringotts, Frame Rate 60, full screen, runs of about 50 s in play. No pipeline was compiled in play, one sound gap a run.

| Resolution Scale | Pictures a second | Graphics time of a picture | Pictures that stayed longer than one refresh |
|---|---|---|---|
| 2x, first run | 55 to 59 for 30 s, then 60.0 | 10.9 ms | 721 of 2,936; 22 stalls of 60 to 100 ms |
| 2x, second run | 60.0 | 11.3 ms | 0 of 3,181 |
| 3x, standing | 60.0 | 16.7 of 16.7 ms | 107 of 3,044 |
| 3x, with stick input | 60.0 | 16.6 of 16.7 ms | 668 of 3,077 |

The stalls of the first 2x run did not come again; their cause is not known. 3x keeps the rate but not an even motion, and has no room: 2x is the
default.

Played by hand for 15 minutes (2x, Aspect Ratio Screen, Anisotropic Filtering 16x, Sharpening 25%): 60.0 pictures a second; 44 to 47 for about 10 s in the
dragon's fire and the change to the next level.

Nine later levels at 2x, the camera turned in each (54 pictures): no lamp shines through a person or a wall. Stripes on clothes there are the cloth's own
folds and weave.

Two savings (`games/hp7b/game.cpp`): the shadow maps are drawn at most 2x, and full-size pictures are not written back to the console's memory. They
bring 3x from 19.4 to 18.0 ms. Four captured frames of Gringotts, replayed at 3x: without the write-back every pixel is the same; with the smaller shadow
maps the picture differs by 52 to 57 dB, which is not visible.
