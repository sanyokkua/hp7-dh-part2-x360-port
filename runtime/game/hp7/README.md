# Game hooks for Deathly Hallows - Part 1

| File | DH1 addresses | What it does |
|---|---|---|
| `frame_time.cpp` (+ `frame_time_rule.h`, tested by `tests/hp7_frame_time_test.cpp`) | `sub_822853B0` (D3D's present-interval packet, from `SynchronizeToPresentationInterval` `sub_822857D8`); device +13808 (`D3DRS_PRESENTINTERVAL`, set to TWO once by `sub_820DE618` through `sub_82280BD0`); `sub_821504A8` (a clock's update; the game clock is 0x824A9A60: dt at +72, total ms at +48); `sub_8225D190` (the VP6 player's frame; +496 open stream, +644 frames decoded) | Settings > Display > Gameplay Frame Rate (30 or 60, `game/frame_time.h`), the `[perf]` world stats and `game/movie_pacing.h`. Interval ONE instead of the game's TWO while the setting is 60 and no VP6 movie plays; the game times its world by the clock, so nothing else changes. `docs/PORTING.md` §10 |

`game_stubs.cpp` answers every other interface in `runtime/game/*.h` with "off", so the runtime links and runs
without those game-specific hooks.

## Removed at the fork: the Half-Blood Prince hooks

This tree was forked from the Half-Blood Prince port (`sanyokkua/hp6-hbp-x360-port`, commit `5264234`, folder
`runtime/game/hp6/`). Three hook files were left out of this build. They patch recompiled functions by guest address,
and those addresses belong to HBP's `default.xex` (EA UK's engine). Deathly Hallows - Part 1 is EA Bright Light's engine, a different
program with different function names, so none of them applies here. The code stays in the HBP repo at that commit
as a reference for what each one did and how it was found:

| HBP file (at `5264234`) | HBP addresses | What it did |
|---|---|---|
| `runtime/game/hp6/xapi_threads.cpp` | `sub_823EF718` | XAPI `GetExitCodeThread`: the game read the KTHREAD's signal state and exit status itself, but the runtime's thread handles are host objects, so a thread looked alive forever (a skipped movie left the main thread spinning). Answered from the runtime's own thread state instead (TRUE and 259 while running). The same function exists in every game that links the XDK's XAPI; look for it by its body (`ObReferenceObjectByHandle`, then reads at +4 and +0x140). |
| `runtime/game/hp6/frame_time.cpp` | `sub_823AC3B8` (D3D `SetRenderState_PresentInterval`), `sub_82553EB0` (the main loop's scheduler); data `0x8299C970` (vblanks per picture), `0x8283596C` (refresh Hz), `0x82A92688` (picture step), `0x82A92698` (clocks: real, picture, world); also `sub_825697D0`, `sub_825671A0`, `sub_825548A8`, `sub_82554D98`, `sub_824D6730`, `sub_825678F8` in its comments | Settings > Display > Gameplay Frame Rate (30 or 60) and the `[perf]` world stats (`game/frame_time.h`). Present interval ONE instead of TWO in the levels and a picture step of one vblank; the world keeps its own fixed step (25 Hz in HBP). Needs the engine's time keeping worked out first (see `docs/PORTING.md` of the HBP repo, section "60 fps"). |
| `runtime/game/hp6/tiling_guard.cpp` | `sub_823BF940` (D3D `EndTiling`), `sub_823BF2A0` (`BeginTiling`); device offsets +12748 (tile count), +12724 (tile surface) | `EndTiling` with a tile count set and no surface read surface+36 at guest 0x24 (a bus error), 1 to 3 times in 5 runs, after a long host stall. The guard skips that call and logs it. Another game on the same XDK D3D may need the same guard; the device offsets depend on the XDK version. |

`game_stubs.cpp` here is HBP's. The D3D functions (`SetRenderState_PresentInterval`, `BeginTiling`, `EndTiling`) are
XDK library code, so they are the first candidates to look for by fingerprint in DH1. DH1's XDK (11775) D3D keeps the
present interval at device +13808 (HBP's 7776: +13596), and its swap no longer packs it: a separate
`SynchronizeToPresentationInterval` packet does.
