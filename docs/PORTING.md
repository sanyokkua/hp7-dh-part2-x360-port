# DH2 port log

Harry Potter and the Deathly Hallows – Part 2 (Xbox 360, USA) on the SpeedBreaker runtime, step by step.

Status: in progress, not released. The disc is being extracted into `game-hp7b/`; nothing is recompiled yet.

## 0. Import

Forked 2026-11-28 from `hp7-dh-part1-x360-port` (Harry Potter and the Deathly Hallows – Part 1, Xbox 360) at commit
`20013ba`, by `git archive` into a new folder, with fresh history. Both games run on EA Bright Light's engine. DH1's log
(that repository's `docs/PORTING.md`) holds the history of everything this tree inherits: the recompiler patches
(0016 to 0020), the runtime fixes found while playing DH1 (§§2 to 12 there), and the "Release kit" and "Cutscene skip"
sections that comments in the sources still point to.

The identity changed:

- `SB_GAME` `hp7` -> `hp7b` (`SB_GAME_HP7B`, `SB_VERSION_HP7B`, CMake regex `^(hp7b)$`); title 454108F9 -> 45410955;
  media ID 17BE1865 -> 0F058029; `default.xex` SHA-256 `885309ad…3e247357` (linked exe `Game_FINAL.exe`).
- Program and `OUTPUT_NAME` `hpdh1` -> `hpdh2`; bundle `io.github.sanyokkua.hp7dh2` (installer `….hp7dh2.installer`);
  Windows exe `HP7-DH2`; `SB_FILE_PREFIX` `hp7-dh2` (also the Linux folder and the bug-report zip names).
- The player folder `~/Library/Application Support/Harry Potter and the Deathly Hallows - Part 2` (ASCII hyphen in
  paths); display title with an en dash; `kPickedSubfolder` "Deathly Hallows Part 2 Game"; DMG
  `Harry-Potter-Deathly-Hallows-Part-2-<version>.dmg`.
- GitHub repository `sanyokkua/hp7-dh-part2-x360-port`; `SB_HAS_RELEASES 0` (Check for Updates is off until the first
  release).
- Paths: `game-hp7b/`, `ppc-hp7b/`, `config/hp7b/hp7b.toml`, `manifest_hp7b.inc`, `import_stubs_hp7b.cpp`,
  `scripts/recomp_hp7b.sh`, `build/hp7b`, `runtime/game/hp7b/`. Installer variables `HP7B_*`; the runtime's `NFSMW_*`
  variables keep their names. Tests that are specific to the game were renamed `hp7_*` -> `hp7b_*` (none were left).
- Theme: DH1's silver `#C4C9CE` strokes and antique gold `#B8862E` fills, kept for now.
- `VERSION` 0.1.0; the CHANGELOG holds one `## v0.1.0` entry ("Unreleased: first DH2 build in progress"): the build and
  `tests/game_identity_test.cpp` read it as `## v<VERSION>`.
- `runtime/install/manifest_hp7.inc` and `runtime/kernel/import_stubs_hp7.cpp` were deleted: they are regenerated from
  this disc (`scripts/gen_install_manifest.py`, `scripts/gen_import_stubs.py`). The runtime does not build until the
  manifest exists, and the recompiled code (`ppc-hp7b/`) does not exist yet.
- `docs/research-xenia-dh1.md` was deleted (DH1-specific; it stays in the DH1 repository).
- `patches/xenonrecomp/0017-dh1-update-forms-carry-bdzf-lvehx.patch` keeps its name (provenance); the patches are
  XenonRecomp's, not DH1's addresses.

DH1's game hooks and guest addresses were removed:

- `runtime/game/hp7/frame_time.cpp`, `frame_time_rule.h` and `tests/hp7_frame_time_test.cpp` are gone. Every
  `runtime/game/*.h` interface answers "off" from `runtime/game/hp7b/game_stubs.cpp` (the frame time and movie pacing
  ones too). Settings > Display > Gameplay Frame Rate is hidden until DH2 has its own hook. What DH1's hook did is in
  `runtime/game/hp7b/README.md`.
- `config/hp7b/switch_tables.toml`, `switch_tables_inline.toml`, the `tso_exempt` list, `data_ranges` and
  `secondary_entries` were emptied. The CRT helper addresses stay as DH1's, marked `TODO(DH2)`; `survey/games.py`'s
  `hp7b` entry has no section ranges (they fail loudly until the survey exists).
- Code that mentions a DH1 address now says so (`TODO(DH2)`), or is a note about what DH1 showed (those stay as history).

## 1. Disc / survey

Placeholder, to be filled as the survey is done.

- Title 45410955, media ID 0F058029, XDK 2.0.20500.
- `default.xex`: 7,479,296 bytes, SHA-256 `885309ad787514674f35673287c74db0b2aced1906f2b4b962ec34ff3e247357`; linked exe
  `Game_FINAL.exe`.
- 145 files, 5,473,867,610 bytes. Movies are WMV through XMV, in `hd/` and `pal/`. No Kinect data.
- Extract the disc into `game-hp7b/files` (see DH1's log §1 for the `extract-xiso` command).
- Next: `tools/xexsurvey` on the xex (sections, imports, CRT helpers), then `scripts/gen_install_manifest.py` and
  `scripts/gen_import_stubs.py`, then the switch tables and `scripts/recomp_hp7b.sh`.

## 2. Recompile

- XenonRecomp patch **0021**: DH2's first recompile (`scripts/recomp_hp7b.sh`) left 89 FATALs, all "unrecognized
  instruction": `stdux` 28, `ldux` 22, `stbux` 20, `vpkswus128` 12, `vpkuhus128` 6, `vpkshss128` 1.
  - `ldux`, `stbux`, `stdux`: update forms like `lwzux`/`stwux` and patch 0017's (EA = rA + rB, access, rA = EA;
    plain `PPC_LOAD`/`PPC_STORE`, as every update form).
  - `vpkshss128`, `vpkswus128`, `vpkuhus128`: the code of `vpkshss`, `vpkswus`, `vpkuhus` (same vD, vA, vB operands
    in the decoder, as `vpkshus128`/`vpkswss128`).
  - Tests: `tests/instr/dh2_*.s` (45 tests from `tests/gen_instr_tests.py`, saturation edges included);
    `tests/run_instr_tests.sh`: 617 tests, 0 failures, both default and `cache_registers`.
  - After it: 0 FATALs and 0 `// ERROR` lines in `ppc-hp7b/`. DH1's `ppc-hp7/` recompiled with the new
    XenonRecomp is byte-identical (DH1 uses none of the six).
- `tools/XenonRecomp/build` came with the import as a copy of DH1's and pointed at DH1's folders (its
  `CMakeCache.txt`); it was deleted and configured again here, as `scripts/setup_tools.sh` does.

## 3. First boot (2026-11-28)

The first build (patches 0016-0021, the DH1 runtime unchanged but for `KeSetCurrentProcessType` and
`VdSetDisplayModeOverride`, answered as Xenia does) reached the title at 30 fps with no new fix: legal screen, autosave
notice, the EA and Bright Light WMV logos (XDK XMV player, game code), the title's "Press START button".
`tools/smoke.sh 60` passes, `ctest` 96 of 96. 8 imports stay logging stubs, never called (DH1's set less
`KeInitializeDpc`).

## 4. Addresses (found by fingerprint of DH1's functions, 2026-11-28)

| What | DH1 | DH2 | Evidence |
|---|---|---|---|
| D3D `SetRenderState_PresentInterval` | `sub_82280BD0`, device +13808 | `sub_82382F20`, device **+13872** | `stw r4,13872(r3); blr`, getter after it |
| its call with TWO at device creation | 0x820DE7D4 in `sub_820DE618` | 0x8213FF54 in `sub_8213FD90` | `li r4,2`, then `li r4,8` |
| interval packer (device, 0) | `sub_822853B0` | `sub_823877E0` | only `li r11,1401`; reads +13872; `slwi 8` |
| `SynchronizeToPresentationInterval` | `sub_822857D8` | `sub_82387C08` | `li r4,0; b sub_823877E0` |
| swap (only `VdSwap` caller) | `sub_822857E0` | `sub_82387C10` | |
| game present | `sub_820DBE88` | `sub_8213DD48` | sync at 0x8213DE5C, swap at 0x8213DF5C |
| clock update | `sub_821504A8` | `sub_821CC870` | dt float +72, ms +64; **dt clamped to 100 ms** (new) |
| game clock / real-time clock | 0x824A9A60 / 0x824A9A10 | 0x82721258 / 0x827211A0 | main loop `sub_82370C08` |
| XMV render call | (VP6 in DH1) | `sub_823C2BD8` (vtable slot 19), `Sleep(ms-5)` at 0x823C360C | Carbon's XMV player pattern; game movie frame `sub_823260E8`, open `sub_82327698`, path lang dir + `\` + name + `.wmv` |
| fatal halt | `sub_8226F758` | `sub_82365230` | `li r3,1; bl Sleep; b .-16` |
| OOM message | `sub_820FA1D0` | `sub_82160428` | "Out of Memory by %s heap %d size %d" |
| heap manager pointer | 0x823C8BFC | 0x82609A2C | |
| save loader | `sub_8215A1C0` | `sub_821D7300` | XamContentCreateEx, GetCreator; header 824 bytes (DH1 812) |
| language getter | `sub_8226F378` | `sub_8236FFA8` | English (1) gives `eng_gb`; `eng_us` only by override |
| CRT `memset` (bdzlr) / `memcpy` | `sub_82355E40` / 0x82355910 | `sub_82541260` / `sub_82540D30` | first 24 words identical |
| CRT math | 0x82356058, 0x82356138 | 0x82541480, 0x82541560 | |
| box corners, min/max, float min/max | 0x82110078, 0x82110430, 0x82110548 | 0x82182480, 0x82182838, 0x82182950 | |
| Kinect flag | | `[0x826346A0]+4128` (script `EnableKinect`) | reader not found |

Strings: `Skip_Cutscene` 0x82035D00 (used in the video player `sub_82327C10`), `SkipSelectStart` 0x8203AAB0.

## 5. 60 fps (2026-11-28)

DH1's frame-time hook carries over unchanged in its rule (`runtime/game/hp7b/frame_time_rule.h`) on DH2's addresses
(`runtime/game/hp7b/frame_time.cpp`, section 4): in the interval packer `sub_823877E0` the device's TWO (+13872; XDK 11775
had +13808) becomes ONE while Settings > Display > Gameplay Frame Rate is 60 and no movie frame came in the last 250 ms.
The game clock (`sub_821CC870`, dt at +72) is measured, and DH2 clamps a frame's dt to 100 ms.

