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
- GitHub repository `sanyokkua/hp7-dh-part2-x360-port`; `SB_HAS_RELEASES 1` (Check for Updates asks its
  releases; before the first release it answers "no release", HTTP 404).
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

## 8. Performance (2026-11-28)

Goal: 60 fps gameplay at Gameplay Frame Rate 60 on the M1 Pro. Method as DH1 §11-§13 and `PORTING_DOCS/process.md` §4:
`NFSMW_GPU_TIMING=1`, one frame's passes with `NFSMW_PASS_PROFILE=<frame>`, gains as paired windows in one run
(`NFSMW_AB=<mask>`). Hogsmeade from the owner's save (Continue; the A presses of §7), Gringotts from the start-of-game
save (Continue, B skips CS01). Every run had a Jellyfin x264 transcode on 6-8 CPU cores beside it (GPU idle otherwise);
the window was the default 1280x720 points (2560x1440 pixels, so Auto = 2x).

**Where a 2x frame goes.** The GPU is the limit at 1.5x and 2x: the guard stalls (12-16 ms/frame) are the render
worker waiting for the dynamic vertex ring, as DH1 §11. At 1x the frame is vsync-paced (GPU 12.7 ms) and the CPU
keeps up under the transcode load: per-thread CPU at 1x in Gringotts (60.0 fps) was `g8` (the game's main thread)
380 ms/s = 6.3 ms a frame, `nfsmw-cp` 7.5 ms, `g33` a whole core (a polling thread, as DH1's `g21`). So the main
thread doesn't limit yet and `tso_exempt` stays empty (DH1 §13's criteria apply when it does).

One Hogsmeade gameplay frame (~1700 draws, 4.8M indices: 2.6M into the shadow cascades, 2.2M into the scene; 38-41
passes, 31 resolves), GPU time by part, before the fixes below (`NFSMW_PASS_PROFILE`, frame 4500; gap marks cost a
little each):

| Part | 1x (ms) | 2x (ms) | What it is |
|---|---|---|---|
| Main lit pass | 4.0 | 6.3 | ~320 draws, `ps_70d8a9ad4ab4d1d4`: 4 shadow-map taps (3072x1024 depth, 6144x2048 at 2x), 2 screen-space buffers, 5 textures, a cube map |
| Scene colour + depth resolves | 1.3 | 2.5 | 5 colour copies of the 1152x720 scene a frame (0.42 ms each at 2x: 4 samples into the hosted scaled texture, the 1x average into memory and the fused 1x texture) and its depth |
| Shadow cascades: casters | 1.2 | 2.1 | 3 x 1024x1024 (2048x2048 at 2x: the cascades scale with Internal Resolution) |
| Depth/normal pre-pass | 1.2 | 1.7 | 304 draws |
| Barriers and sync before passes | 1.3 | 1.5 | the "+ before" of each pass |
| Shadow: cascade resolves, slot fills, map load | 0.3 | 1.4 | 3 depth resolves into the 3072x1024 map (0.37 ms each at 2x), 1484 fresh scaled slots filled (0.18), the map untiled from the pool (0.13) |
| Other scene passes | 0.7 | 1.5 | sky, alpha, particles, a 4-draw pass, a quarter-res pass and its resolves |
| Bloom chain | 0.8 | 0.8 | 288x180 / 144x90 / 72x45 passes, each a resolve: mostly barrier latency |
| Draw clears (scene + shadow) | 0.4 | 1.0 | each clear is two one-draw passes, see below |
| Full-screen shadow/light pass | 0.1 | 0.3 | `ps_fc3a48c5b508f555` |
| **Total (in passes + between)** | **11.3** | **19.0** | + post-processing 0.7 (window) = GPU busy 12.6 / 21.7 |

What scales with resolution and what doesn't (`NFSMW_GPU_EXP` experiments, 2x, separate runs, GPU busy 21.7 ms):
- **Vertex and per-draw work is ~4.5 ms at any resolution.** Bit 128 (new: every draw scissored to one pixel) leaves
  the main pass at 2.1 ms (of 6.25), the pre-pass 1.1, the cascades ~1.25: the game's geometry (1.6M triangles a
  frame), drawn five times (three cascades, the pre-pass, the main pass).
