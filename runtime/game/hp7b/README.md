# Game hooks for Deathly Hallows - Part 2

| File | Hook (DH2 addresses, found by fingerprint; docs/PORTING.md §4) | What it does |
|---|---|---|
| `frame_time.cpp` (+ `frame_time_rule.h`, `tests/hp7b_frame_time_test.cpp`) | `sub_823877E0` (D3D present-interval packer; device +13872), `sub_821CC870` (game clock update, 0x82721258), `sub_823C2BD8` (XMV player's render call) | Settings > Display > Gameplay Frame Rate 30/60: present interval ONE instead of the game's TWO while the setting is 60 and no movie plays; the `[perf]` world stats and `game/movie_pacing.h` |
| `cutscene_skip.cpp` | `sub_8236F438` (the save's seen-movies check, one caller: `sub_822DE628`) | The game's own B skip ("(B) To skip movie") on every story cutscene, first viewings included |
| `game_stubs.cpp` | none | The other `game/*.h` interfaces answered "off": no Smooth Motion, language, split-screen or Hor+/Vert+ hooks; their settings rows are hidden |

Every hook patches recompiled functions or reads guest data by address. Addresses belong to one `default.xex` (title
45410955, `Game_FINAL.exe`, XDK 2.0.20500); none of the earlier ports' addresses apply.

## DH1's frame-time hook (the model for DH2's)

This tree was forked from the Deathly Hallows - Part 1 port (`sanyokkua/hp7-dh-part1-x360-port`, commit `20013ba`).
DH1's hook is gone from here and stays in that repository as a reference.

| DH1 file (at `20013ba`) | DH1 addresses (not DH2's) | What it did |
|---|---|---|
| `runtime/game/hp7/frame_time.cpp` (+ `frame_time_rule.h`, tested by `tests/hp7_frame_time_test.cpp`) | `sub_822853B0` (D3D's present-interval packet, from `SynchronizeToPresentationInterval` `sub_822857D8`); device +13808 (`D3DRS_PRESENTINTERVAL`, set to TWO once by `sub_820DE618` through `sub_82280BD0`); `sub_821504A8` (a clock's update; the game clock was 0x824A9A60: dt at +72, total ms at +48); `sub_8225D190` (the VP6 player's frame; +496 open stream, +644 frames decoded) | Settings > Display > Gameplay Frame Rate (30 or 60, `game/frame_time.h`), the `[perf]` world stats and `game/movie_pacing.h`. Present interval ONE instead of the game's TWO while the setting is 60 and no movie plays; the game times its world by its clock, so nothing else changes. |

DH2 has its own version on DH2's addresses (table above).

## Removed earlier: the Half-Blood Prince hooks

DH1 had already removed these (they belong to HBP's `default.xex`, EA UK's engine). The code stays in the HBP repo
(`sanyokkua/hp6-hbp-x360-port`, commit `5264234`, folder `runtime/game/hp6/`).

| HBP file | HBP addresses | What it did |
|---|---|---|
| `xapi_threads.cpp` | `sub_823EF718` | XAPI `GetExitCodeThread`: the game read the KTHREAD's signal state and exit status itself, but the runtime's thread handles are host objects, so a thread looked alive forever. Answered from the runtime's own thread state instead (TRUE and 259 while running). The same function exists in every game that links the XDK's XAPI; look for it by its body (`ObReferenceObjectByHandle`, then reads at +4 and +0x140). |
| `frame_time.cpp` | `sub_823AC3B8` (D3D `SetRenderState_PresentInterval`), `sub_82553EB0` (the main loop's scheduler), several data addresses | Gameplay Frame Rate for HBP's engine (EA UK). Superseded by DH1's for this engine. |
| `tiling_guard.cpp` | `sub_823BF940` (D3D `EndTiling`), `sub_823BF2A0` (`BeginTiling`); device offsets +12748, +12724 | `EndTiling` with a tile count set and no surface read surface+36 at guest 0x24 (a bus error), after a long host stall. The guard skipped that call and logged it. Another game on the same XDK D3D may need it; the device offsets depend on the XDK version. |