- Movies: the XMV player's render call `sub_823C2BD8` marks a movie as playing. Unlike DH1's VP6 player, XMV waits for
  each frame's time itself (`Sleep(ms - 5)` from its audio clock), so the rule is not needed for speed; it keeps the console's
  cadence. The title's and the main menu's backgrounds are movies (`LogosLoop.wmv`, then the menu's), so they run at 30;
  the levels at 60 (as the setting's description says).
- Measured: logos and autosave notice 60.0 fps; Gringotts at 1x 31-37 fps and at Auto (2x) 23-24 fps at the game's 30,
  GPU-bound (GPU 22.4 ms at 1x, 37.6 ms at 2x) — **while another session ran the OotP port and builds on the same Mac**.
  Not a valid number yet; remeasure idle.

## 6. Cutscene skip (2026-11-28)

- **The game's own skip:** B, with the "(B) To skip movie" prompt (frontend screen `ScreenSkipMovie`), but **only for a movie
  this save has seen before**: `sub_822DE628` keeps a 32-slot seen list at save+308 (`sub_8236F438`) and shows the prompt and
  arms the skip (state `[0x8273AAB0]` = 1) only on a repeat. The check (`sub_822DE700`, every movie frame) is action 172 = B
  pressed edge (table 0x82610EC8). Logos never. The skip stops the movie, its Wwise audio (`DH2_CS*.pck`) and the level
  script's timeline.
- **The port** (`runtime/game/hp7b/cutscene_skip.cpp`): `sub_8236F438` (one caller) still records the movie but always
  answers "seen", so every story cutscene offers the game's own B skip. Verified: B 23 s into a first-time CS01 on a new
  profile: autosave 1 s later, then the in-engine cart ride and the "Gringotts" title card, as after the natural end.
- **Removed:** DH1's Start/Back skip (an end of file to the movie's reads). In DH2 it ended only the picture. Owner's play
  2026-11-28: CS01 skipped, its sound went on into the level; CS02 skipped at 10 s, then 140 s of black screen with the
  cutscene's sound (the level waits for the cutscene's timeline; Hogsmeade loaded at the moment CS02 would have ended).
- Movies are opened as `HD\<language>\<name>.wmv` first (not found), then `HD\<name>.wmv`.

## 7. Testing notes

- Title: START (or A) opens the main menu (Story Mode, Challenge Mode, Options, Extras). `NFSMW_INPUT_SCRIPT=
  "18-44/1:A,62:A"` reaches New Game, difficulty and CS01 from a fresh profile.
- A throwaway HOME with a `settings.toml` that lacks `[app] last_version` opens the runtime's "What's new" note, which
  takes the pad's input (`[ui] What's new closed` in the log): scripted presses then look ignored by the title. Write
  `[app]\nlast_version = "0.1.0"` into test settings.
- The game polls `XamInputGetKeystrokeEx` with flags 2 (keyboard/chatpad); "not connected" is the right answer.
- Audio: XMA only for the title and story-text music; gameplay and cutscene sound (Wwise `DH2_CS*.pck`) is not XMA. The mix
  is never silent in play (`NFSMW_AUDIO_LOG=1`: rms 0.02-0.11).
- Soak: 10 min (Continue, CS01, Gringotts walk and combat with Stupefy, 1x, 60): no crash, no stub, no halt.