- **Textures: 4.2 ms** (bit 8, placeholders: 17.5 ms), of it 3.2 ms the 1024+ texel ones (new bit 32: 18.5 ms; render
  targets and the shadow map, the main pass's 4 shadow taps first) and 0.8 ms the rest (new bit 64: 20.9 ms).
  Anisotropic filtering costs nothing measurable (off 21.6, 4x 21.7, 16x 21.8 ms).
- **Pass loads and stores.** With bit 128 a one-draw clear pass still costs 0.12-0.18 ms at 2x: the tile GPU loads and
  stores the whole 2400x1440 colour+depth (or 2048x2048 depth) target around one rectangle.

**Fixes** (both on by default, generic in `gpu/renderer.cpp`; backport candidates for hp5, hp6, DH1, ProStreet,
Undercover; picture checked below):

| Fix | Root cause | Switch / test | Paired gain at 2x (Hogsmeade) |
|---|---|---|---|
| Plain vertex shaders (`a458192`) | Every translated vertex shader carried the rectangle-list path (three source vertices and three copies of the 16 interpolators) for every draw, which raised its register use | `NFSMW_VS_PLAIN=0`, `NFSMW_AB=4`; `rect_list_test` (the variant split) | GPU 21.7 -> 21.3 ms, 46.0 -> 46.9 fps |
| Untouched pages not filled (`f978d51`) | The first cascade's address range holds the other two cascades' tiles (32 of each row's 96 tiles are its own): ~1480 fresh scaled slots a frame were filled from the 1x data, which the next two cascades then wrote whole | `NFSMW_RESOLVE_UNTOUCHED=0`, `NFSMW_AB=8`; `resolve_cover_test` (`PageUntouched` against the resolve shader's address of every pixel) | 21.05 -> 20.9 ms, 47.5 -> 47.8 fps |

New diagnostics (`7485301`): `NFSMW_DUMP_SHADERS=<dir>` (each shader's GLSL), `NFSMW_LOG_PS_TEXTURES=1` (each shader
pair's textures: size, format, address), `NFSMW_GPU_EXP` bits 32, 64 and 128 (above).

Picture: `NFSMW_AB=12` with every frame dumped across a window boundary (both fixes off in frame 4319, on in 4320;
the pause menu over Hogsmeade, 2x): the PSNR between the two frames (41.2 dB) is that of two frames inside one window
(40.9-41.8 dB), and both difference images show only what moves (embers, the menu's sparkle, mist); the scene, its
shadows, lighting and bloom are the same.

Paired at 1.5x (`NFSMW_AB=12`, both fixes): GPU 18.6 -> 18.1 ms, 53.9 -> 55.4 fps.

**After the fixes** (gameplay, Gameplay Frame Rate 60, separate 110-130 s runs, last windows; the view differs a
little between runs, so ±0.5 ms):

| Internal resolution | Hogsmeade fps / GPU ms | Gringotts fps / GPU ms |
|---|---|---|
| 1x | **60.0** / 12.7 | **60.0** / 12.0-12.5 |
| 1.5x | 57.5 / 17.4 | 55-57 / 17.5-18.3 |
| Auto (2x) | 48.3 / 20.7 | 45.6-46.8 / 21.3-21.9 |

The owner's settings (fullscreen on the MacBook Pro's display, HDR on, AA, bicubic + sharpening, 1.5x): 52.5 fps, GPU
19.0 ms; with `NFSMW_HDR=0` 56.0 fps, 17.9 ms. HDR's offscreen scene and UI targets and its composite at the display's
size cost ~1.25 ms a frame there (post-processing 2.21 -> 0.96 ms); bicubic over linear ~0.55 ms, AA ~0.3 ms.

**Auto on an M1 Pro-class built-in GPU** (not changed; the rule is `WantedRenderScale` in `gpu/renderer.cpp`, budget 4
= 2x2 for an integrated GPU, `video/scale_budget.h` for per-game budgets such as Carbon's): 2x can't reach 16.7 ms here
(20.7-21.9 ms after the fixes), 1.5x is 1-1.5 ms short (55-57 fps, uneven pacing), 1x holds 60 with ~4 ms to spare.
Recommendation: with Gameplay Frame Rate 60, DH2's Auto on an integrated GPU of the M1 Pro's class picks **1x** (or a
Carbon-style half-step budget that stops at 1x1 there); with Gameplay Frame Rate 30 it keeps 2x (21 ms < 33 ms). Larger
GPUs (M-series Max/Ultra) are unmeasured.

**What remains at 2x** (~20.7 ms), largest first, and the ideas not done:
- The main lit pass (6.3 ms: ~2.1 vertex, ~4.1 pixels, most of that its four shadow-map taps on the 6144x2048 scaled
  map) and the geometry drawn five times (~4.5 ms). Inherent to the game's content at this scale; the cascades follow
  Internal Resolution (a 1x shadow map at 2x would be cheaper but a softer picture than now).
- Scene colour resolves, 5 a frame at ~0.42 ms (2x): the hosted scaled copy, the 1x average and its memory store in one
  shader. A colour version of the deferred shadow resolve (DH1 §12) doesn't help here: the game draws into the scene
  target right after each copy while the copy is sampled.
- Draw clears (~1 ms at 2x, ~0.4 at 1x): the game clears each surface as a 1x strip and a 4x half-pitch rectangle
  (gpu/draw_clear.h), so each clear is two one-draw passes in two images plus two propagation blits, and the pass after
  it loads the whole target again. Idea: draw a clear aimed at the 4x layout into the open 1x pass (the rectangle mapped
  2x2, `posScale` scaled) and bring the 4x layout up to date only if something other than a clear uses it.
- The bloom chain (~0.8 ms): eight tiny passes, each followed by a resolve and a barrier; mostly latency.
- HDR output at the display's size (~1.25 ms, above): a composite that scales the picture itself would drop the
  offscreen scene target.

## 9. Overlay audit (2026-11-28)

Every row the overlay shows on a Mac, on the dev build (M1 Pro, built-in 120 Hz screen, 2560x1440 window), from the
owner's Hogsmeade save (Continue, gameplay from ~53 s). Rows were changed live through the overlay (`NFSMW_UI_KEYS`: F1,
arrows, Return, E for the next page, Shot) or by environment variable at launch. The game is paused under the menu, so
shots in one menu visit differ only by the setting: luma and PSNR are over the 400-pixel strip left of the panel (two
baseline shots of the same visit: identical, PSNR inf). Fps from the `[perf]` line within one run.

| Row | How verified | Evidence | Verdict |
|---|---|---|---|
| Fullscreen | `NFSMW_FULLSCREEN=1` | `screen 1728x1117 (fullscreen)`, swapchain 3456x2104 against 2560x1440 | works |
| V-Sync | `NFSMW_VSYNC=0` | `present mode IMMEDIATE (V-Sync off)` against `FIFO (V-Sync on)` | works |
| Gameplay Frame Rate | live 60 -> 30 -> 60 in Hogsmeade; restart at "30" | one run: 60.0 fps (GPU 12.8 ms, world 120 frames, 0 with 2+ steps) -> 30.0 fps (GPU 21.6 ms, 120 of 120 with 2 steps) -> 60.0 fps again. At "30" from launch: 30.0 fps in play. The menu's background movie at "60": 30.0 fps (`movie playing: the game's own interval`) | works |
| Internal Resolution (Auto) | follows Gameplay Frame Rate live (commit cbc56b9) | 60 -> 30: `internal resolution 1x1 -> 2x2 (2560x1440, auto ...)`; 30 -> 60: `2x2 -> 1x1 (... at most 1 host pixel(s) per guest pixel for the 60 fps setting)`; launch at "30": 2x2 | works |
| Internal Resolution (fixed) | live Auto -> 1x -> 1.5x -> 1x -> Auto | `1x1 -> 1.5x1.5 (1920x1080, setting)`, `upscaling: bicubic, 1728x1080 -> 2560x1440`; PSNR 37.2 dB at 1.5x | works |
| Brightness | live 0 -> +5 -> 0 | luma 53.8 -> 80.5 (PSNR 19.5 dB) | works |
| Xbox 360 Display Gamma | live On -> Off -> On | luma 53.8 -> 58.3 (PSNR 34.7 dB); tone line `the game's ramp #1` | works |
| HDR Output | `NFSMW_HDR=1` | `HDR: Auto chose Extended Linear (potential headroom 16.00)`, `swapchain: HDR (R16G16B16A16_SFLOAT, extended linear sRGB, up to 1.00x)` | works (needs an EDR display with headroom) |
| HDR Strength | `NFSMW_HDR_STRENGTH=4x` | read by the presenter (peak = min(headroom, strength)); the display gave 1.00x headroom, so no visible change | kept, unproven on this screen |
| Anti-Aliasing | live Off | PSNR 42.0 dB | works |
| Upscaling | live Bilinear | `upscaling: bilinear, 1152x720 -> 2560x1440`; PSNR 45.8 dB | works |
| Sharpening | live 0.30 -> 0.65 | PSNR 55.5 dB (1x picture enlarged 2.2x) | works |
| Anisotropic Filtering | live Auto -> Off | PSNR 40.7 dB; boot `anisotropic filtering: 4x` for Auto | works |
| Mipmaps | live Off -> On | `mipmaps off: 395 textures dropped`; PSNR 36.7 dB | works |
| Master Volume | live 100 -> 80 -> 100 % | `[audio] gain 0.6400 (volume 80%)` ... `gain 1.0000` | works |
| Mute | live On, Off | `gain 0.0000 (volume 80%, muted)`, then `gain 0.6400` | works |
| Mute in Background | live On, then `FocusLost` / `FocusGained` | `gain 0.0000 (volume 100%, muted in the background)`, `gain 1.0000` on focus | works |
| Stick Deadzone | `NFSMW_VIRTUAL_PAD` (the device path) | 0.08: LX 0.05 -> game 0, 0.20 -> 4273; 0.25: 0.20 -> 0, 0.40 -> 6553 | works |
| Trigger Deadzone | `NFSMW_VIRTUAL_PAD` | 0.02: RT 0.01 -> 0, 0.10 -> 21; 0.15: 0.10 -> 0, 0.30 -> 45 | works |
| Vibration | virtual pad, RT held (casting) in Hogsmeade; live Off | DH2 calls `XamInputSetState` per cast: `rumble: game low 8550, high 17925; Vibration on` and the SDL pad gets `rumble low 8550, high 17925`; after Off: `Vibration off (the controller gets 0)`, the pad gets nothing | works; a real pad's motors not tried |
| Controls (24 rows, 2 keys each) | live: Right Trigger set to G, then reset (Delete) | `keys.right_trigger space -> g`, `g -> space`; the key map is unit tested (`key_map_test`, `key_names_test`). Scripted key events don't change SDL's keyboard state, so the game reading the new key needs a person | kept, not run live |
| Performance Overlay | live On, menu closed | box top left: `60 fps 16.7 ms`, CPU render 5.5 ms, GPU 10.6 ms, 1717 draws | works |
| Save Bug Report | live | `[bugreport] saved .../hp7-dh2-bug-report-v0.1.0-...zip (5 files, 3.1 MB)`: README, system.txt (the settings in effect), settings.toml (as saved), the log, a screenshot. No Desktop in the test HOME, so it went to the player folder | works |
| Check for Updates | live, `NFSMW_UPDATE_URL` = a canned GitHub 404 | dialog "Couldn't check for updates: GitHub found no release of Harry Potter and the Deathly Hallows - Part 2 (HTTP 404)"; `[update] check failed: HTTP 404`. Checks only when pressed | works (see below) |

Hidden already (unchanged): Frame Rate, Language, Smooth Motion, Cooler Colors, Shadow Resolution, Aspect Ratio, HDR
Format, HDR Paper White, Asynchronous Shaders, Screen Resolution (iOS only), the wheel page.

Found:
- Gameplay Frame Rate's help said "Needs Frame Rate at 60", a row this build never shows: removed
  (`settings_offered_test` checks it).
- `SB_HAS_RELEASES` is 1 (`runtime/game/game_info.h`, `game_identity_test`), as in DH1: Check for Updates is shown.
  Until the first GitHub release it answers with the 404 message above; after it, it works as in the other ports.

## 10. Release 0.1.0 checks (2026-11-28)

- `tools/make_dmg.sh`: DMG 12 MB, LGPL source archive 11 MB; kit 102 objects, 70 recompiled sources;
  `dmg_no_game_code: PASS` (720 files, 1024 code windows). Took 3 min (deps built first with
  `scripts/macos/build_deps.sh build/deps`, never copied from another port).
- Clean install from the mounted DMG with the ISO (`HP7B_NO_UI=1`, throwaway HOME): 118 s on an M1 Pro while another
  build ran; app 68 MB, game files 5.1 GB. The installed app passes `tools/smoke.sh 60` and `check_app.py`.
- `tools/publish_check.sh`: PASS.
- Stub soak: 5 min of Hogsmeade combat with `NFSMW_STUB_CONTINUE=0` (an unimplemented import ends the game): none hit.
  Quit Game (overlay, Quit in the prompt): exit 0, settings saved.
- Screenshots (`docs/screenshots/`): the game's presented frames at 2x (`NFSMW_CHECK_PRESENT_SEC`), no overlay.
- Rebuild the DMG from the release commit before publishing (the one above is from a5d0614).
