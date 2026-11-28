# DH1 port log

Harry Potter and the Deathly Hallows – Part 1 (Xbox 360, USA) on the SpeedBreaker runtime, step by step.

## 0. Import

Forked 2026-11-27 from `hp6-hbp-x360-port` (Harry Potter and the Half-Blood Prince, Xbox 360) at commit `5264234`, by
`git archive` into a new folder, with fresh history (first commit `2efdd7f`). The Half-Blood Prince log (that repository's
`docs/PORTING.md`) explains the runtime pieces this port reuses.

The identity changed:

- `SB_GAME` `hp6` -> `hp7` (`SB_GAME_HP7`, `SB_VERSION_HP7`); title 454107FA -> 454108F9; `default.xex` SHA-256
  `6501874d…b335471e` (media ID 17BE1865, linked exe `Game_FINAL.exe`).
- Program and `OUTPUT_NAME` `hphbp` -> `hpdh1`; bundle `io.github.sanyokkua.hp7dh1` (installer `….hp7dh1.installer`);
  Windows exe `HP7-DH1`; `SB_FILE_PREFIX` `hp7-dh1` (also the Linux folder and the bug-report zip names).
- The player folder `~/Library/Application Support/Harry Potter and the Deathly Hallows - Part 1` (ASCII hyphen in
  paths); display title with an en dash; `kPickedSubfolder` "Deathly Hallows Part 1 Game"; DMG
  `Harry-Potter-Deathly-Hallows-Part-1-<version>.dmg`.
- GitHub repository `sanyokkua/hp7-dh-part1-x360-port`; `SB_HAS_RELEASES 0` (Check for Updates is off until the first
  release).
- Paths: `game-hp7/`, `ppc-hp7/`, `config/hp7/hp7.toml` (the folder is made when the disc is surveyed),
  `manifest_hp7.inc`, `import_stubs_hp7.cpp`, `scripts/recomp_hp7.sh`, `build/hp7`. Installer variables `HP7_*`; the
  runtime's `NFSMW_*` variables keep their names.
- Theme: silver `#C4C9CE` strokes, antique gold `#B8862E` fills.
- `runtime/install/manifest_hp7.inc` and `runtime/kernel/import_stubs_hp7.cpp` were deleted with the HBP ones: they are
  regenerated from this disc (`scripts/gen_install_manifest.py`, `scripts/gen_import_stubs.py`). The runtime does not
  build until the manifest exists.
- The CHANGELOG heading is `## v0.1.0 (unreleased)`: the build and `tests/game_identity_test.cpp` read the
  entry as `## v<VERSION>`.

The Half-Blood Prince hooks were removed. DH1 is EA Bright Light's engine, not EA UK's, so the HBP addresses
(`GetExitCodeThread`, the present interval and scheduler, `EndTiling`) mean nothing here. What each did, and where it
lives in the HBP repository, is in `runtime/game/hp7/README.md`. Every `runtime/game/*.h` interface answers "off" from
`runtime/game/hp7/game_stubs.cpp`. Settings > Display > Gameplay Frame Rate was hidden until DH1's own frame-time hook
(§10, `runtime/game/hp7/frame_time.cpp`).

## 1. Disc / survey

The DH1 disc is a different engine from OotP/HBP: EA Bright Light's own (`Game_FINAL.exe`,
`z:\DH\dev\code\libs\{Npc,Entity,Gfx,…}`). It has no `eauk_`, RenderWare, Havok or BIGF `.big` files.

- ISO (USA, En/Fr/De/Es/It): 242 files, 6,856,739,857 bytes, XGD2 (game partition at 0xFD90000). Extract it with
  `tools/extract-xiso/build/extract-xiso -x <iso> -d game-hp7` (the options come before the image name), then rename
  the folder to `files`.
- Contents:
  - Levels: `<prefix>_<level>.bin.gz`, which are raw zlib (`78 DA`), not gzip, each with an `_anim.bin`.
  - Front end: `frontend~frontend*_<lang>.bin.gz`.
  - Audio: Wwise `.pck` (AKPK): `Deathly_Hallows.pck`, `DH1_Streamed.pck`, `DH1_<Language>.pck`.
  - Movies: VP6 (`MVhd`) in `HD/` and `PAL/`.
  - Kinect: `kinect.xex` and `kinect/`.
  - PIRS packages: `AvatarAssetPack`, `database.xmplr`, `nuiidentity.bin.be`, `nxeart`.
  - No `saves/` on the disc.
- `default.xex`: 4,923,392 bytes, SHA-256 `6501874d…b335471e`, title 454108F9, media 17BE1865, version 4,
  encrypted, **basic** compression. XDK 2.0.11775 (HBP 7776), VS2010 (C/C++ 16.0.10224).
- Image 0x82000000–0x825B0000, entry 0x82279740. `.rdata` 0x82000400–0x820A38AC, `.pdata` 0x820A3A00–0x820B5008,
  `.text` 0x820C0000–0x823B4244, `.data` 0x823C0000–0x82500138, `.XBMOVIE` (12 bytes), `.reloc` up to 0x825612D8.
- 174 imports (43 XAM), none new against the earlier ports. 9 are not implemented by the runtime and are stubbed in
  `import_stubs_hp7.cpp`: `KeInitializeDpc`, `KeInsertQueueDpc`, `MmMapIoSpace`, `NtReadFileScatter`,
  `ObCreateSymbolicLink`, `ObDeleteSymbolicLink`, `RtlFreeAnsiString`, `RtlUnicodeStringToAnsiString`,
  `XexGetProcedureAddress`. Implement each one when the game is seen calling it.
- The install manifest (`manifest_hp7.inc`) has 240 files and 6,845,974,125 bytes (`$SystemUpdate` is left out).
  `kinect.xex` and `kinect/` stay in it, so the disc check covers the whole disc; Kinect mode is not ported.
- CRT helpers (xexsurvey byte patterns): savegprlr 0x82355860, restgprlr 0x823558B0, savefpr 0x82355EE0,
  restfpr 0x82355F2C, savevmx 0x8235AD40 / 0x8235ADD4, restvmx 0x8235AFD8 / 0x8235B06C.
- `tools/xexsurvey` is built by hand. Its compile line is in §2.

## 2. Recompile

`tools/xexsurvey`:

```
X=tools/XenonRecomp; clang++ -std=c++20 -O2 -include cstdlib -I$X/XenonUtils -I$X/thirdparty/fmt/include -I$X/thirdparty \
  survey/xexsurvey.cpp $X/build/XenonUtils/libXenonUtils.a $(find $X/build -name '*.a' ! -name libXenonUtils.a) -o tools/xexsurvey
```

- **XenonAnalyse found 0 jump tables** at first. VS2010 builds the address as `lis` / `slwi` / `addi` / `lwzx`, with
  the index shift between the two halves, and puts `nop`s inside the byte and halfword sequences. There are 202
  `bctr`s: 56 absolute tables, 3 halfword-offset, 2 byte-computed, and the rest are pointer calls.
  - XenonRecomp patch **0016** fixes this: the match skips `nop`s, there are two shift-first patterns, and
    `ReadTable` finds each `lis`/`addi` pair by instruction. Now 60 tables are found;
    `find_missing_tables.py` adds the last one (its bounds check is too far back).
  - OotP's and HBP's `switch_tables.raw.toml` are byte-identical with the patch.
- First recompile: 966 FATALs for 18 instructions VS2010 uses and the NFS/HP games didn't:
  - `bdzf`; `addc`, `addme`, `subfze(.)`
  - update loads `lfsu`/`lfsux`/`lfdu`/`lhzu`/`lhzux`/`lhau`/`lbzux`/`lwzux`
  - update stores `sthu`/`sthux`/`stfsux`/`stfdu`
  - `lvehx`

  XenonRecomp patch **0017** adds them.
- `leaf_switch_bounds.py` found 11 leaf functions with jump tables. It cleared the 195 "switch case outside its
  function" and 48 "branch to a non-function start" FATALs.
- The generated C did not compile at first: `sub_8232FAB0` ends a `bdz` chain in tail-branch stubs after the
  function, and `bdz` always printed a `goto` to a label the function doesn't have. XenonRecomp patch **0018**
  turns CTR branches (`bdz`, `bdnz`, `bdzf`, `bdnzf`, `bdnzt`) to an address outside the function into a
  conditional tail call.
- XenonRecomp patch **0019**: the function analysis took `bdzlr`/`bdnzlr` as an unconditional `blr` (it tested
  only BO's "ignore the condition" bit, not "ignore CTR"). The CRT `memset` (`sub_82355E40`, a leaf with no
  `.pdata`) ends in `stb; bdzlr; stb; bdzlr; stb; blr` and was cut after the first `bdzlr`, so its tail stored
  one byte where it should store 2 or 3 (the rest became the dead functions `sub_82355ED0`/`sub_82355ED8`). It
  is the only such site in DH1; the regenerated C differs only in `memset`. See §4.
- XenonRecomp patch **0020** (speed only, §13): `cache_registers` (registers as locals, stored back to `ctx` around
  calls and returns; the GPR/FPR save/restore helpers inline) and `tso_exempt` (plain guest accesses in the listed
  functions under `SB_GUEST_TSO`). The generated C grows from 52 to 102 MB; `hpdh1` still builds in ~35 s.
- Result: 0 FATAL, 0 `// ERROR`, 57 files, 78 MB. The full build takes 32 s wall time (271 s CPU) on an M1 Pro
  with 10 cores. `ctest`: 85 of 85 pass.

## 3. Boot / hooks

No game hooks are needed to boot. The XAPI GetExitCodeThread that OotP and HBP needed isn't linked: the 4 callers
of `ObReferenceObjectByHandle` are Set/GetThreadPriority and affinity. Three runtime bugs stopped the boot, all
in generic kernel code (§4). It boots to the logos, the autosave notice and the title at 30 fps, and from New
Game through the difficulty menu, loading, the Malfoy Manor cutscene and the Seven Potters sky chase.

How they were found:
- Temporary `PPC_FUNC` probes in `runtime/game/hp7/debug_probe*.cpp`, never committed.
- An xref helper: the `.pdata` function containing an address, and its `bl` callers.
- A probe generator that hooks every direct callee of a function and logs the ones returning something other
  than 1.
- `NFSMW_TRACE=1`.

Game facts:
- Fatal halt: `sub_8226F758`, which loops on `Sleep(1)`. Out of memory: `sub_820FA1D0` →
  "Out of Memory by %s heap %d size %d".
- Heap manager: 0x82455DB0. Heap objects are at `+8+4*index` (+0xC size, +0x10 base, +0x14 used).
- Heaps: 0 is virtual, the remainder; 1 is the 288 MB physical arena; 5 is 64 MB; 9 is Wwise's, physical.
- Wwise sound-engine init: `sub_822B4D38`, from `sub_8213F2D8`. Its worker thread is `sub_822C7DD0`, started by
  `sub_822C8038` through the thread wrapper `sub_822C3138`: CreateThread suspended, XSetThreadProcessor,
  SetThreadPriority, ResumeThread.

## 4. Fixes

| Symptom | Cause | Fix |
|---|---|---|
| Bus error at guest 0x4C on Game_Load, 1.8 s in | XAPI ResumeThread returns the previous suspend count, which `NtResumeThread` never wrote. Stack garbage (-1) made the thread wrapper close Wwise's worker as "not resumed", the sound-engine init failed (AK_Fail = 2) and was torn down, and a loader used its freed singleton (0x824F5860) | `NtSuspendThread`/`NtResumeThread` write the previous count |
| No frame: the main thread waits forever in the sound engine | Wwise's thread waits (wait-any) on an XNotify listener and two events; the listener wasn't waitable (STATUS_INVALID_HANDLE) and the thread spun | `XamListener` is a `Waitable`, signalled while notifications are queued (as Xenia). A wait on a non-waitable handle is logged once |
| Loading stops in the game's halt, "Out of Memory … heap 0" | The game sizes its last heap (0) from `MmQueryStatistics`. The runtime's 64 MB physical heap counted as the title's, so heap 0 got 21.75 MB | Available = 512 MB less the kernel's 0x300 pages and the title's own (as Xenia); the runtime's heap is left out |
| (stub) | `KeInitializeDpc` was unimplemented (2 calls at boot) | Fills in the KDPC (type 19, routine, context) |
| Every save load failed: "Load Failed. The save file appears to be damaged" at Continue, and after a checkpoint restart (Mission Failed) the game froze on one frame with no sound | `XamContentGetCreator` returned 0 and ignored its XOVERLAPPED. The save loader (`sub_8215A1C0`: XamContentCreateEx, open `save:\auto.sav`, GetCreator, read 812 then 19548 bytes) asks with an overlapped and takes any return but ERROR_IO_PENDING (997) as a failure, so it closed the file unread. The save files were fine | `XamContentGetCreator` and `XamContentGetDeviceState` complete the overlapped and return ERROR_IO_PENDING (as Xenia); `xam_overlapped_test` checks every Xam* export with an overlapped |
| Crash (or a hang in `sub_822C05E0`) in Wwise's audio or bank thread after 3–4 minutes of combat in the sky chase | The recompiled `memset` left the last 1–2 bytes unset when its length ended in 2 or 3 bytes past a word (§2, patch 0019). Wwise's random-container info (`sub_82318CC0`: two bit arrays of `(n+7)/8` bytes in one block, cleared by one `memset`) kept stale "blocked" bits in its second array. Picks then ran past the playlist (`sub_822F5590`: an index of 9 in a 4-item container, already in the menus at 37 s) and set bits past the block: Wwise's TLSF headers and small objects in pool 4 (heap 9) were overwritten, and the audio thread later called through a broken object | XenonRecomp: `bdzlr`/`bdnzlr` don't end a function |
| The picture 10% too narrow, with side bars (menus, levels, the 1280x720 VP6 cutscenes) | DH1 renders a 1152x720 front buffer and sets the console's scaler to stretch it to 1280x720 (`VdInitializeScalerCommandBuffer`: source 0x048002D0, output 0x050002D0). The presenter showed the buffer at its own 1.6:1 | The scaler's source and output sizes are kept; a front buffer of exactly the source's size is shown at the output's shape (`gpu/scaler.h`, `scaler_test`). Other buffers keep their own shape (OotP's 1280x736 unchanged) |
| British English text on the USA disc (`frontend~frontend_eng_gb.bin.gz`) | `XGetGameRegion` answered 0x03FF ("all regions", from Unleashed). DH1 takes US English (`eng_us`) only for exactly 0xFF (`XC_GAME_REGION_NA_ALL`, `sub_8226F378`/`sub_8226F4D0`), British otherwise | The USA release answers 0xFF, as a US console (`game_region_test`); the game opens `frontend~frontend_eng_us.bin.gz` and the road-chase save still loads |
| 8–14 fps for ~10 s entering the road chase: one 9.3 s frame, then 0.3–4.5 s ones, all "pipeline" waits | For 2 s after a loading screen (a frame of under 64 draws) the command processor waited in full for each new pipeline. Each draw waited before the next queued its own, so the 3 workers compiled one at a time; cold on MoltenVK a pipeline takes 100–600 ms (69 at the road chase's first frame). Not the cache: `pipelines.bin` is saved every 10 s and at exit, and a second visit compiles in ~1 ms (MoltenVK cache plus macOS's Metal cache; that one is not per executable path after all, see the warm-up row below) | That window gets a budget, 50 ms a frame and 100 ms in all (`gpu/pipeline_wait_budget.h`, `NFSMW_PIPELINE_LOAD_WAIT_US`); the rest queue at once and their draws are skipped until ready. Sky chase entry, cold: worst pipeline wait 1521 ms (frames of 1667, 667, 283 ms) → 51 ms, then ~4 s of some draws skipped at a steady frame rate. 6 workers or `MVK_CONFIG_SHOULD_MAXIMIZE_CONCURRENT_COMPILATION` didn't shorten that (Metal's compiler is the limit), so the thread count stays |
| Objects and textures pop in ("like LODs loading") at the Burrow wedding and after a reload: 300 `[pipelines] … draws skipped` lines, 1–103 draws a frame, for up to 40 s | Draws whose pipeline is still compiling are skipped (the row above). The owner's log is mostly first-time content: the session drew 495 pipelines against 309 in the one before (`pipelines.bin` 6.4 → 9.8 MB). A cold compile on the owner's Mac with other games running: median 763 ms, p90 2.6 s, max 4.5 s (first run from the owner's Burrow save: 96 pipelines, 300+ frames with skips, ≥ 89 000 draws skipped). The caches do work: in a second run the pipelines seen before took median 1.6 ms, a third run 1.1 ms (all 98), also with a rebuilt binary, another path and another code signature (so macOS's Metal cache is not per executable; it is one cache for every unbundled program, and with many agents' runs it may evict: the first run above was cold although the owner had played the same content an hour earlier). What still skipped: pipelines cheap but new to the process, when more than 3 ms of them arrive in a frame (third run: 2 frames, 43–165 draws), and anything after the Metal cache is lost | **Warm-up** (`gpu/pipeline_list.h`): every pipeline drawn with is kept, with its guest shaders' microcode, in `pipelines.list` beside `pipelines.bin` (the player's cache folder, `~/Library/Caches/<game>/`; never shipped). At boot the shaders are translated (98 in 5 ms) and all pipelines queued on the workers (all but one; a draw that needs a queued one moves it ahead). `NFSMW_PIPELINE_WARMUP=0` turns it off. Owner's save, 240 s runs, warm caches: without 1–2 frames, 43–165 draws skipped; with 0 (two runs). Metal cache cold (`MVK_CONFIG_FAST_MATH_ENABLED=0` makes Metal compile anew): the warm-up compiled the 98 in 2.4 s at boot, 0 draws skipped in play. A first visit is unchanged (nothing to warm up): its draws are still skipped while they compile, since waiting for a 0.3–2.5 s compile would freeze the game instead. Tests: `pipeline_list_test`. A fresh `HOME` is a first run for `pipelines.bin`/`.list` but not for the Metal cache (in `$(getconf DARWIN_USER_CACHE_DIR)com.apple.metal`) |
| Black screen for 12–22 s at boot, then the game goes on; at 20 s a hang report ("0 frames", command processor idle, ring empty). Intermittent: 4 of 17 boots with the same 4.9 MB `pipelines.bin` in the pipeline agent's runs (12.7, 18.9, 20.5, 20.9 s; the others 1.3–1.7 s) | MoltenVK's `vkCreatePipelineCache` compiles every Metal library in the data before it returns, one at a time (`MVKPipelineCache::readData` → `MVKShaderLibrary::compileLibrary`, seen in lldb). With macOS's Metal cache warm that is under 1 s; evicted (one cache for every unbundled program, the row above) it is 100+ ms a library. It ran in `renderer::Initialize` on the command processor's thread, so the game's first GPU work waited for it. Reproduced: `MVK_CONFIG_FAST_MATH_ENABLED=0` (Metal compiles anew) made the load 22.2 s, the hang report came at 20.9 s, frame 1 at 23.0 s. Not the cause of the earlier no-frame boots (`run4`, `run6`, 13:43 and 13:51): those were builds before the listener fix two rows up (their Wwise thread spun in the not-waitable wait; every boot before that build reached no frame, every one after did) | The cache is made on a thread of its own (`gpu/pipeline_cache_load.h`, `nfsmw-cacheload`). Until it is there pipelines are made with no cache (`VK_NULL_HANDLE`: from SPIR-V, as on a first run; the warm-up still compiles `pipelines.list`), and nothing is saved, so `pipelines.bin` stays as it was (a quit during the load leaves it intact). The log says how long it took: `pipeline cache: 4945 KB loaded (15.0 s, in the background)`. A 15 s `vkCreatePipelineCache` (a `DYLD_INSERT_LIBRARIES` shim that sleeps first): frame 1 at 16.2 s before, 2.1 s after. Warm caches: frame 1 at 2.1–2.2 s both. Fresh `HOME`s: 0 of 90 boots without a frame before (pipeline cache empty), 0 of 40 after. Tests: `pipeline_cache_load_test` |
| XMA voices silent (menu music; in combat up to 11 voices at once): 0 XMA frames decoded | XAudio (XDK 11775) programs its XMA contexts itself: a 96-byte shadow per context, copied into the 64-byte hardware context, then a `stwbrx` of the context's bit to the kick register (0x650 at 0x7FEA1940 + 4·(index/32), `sub_8236D8B0`); a read-back pass (`sub_8236D740`, between 0x601 = 2 and 3 at 0x7FEA1804) copies dwords 0–3 back and locks (0x690, 0x7FEA1A40); a new voice clears (0x6A0, 0x7FEA1A80, `sub_8236CF18`). It gets the context index from the context array's physical address in register 0x600 (0x7FEA1800, `sub_8236CEB8`, `lwbrx`). All of this was plain memory: nothing decoded, and 0x600 read 0 | The recompiled code's MMIO stores (`PPC_MM_STORE_U32`, a store before `eieio`) go to `XmaWriteRegister` for 0x7FEA0000–0x7FEAFFFF (`runtime/cpu/guest_mmio.h`, force-included; `apu/xma_registers.h`): a kick runs one decode pass as `XMAEnableContext` does, a clear is Xenia's `Clear`, a lock needs nothing (passes are synchronous). `XmaInit` makes the context array at startup and puts its address in 0x600. Register kicks skip the EA players' starved-ring fake (it moved the write offset onto unread output), and a read offset changed since the last pass drops the frame in progress (as Xenia) |
| Night at the Burrow (Chapter 2): round light spots on the tent walls slid with the camera, shadow edges crawled over Harry's coat, the tent walls and fringe lit evenly and too bright | Pixel parameter generation was not implemented. With `SQ_PROGRAM_CNTL.param_gen` set, the console writes the pixel's position (vPos, whole numbers) and face (sign of x) into pixel shader register `SQ_CONTEXT_MISC.param_gen_pos`; the runtime left it 0. DH1's lit passes read it (9 shader pairs in the first 110 s at the wedding, register 11 after 11 interpolators, or 2/4), so every pixel was lit as if it sat in the screen's corner | `gpu/param_gen.h`: the register is part of the pipeline key, the pixel variant defines `PARAM_GEN` and writes `paramGen()` (`(gl_FragCoord.xy - 0.5)` over the render scale, x's sign bit for a back face, zw 0) over the interpolator (as Xenia). `NFSMW_PARAM_GEN=0` = old rule; `param_gen_test`. A/B with param gen on every other frame (static camera in the tent): spot lights now fall in pools on the curtains, the even bright band on the fringe is gone. Runtime-wide: backport candidate (OotP, HBP, ProStreet, Undercover; check whether they set param_gen) |
| (latent) Textures sampled with the fetch constant's filters only | A tfetch instruction carries its own mag/min/mip/anisotropy filters that replace the fetch constant's (Xenia: `GetSamplerParameters` merges the shader's sampler binding). The runtime ignored them. DH1's sky shaders set them: 2:1 anisotropy on slots 0–5, point mag/min/mip on slots 6–8 | `gpu/texture_filters.h`: the translator records the first tfetch's filters per slot, the draw patches fetch dword 3 before the texture lookup (also the texture cache's key, so its sampler follows). Pixel shader's filters win for a slot both stages read. `NFSMW_SHADER_FILTERS=0` = old rule. No visible change in the sky (A/B shots); the tunnel was not reached by a script. Runtime-wide: backport candidate |
| Night scenes (wedding tent, Burrow lawn, London street and alley): big hard-edged dark or light shapes on the ground and walls that slid and flickered as the camera moved, even with the camera still in dialogue | The shadow cascades kept each other's depths. The game draws 3 sun cascades of 1024x1024 one after another into one 1x D24S8 surface (pitch 1040) and clears it between them the way Direct3D splits a clear: a 4x rectangle at pitch 520 (1x columns 0-959) and a 1x one (columns 960-1023), both depth-only. The casters before the clear leave alpha test on (`RB_COLORCONTROL` 0x0E), and `draw_clear::Classify` refused any draw with alpha test on, though a depth-only draw runs no pixel shader: the 4x part never reached the 1x layout, so cascade 2 held cascade 0's and 1's casters, projected through the wrong matrix (§15) | `draw_clear::Draw::pixelShaderRuns`: in depth-only mode alpha test and the bound shader don't stop a clear. `NFSMW_DRAW_CLEAR_DEPTH_ONLY=0` = old rule; `draw_clear_test`. Runtime-wide: backport to OotP, HBP, ProStreet, Undercover (same `draw_clear.h`) |

The first four and the XamContentGetCreator fix are runtime-wide: backport candidates for HBP, OotP, ProStreet and Undercover. The MmQueryStatistics
change makes other games size their heaps larger, so retest each game rather than copy it blindly. The XenonRecomp
fix is for every X360 port: OotP's, HBP's, ProStreet's and Undercover's generated C also end a function at a
`bdzlr` (2 sites each, likely the same CRT `memset`); not yet checked in those games.
The pipeline-wait budget is runtime-wide as well (the same renderer in every X360 port): a backport candidate,
most useful on a cold cache (a first run, or after a macOS update). So is the pipeline warm-up (`pipelines.list`), and the
pipeline cache made in the background (`gpu/pipeline_cache_load.h`).

How it was found (probes in `runtime/game/hp7/debug_probe*.cpp`, removed):
- A ring of Wwise's pool allocations and frees (`AK::MemoryMgr::Malloc` `sub_8231C5C8`, `Malign` `sub_8231C668`,
  `Free` `sub_8231C6F8`, pool table at `[0x824F655C]`, 80 bytes per pool, TLSF at +64), dumped for the guest
  registers at the crash. One crash was in TLSF's free: the size word after a live block had a stray high byte.
- A sweep of every live block's TLSF header (the size at ptr-4, the next block's at ptr+size) at the start and
  end of each audio frame (`sub_822C1570`): the first bad header appeared inside one audio frame, after a
  2-byte block from `sub_82318CC0` that held 13 bytes of bits.
- Hooks on the bit-array accessors (`sub_82318A90`/`AC8`/`B00`/`B40`/`B90`/`BC8`/`C00`) checking the index
  against the allocated size: out-of-range picks from 37 s on, the second array non-zero straight after its
  `memset`. With the fix: none in the same script.

## 5. Verified

2026-11-27, M1 Pro, macOS, scripted runs plus the owner's play-test with a PS4 controller:
- Logos, the autosave notice, the title, the main menu, New Game, difficulty, loading.
- The Malfoy Manor cutscene and the Seven Potters sky chase, at a steady 30 fps.
- Menu music, voices and effects. VP6 movies (`HD/*.vp6`).
- The autosave (`save/Autosave/auto.sav`).
- Controls: the PS4 pad works in menus and in gameplay. Hold LT (L2) to lock on, RT (R2) to cast; Start opens the
  pause menu. A/"Talk" does nothing in the sky chase, as expected.
- No visual glitches seen so far. Spell effects match a PS3 reference video: the pale streak and rings behind the
  reticle, the white sidecar, the clouds.
- Settings overlay: all six pages show only rows that apply. The HBP/NFS-only rows are hidden (Language, Smooth
  Motion, Aspect Ratio, HDR format/paper white, Async Shaders, wheel). Gameplay Frame Rate is shown since §10.
- Release pipeline (2026-11-27):
  - `tools/make_dmg.sh` takes 59 s and makes a 12.4 MB DMG plus an 11 MB LGPL source archive.
  - `dmg_no_game_code` passes: 717 files, 261 known hashes, 1024 code windows.
  - A clean install from the mounted DMG with the ISO (`HP7_NO_UI=1`, a throwaway HOME) takes **31 s** on an M1
    Pro and includes the icon.
  - The installed app passes `tools/smoke.sh 60` and `check_app.py`.
  - The kit needs `scripts/macos/build_deps.sh build/deps`; with no argument it builds elsewhere.
- The memset fix (patch 0019), with the combat script
  `42:START,46:START,50-150/4:A,152-480/1:RT,155-480/6:A,160-480/9:RL`: 2 of 2 runs of 490 s with no crash or
  hang (3 autosaves, 30 fps to the end). The unpatched build crashed in the same script at 243.9 s, and at 172–184 s in
  5 more runs of the earlier script.
- The XMA register path (§4, 2026-11-27): XMA frames decoded, 0 before. The New Game script to 175 s: 2,783 frames
  (menus ~60–200 per 2 s, 1–4 contexts; 0 skipped, 0 starved). The combat script, 490 s: 108,865 and 121,629
  frames in 2 runs (up to 1,300 per 2 s, 2–11 contexts, created and cleared per voice, never a hardware loop);
  with a third run of 400 s, no crash or hang. The final mix (`NFSMW_AUDIO_DUMP`) against the old build in the same script: the front
  left/right channels are 7–16 dB louder in the menus (20–55 s; menu music), the other channels and gameplay
  match; the added signal is smooth (lag-1 autocorrelation 0.997), not noise. The passes take ~25 ms per 2 s
  (`NFSMW_XMA_STATS`: `kick (… ms)`), about 1% of one core.

- The save load fix: the owner's save from the failed session (`auto.sav`, 19968 bytes, bike chase) loads with
  Continue Game. With no input Harry dies, "Mission Failed" restarts the checkpoint (the same two opens of
  `auto.sav` as at 360.2 s in the owner's log), and play goes on: no "Load Failed", no freeze. The unpatched
  build shows "Load Failed" at the title for any save, a fresh one included, and offers no Continue Game.

## 6. Open

**Fixed: the crash after about 3–4 minutes of combat in the sky chase** (10 of 10 runs before, 184–263 s): the
recompiled `memset` (§2 patch 0019, §4). Kept from that investigation, for later:
- Ruled out along the way: same-core concurrency (a per-processor lock for processor 4), `SB_GUEST_TSO`, the XMA
  software path, LL/SC ABA, and GPU-thread stores into Wwise's heap (none of the write-watch paths reached
  0x1AB00000–0x1C000000 in a crashing run).

**XMA, decoded since 2026-11-27 (§4, §5).** Left open:
- Combat frame rate: both runs with the fix had stretches of 12–25 fps in combat (200–360 s); the old build
  dipped to 20 fps in 1 of 2 runs. The machine was shared with other sessions (load average ~9.6 on 10 cores),
  and the decode itself is ~1% of a core, so it is unproven; recheck on an idle machine.
- `MmMapIoSpace` is still a stub (exits without `NFSMW_STUB_CONTINUE=1`). XAudio's context setup
  (`sub_8236CF18`) calls it only when a flag (bit 0x4 of its voice header) is set; never seen.
- Xenia Canary now puts `loop_subframe_end` at dword 1 bits 12–13; this runtime (from NFSMW's XMA* API
  path, where both sides use its own layout) reads bits 14–16. DH1's XAudio has used no hardware loop so far.
- Register 0x606 (CurrentContextIndex, 0x7FEA1818, read by `sub_823AE370`) stays 0, so XAudio never sees a
  context as busy. Xenia rotates it; not needed so far.
- Not checked by ear: the owner should listen to the menus and combat.

**Road chase glitch report (2026-11-27)**, checked against references:
- "(A) Talk" on the right during the whole sky and road chase: **the real game shows it** (PS3 walkthrough
  screenshots on portforward.com show "(X) Talk" on the road and in the sky; the Xenia Canary report's sky
  screenshots show "(A) Talk"). Not a bug.
- Yellow diagonal bands on the tunnel walls: the PS3 reference shows the same bands (tile rows on the curved wall in
  perspective, a tilted camera). Ours look sharper and more contrasty in the owner's recording, but no scripted run
  reached the tunnel (the sky's "Defeat all Death Eaters" needs aimed kills; script and virtual-pad aiming failed,
  "Mission Failed"), so the wall's draw, shader and fetch constants were not captured. Open, needs a save at the road
  chase. Suspects left, all Xenia does and the runtime doesn't: the fetch constant's per-axis gradient exponent
  (`grad_exp_adjust_h/v`, dword 4 bits 22:31) and the result exponent (`exp_adjust`, dword 3 bits 13:18); none of the
  sky's textures sets either. The 16x anisotropy default sharpens distant textures beyond the console's.
- Sky scan: no other glitch seen; the light glow behind Hagrid's arm is in Xenia's screenshot too.

**Overexposure report (2026-11-27)**, the wedding (Xenophilius Lovegood's white robe, the tent, Harry's glasses):
the game's own picture, not a runtime bug. Evidence:
- The SDR tone matches Xenia's. The owner's recording at the sky chase's "Look using" against the Xenia Canary report's
  screenshot of the same moment (xenia-canary/game-compatibility#518), luma percentiles: median 42 vs 48, p90 173 vs
  184, p99 248 vs 254 (ours is slightly darker). The wedding at mid distance looks as on PS3 (portforward.com's Level 2
  walkthrough capture of "the man in white"): a white robe with its pattern. No close-up reference was found (YouTube
  answers scripted fetches with a bot check).
- DH1 uses none of the runtime's paths that can brighten: every colour target is `k_8_8_8_8` (no 7e3, 16-bit float,
  `8_8_8_8_GAMMA` or 16_16 fixed-range targets), no texture fetch constant has a sign field (gamma) or `exp_adjust`,
  and every resolve is `k_8_8_8_8` with exp bias 0 (temporary `LogOnce` probes in `renderer.cpp`, two runs from the
  owner's wedding save: boot, menus, loading and the wedding's opening shots; probes removed). The game's display gamma
  ramp is close to identity and darkens slightly (64→58.3, 128→126.6, 255→254.3); the game's own Brightness slider
  was at its left end in the owner's session and doesn't write a new ramp.
- The blown-out close-ups are the game's dialogue lighting on a near-white robe with the camera almost inside it.
  They are SDR: the owner had HDR Output on from 624.7 to 734.2 s of the log (recording time ≈ log − 3.5 s); the
  frames with the most clipped pixels (10% of the frame ≥ 250 at 742 s) come after it was turned off.
- HDR Output (EDR, Strength 2x) works as designed: an SDR value v gains (peak − 1)·v⁸, so 200/255 gains 2%, 230 gains
  19%, 240 gains 38% and 255 doubles when small (glints, the glasses); in a large near-white area the local limiter
  holds the added light to 0.1 of SDR white (+10–13%). It does make the robe glow more on an EDR screen, as any
  SDR-to-HDR expansion would; turn HDR Output off for the console look.

Not done yet: a 60 fps hook (D3D swap `sub_822857E0` is the only `VdSwap` caller), a cutscene skip check (§7),
a Language row (§7), and later chapters.
Not done yet: a Language row (§7), and later chapters. The 60 fps option: §10.

## 7. Pitfall audit (2026-11-27)

Every pitfall and feature from `PORTING_DOCS/` (process, platform-xbox360 §7, the OotP/HBP engine notes, overlay-menu)
and the port-debugging lessons, checked in DH1 with scripted runs on the dev build (M1 Pro, other game instances
running: GPU contention). Runs: a New Game to the sky chase with combat (245 s), Continue from the road-chase save
(200–240 s, three times), boots in French and US English, overlay open/close in gameplay. Evidence is from those
logs and `NFSMW_CHECK_PRESENT_SEC` / `NFSMW_UI_KEYS` shots unless stated.

| Item | Result | Evidence |
|---|---|---|
| Front buffer size, side bars, aspect | **Problem, fixed** | 1152x720 front buffer, scaler to 1280x720; shown 1.6:1 with 128-px bars at 2560x1440. Now 16:9 full width (§4) |
| Game region / English variant | **Problem, fixed** | eng_gb text on the USA disc from `XGetGameRegion` 0x03FF; now eng_us (§4) |
| Per-tile predicate (`NFSMW_LOG_PREDICATE`) | Not applicable | Logging ported from the NFS repos (`NFSMW_TILE_PREDICATE=0` too). Every predicated packet in 6600 frames: mask and select 0xFFFFFFFF, 0 skipped, 0 "tile": DH1 doesn't tile |
| EndTiling guard (HBP) | Not applicable | No tiling (above). No bus error at guest 0x24 in any run, nor after the owner's 9.3 s pipeline stall |
| Rect lists, drawn clears | OK | `draw clear at base 0 (pitch 600, msaa 2) also clears the colour target at pitch 1200`, same for depth at 1216: the propagation runs (2x MSAA scene). No slanted band, no bloom build-up in 200 s of sky chase |
| Write-watch glitches (`NFSMW_GLITCH_WATCH`) | OK | 3–4 hits per run, all at 52–63 s (logo/skull movie cuts, the load): none in gameplay |
| Edge snap (1-px top/left line above 1x) | OK | At 2x, black logo frames: row 0 and column 0 read 0, as the interior. The skull movie's brighter row 0 is the movie's own (VP6 texture stretched) |
| Wait order (HBP dispatcher) | OK | `kernel/wait_queue.h` from the fork; no boot or load stall |
| Texture invalidation / movies | OK | SpeedBreaker invalidates by write watch, not a sampled hash; the 77.54 s `DLA1_0.vp6` ran from 64.8 s to the next open 77.6 s later (owner's log: 82.8 → 160.4 s) |
| `SB_GUEST_TSO` | OK | On by default in the dev build and in the kit (`recomp/CMakeLists.txt`, `tools/kit.py` force-include). No one-frame glitch to A/B against |
| Game speed at 30 fps | OK | `[perf]` 30.0 fps (worst 33.5 ms) in gameplay; movies take their own length (`E3_logo` 16.0 s); macXenos also runs 30 fps. 60 fps option and world stats since §10 |
| Frame pacing, vblank | OK | `[vblank] free-running every 16.667 ms`; hitches only from pipeline compiles (fixed separately) and GPU contention (`throttle` waits) |
| Display gamma | OK | `display gamma ramp #1 from the game`; Xbox 360 Display Gamma on applies it (64→58.3, 128→126.6) |
| Rumble (Xenia: "vibrates uncontrollably") | Not reproduced | DH1's vibration path (XInputSetState wrapper `sub_822789A8` ← vibrator vtable `0x8207F7FC` slot 0 `sub_823510C8` ← `SetVibration` `sub_82350BE8` ← pattern player `sub_82350F48`) was probed: the vibrator exists for pad 0, the player runs ~170 times a second, and in 240 s of road chase with 31 deaths and checkpoint reloads no pattern was queued and `XamInputSetState` was never called. The only profile setting read is 0x10040002 (Y inversion), so vibration isn't gated by the profile. Safe either way: each request rumbles at most 5 s (SDL duration) unless the game sends it again, and stops on suspend, exit and Vibration off |
| Pad hot-plug | OK (code) | Pads are opened/closed only on the presenter's event thread (`hid::HandleEvent` and `hid::Update` in `presenter.cpp`); the game thread reads a copy. Not exercised with a real pad |
| Language / `ExGetXConfigSetting` | OK, feature gap | DH1 reads only 3/0x000A and 3/0x0009 (language). A temporary French answer loaded `DH1_French.pck` and `frontend~frontend_fre_fr.bin.gz`: the language would work, but there is no settings row (Settings > Game > Language is NFS's table, hidden). Owner's call |
| Movie playback and aspect | OK after the scaler fix | VP6 decoded by the game into the 1152x720 buffer; now 16:9 |
| Cutscene skip | Port-side skip added (§9) | A, B, X, Y, Start and Back pressed through all of `DLA1_0` skipped nothing: the game has no skip for its VP6 cutscenes |
| Pause under the settings overlay | OK | The overlay sends `XN_SYS_UI`; the game pushes its pause reason "SigninMgr::OnShowSystemUI" (`sub_8226B270`, flag `[0x823EA86C]+28`) and pops it on close. Shots 9 s apart under the menu are identical outside the panel (mean difference 0.0) |
| Quit / exit | OK | Owner's session: Settings > Quit Game → `window closed`, `exit 0` |
| Memory statistics | OK | Fixed earlier (§4, `MmQueryStatistics`) |
| Thread priorities / affinity | OK | `KeSetAffinityThread` sets the PCR processor (Wwise's worker uses `XSetThreadProcessor`); priorities are no-ops, as in every SpeedBreaker port |
| Timers, sleep precision | OK | No `NtSetTimerEx` with an APC routine in any run; `KeDelayExecutionThread` sleeps to a deadline |
| File name case | OK | The only misses are `frontend~frontendlocation_<lang>_anim.bin` (root and `HD\`), which no disc folder has in any case |
| Import stubs | OK | No stub hit logged in any run (`NFSMW_STUB_CONTINUE=1`) |
| Save / Continue | OK | The road-chase save loads with Continue (also with the eng_us text), checkpoint restarts reload `auto.sav` |
| Long-session stability | OK | §5's two 490 s combat runs; the owner's 393 s session; these runs 200–245 s each, no crash or hang |

Backport candidates: the scaler shape (any game with a front buffer smaller than its display mode) and the region
answer (any game that branches on `XGetGameRegion`) are runtime-wide. OotP's and HBP's 1280x736 buffers are not
changed by the scaler rule; whether their scaler source is 1280x720 (a crop) is still to check.

## 8. Settings overlay audit (2026-11-27)

Every row the overlay shows, on the dev build (M1 Pro, 2560x1440 window). Rows were changed by environment variable at
launch (title screen, `NFSMW_UI_KEYS` shots) or live through the overlay on the owner's save (the wedding tent; the game
is paused under the menu, so shots before and after differ only by the setting; PSNR is over the strip left of the panel).

| Row | How verified | Result |
|---|---|---|
| Fullscreen | `NFSMW_FULLSCREEN=1`: `screen 1728x1117 (fullscreen)`, swapchain 3456x2104 against 2560x1440 | works |
| V-Sync | `NFSMW_VSYNC=0`: `present mode IMMEDIATE (V-Sync off)` against `FIFO` | works |
| Frame Rate | `NFSMW_FRAME_RATE=30`: `[perf]` 15.0 fps in menus and levels against 30.0 at 60. The 30 setting moves the guest vblank to every other refresh and needs a frame-time hook (two world steps a frame) to keep the game's speed, as in NFS and HBP; DH1 has none | **hidden, forced to 60** (the game's own 30 pictures a second) |
| Gameplay Frame Rate | not touched (another agent's 60 fps hook) | stays hidden |
| Brightness | live +5: left strip mean luma 51.8 -> 74.0 (PSNR 19.7 dB); title `NFSMW_BRIGHTNESS=5`: 43.3 -> 62.6 | works |
| Xbox 360 Display Gamma | live Off: luma 51.8 -> 55.9; title: 43.3 -> 47.2 (the ramp the game sets, 64 -> 58.3) | works |
| HDR Output / HDR Strength | `NFSMW_HDR=1`: `swapchain: HDR (R16G16B16A16_SFLOAT, extended linear)`; the picture is unchanged where the display gives no headroom (`up to 1.00x`) | works (needs an EDR display) |
| Anti-Aliasing | live Off: PSNR 43.4 dB against On (strip) | works |
| Upscaling | live Bilinear: 51.6 dB against Bicubic; the log says `upscaling: bicubic, 1152x720 -> 2560x1440` | works |
| Sharpening | live 0.3 -> 0.65: 57.0 dB; title `NFSMW_SHARPEN=0` 50.7 dB, `=1` 46.9 dB against 0.3 (monotonic) | works |
| Anisotropic Filtering | live Auto -> Off: `[settings] anisotropic_filtering Auto -> Off`, PSNR 40.5 dB; boot log `anisotropic filtering: 4x` for Auto | works |
| Mipmaps | live Off: PSNR 39.4 dB, On again restores | works |
| Internal Resolution | live Auto -> 1x: `internal resolution 2x2 -> 1x1 (1280x720): 5 targets and 6 scaled textures replaced in 29.1 ms`; `NFSMW_RESOLUTION=1x` at launch likewise | works |
| Master Volume | live 100 -> 80 %: `[audio] gain 0.6400`; `NFSMW_VOLUME=30`: gain 0.0900 | works |
| Mute | live: `[audio] gain 0.0000 (muted)`; `NFSMW_MUTE=1` opens no device | works |
| Mute in Background | `FocusLost` key: `gain 0.0000 (volume 100%, muted in the background)` | works |
| Stick / Trigger Deadzone | virtual pad (`NFSMW_VIRTUAL_PAD`, goes through the device path): stick 0.05 -> game 0, 0.20 -> 4273; trigger 0.01 -> 0, 0.10 -> 21 | works (what the game's XInput read gets) |
| Vibration | the runtime path is generic (`[input] rumble` lines with a pad); DH1's vibrator exists but no pattern was seen in earlier road-chase and sky runs (§7), so the game's own rumble is unproven | kept, unproven in play |
| Controls (24 rows) | the key map is generic and unit tested (`key_map_test`, `key_names_test`); the overlay's key presses can't drive the game's keys (SDL state), so a live key check needs a person | kept, not run live |
| Performance Overlay | `NFSMW_PERF_OVERLAY=1` and live: `30 fps 33.4 ms` box top left | works |
| Save Bug Report | not run in this audit | kept |

Hidden already (unchanged): Language, Smooth Motion, Cooler Colors, Shadow Resolution, Aspect Ratio, HDR Format, HDR Paper
White, Asynchronous Shaders, Gameplay Frame Rate, the wheel page. `settings_offered_test` now lists Frame Rate too.
Descriptions were read against DH1; none needed a change.

## 9. Cutscene skip (2026-11-27)

Does DH1 skip? No, as far as the port shows. Every story cutscene is a VP6 movie (`HD/*.vp6`, played by the game's
`VideoPlayer`, 512 KB reads from disc every ~1.3 s). During all 77 s of `DLA1_0` (New Game) A, B, X, Y, Start and
Back were pressed with the pad probe on `XamInputGetState` wrapper `sub_82278998`: the game saw each press and the movie's
stop `sub_8225CEC8` ran only at its natural end (`lr 8226BBF8`, 143.5 s after the open at 66 s). The title's movies
do react to buttons (`01_TO_SKULL`, `02_SKULL_LOOP`: StopMovie from `sub_82269A58`, `lr 82269ADC/82269CB0`), which is
the game's own title menu, not a skip. Web search found no source for a skip in the Xbox 360 game. Strings: the audio
event `Skip_Cutscene` (0x82027998, posted from the movie stop `sub_8225CEC8`) exists, and `SkipSelectStart` (0x82028438)
is a debug flag next to `ShowPickupInformation`, probably the title's "press start"; neither is reached by a press here.

Port-side skip (the movie player's own end path, nothing forced): a press of Start or Back while a story movie plays
makes the file layer (`NtReadFile`, `kernel/imports_file.cpp`) answer the player's next read with end of file. The
player then ends the movie as for a movie read to the end: the same `sub_8225CEC8` call (`lr 8226BBF8`), then the
game's next step (the next movie, or the level) about 1.5-2 s after the press. Policy in `game/movie_skip.h`
(`movie_skip_test`): not the boot logo (`E3_logo`) nor the title's `01_`..`06_` movies; a press from before the movie
opened (the A that chose New Game) or in its first second doesn't count. `hid::SecondsSinceStartOrBack()` records Start
or Back going down as the game sees it (the script's taps too). A toast "Press Start or Back to skip the cutscene"
shows when a story movie opens.
- Verified: New Game, Start at 10 s into `DLA1_0` (log `[movie] ... skipped at 10.0 s`, ended 2.3 s later) and Back at
  6 s into `TSP1_0` (the next movie): the Seven Potters sky chase then starts with its HUD ("Look using R", "Talk"),
  ~480 draws, 30 fps. Without a press both movies play to their end as before.
- Not tested: the other 45 movies (same player and path), skipping on a loaded-late level, audio by ear. A Back+Start
  chord that opens the settings during a cutscene can let Start reach the game first and skip it. The keyboard's
  Return (Start) can't be driven by `NFSMW_UI_KEYS`, so the keyboard route is untested; it is the same pad state.
- In-engine cutscenes: none found (`CutSceneCamera` exists in the game's strings, but the story scenes are movies).
## 10. 60 fps (2026-11-27)

The owner saw 30 fps in gameplay with Settings > Display > Frame Rate at 60 (that row is the guest vblank's rate, not
the game's). Settings > Display > Gameplay Frame Rate (30 or 60) now works for DH1: `runtime/game/hp7/frame_time.cpp`,
its rule in `frame_time_rule.h`, `tests/hp7_frame_time_test.cpp`.

How DH1 holds 30 (found by disassembly and probes; EA Bright Light's engine, XDK 11775 D3D):

| What | Address | Evidence |
|---|---|---|
| D3D `SetRenderState_PresentInterval` | `sub_82280BD0` (`stw r4,13808(r3)`) | The game calls it once per device, at creation (`sub_820DE618`, 0x820DE7D4) with TWO. Later calls with 0 and 0x80000000 go to other state blocks; the device keeps 2 |
| D3D `SynchronizeToPresentationInterval` | `sub_822857D8` → `sub_822853B0(device, 0)` | The game's present (`sub_820DBE88`, 0x820DBF9C) calls it every frame before `Swap` (`sub_822857E0`). `sub_822853B0` packs the interval (device +13808: 0/1 → 1, 2 → 2, 4 → 3) into bits 8–11 of a command-processor interrupt; a probe saw `0x208` (interval 2) every frame |
| D3D's flip handler | `sub_82285158` (the CP interrupt), vblank handler `sub_82285038` (`VdSetGraphicsInterruptCallback` → `sub_8228A938`) | A queued frame shows at vblank count (+16760) ≥ last flip (+16768) + interval. That is the 30 fps lock, in menus, levels and movies alike. Not a 1/30 timestep, not a performance-counter limiter |
| Game time | clock update `sub_821504A8` (stopwatch `sub_820FE538` on the timebase); real-time clock 0x824A9A10 (main loop `sub_8226F7F8`, 0x82270074) and game clock 0x824A9A60 (`sub_82268C50`) | dt (+72, s) is the measured gap since the last frame. Probes: both clocks add 2.000 s per 2.000 s wall at 30 and at 60 fps; 0 while paused (menus, loading) |
| VP6 movie player's frame | `sub_8225D190` (player `[0x823E7FCC]`; +496 open stream, +644 frames decoded) | One movie frame per game frame, no clock: `DLA1_0.vp6` (77.5 s) took 77.6 s at 30 and **40.2 s** at 60 before the movie rule |

The hook: in `sub_822853B0` the device's TWO is swapped for ONE while Gameplay Frame Rate is 60 and no VP6 movie
frame came in the last 250 ms, then put back (the device state stays the game's). At Frame Rate 30 (a guest vblank
every other refresh) the packet always gets ONE: TWO there showed 15 fps (below). Nothing else changes: no dt scaling,
no world-step change. The `[perf]` "world" counts game-clock updates: "without a step" = dt 0 (paused), "with 2+" = dt ≥
25 ms (two vblanks or more). `game::LastMovieFrameNs` now reports the VP6 player's frames.

Measured (M1 Pro, load average 7–17 from other agents' game instances; numbers per 120 frames):

| Run | fps | World | Game speed |
|---|---|---|---|
| Owner's save (Burrow wedding), 30 | 30.0 (worst 33.5 ms) | 120 frames, 0 without a step, 120 with 2+ | game clock +2000 ms per 2000 ms wall |
| Same, 60, with timing probes | 31–39 (worst 30–50 ms): CPU-bound, see below | 120 frames, 0 without a step, 62–113 with 2+ | +2000–2031 ms per 2000–2030 ms wall |
| Same, 60, final build | 40.9–43.3 (worst 33.5 ms) | 120 frames, 0 without a step, 26–47 with 2+ | |
| New Game menus, 60 (no movie) | 58.0–58.1 | paused (120 without a step) | |
| New Game, movies at 60 | 30.0 while a VP6 plays (logos, menu clouds, `DLA1_0`, `TSP1_0`) | | `DLA1_0.vp6` 77.6 s (30) / 77.6 s (60) |
| Sky chase, 60 | 19–24 (CPU-bound under that load) | all with 2+ | |
| Owner's save, Frame Rate 30, old build (no hook) | **15.0** (worst 66.8 ms) | | |
| Same, this build | 30.0 (worst 33.5 ms) | 120 frames, 117–120 with 2+ | |

Why 60 isn't reached in gameplay on the loaded machine: the main thread waits at the end of each frame
(`sub_82144CC8`, 0x8226B138) for a worker (`sub_82144DA8`) whose scene pass `sub_820C2010` takes 8–10 ms (21 ms under
heavier load), twice a frame; with `sub_8211D1E0` (~4.5 ms) a gameplay frame costs 23–28 ms. That is recompiled code
on the CPU, not pacing; recheck on an idle machine. Below 60 the frames alternate between one and two vblanks
(uneven, though the speed is right). Not checked: whether anything in the game counts frames instead
of time (camera smoothing, particles, input repeat); the owner should play at 60 and compare.

## 11. 60 fps: runtime overhead (2026-11-28)

Measured on an idle M1 Pro, wedding save, Gameplay Frame Rate 60, `scripts/run_dev.sh` with the input script of §10,
`sample <pid> 10` per thread at ~95 s, `NFSMW_PASS_PROFILE` and `NFSMW_GPU_TIMING=1` for the GPU.

**Fix 1: the dispatcher woke every guest thread at every release** (`kernel/dispatcher.cpp`, `kernel/wait_queue.h`).
All waits shared one condition variable, so each `NtReleaseMutant` / `KeSetEvent` / semaphore release broadcast to
~20 guest threads, which then fought over the dispatcher lock. The game's main thread spent 680 of 1411 samples (48%)
in `__psynch_cvbroad` / `mutexdrop` / `mutexwait` under `NtReleaseMutant` (from `sub_82277550`) and `WaitForObjects`;
every worker spent ~18% in `mutexwait`. Now each wait has its own condition variable (`WaitSignal`), and a change wakes
only the threads queued on that object (`NotifyAllLocked` still wakes every wait: thread exit, XNotify, resume).
Test: `dispatcher_fifo_test` ("a change wakes only the threads queued on that object"). `NFSMW_WAKE_ALL=1`: every
change wakes every wait (A/B; one signal per wait, so slower than the old broadcast: 41 fps). Same file in hp5, hp6,
ProStreet and Undercover: backport.

Per frame (ms; CPU = the main thread, the critical path; GPU = executing time):

| Internal resolution | Before: fps / CPU / GPU / guard stall | After: fps / CPU / GPU / guard stall | First limit now |
|---|---|---|---|
| 1x | 52 / 19.2 (9 of it dispatcher sync) / 11.3 / 0 | **60.0** / ≤16.7 (sync <0.5) / 12.5 / 0 (late 0, 0 with 2+ steps) | none (CPU at the edge) |
| 1.5x | 51 / CPU-bound / 17.5 / 0 | 55.5 / ~16 / 17.1 / 13.9 | GPU |
| Auto (2x) | 44.5 / – / 22.4 / 13 | 45.6 / – / 20.7 / 17.7 | GPU |
| Frame Rate 30, 1x | 30.0 | 30.0 (120 frames with 2+ steps) | |

**The guard stall at 1.5x and 2x** is back-pressure, not a bug: thread `g13` (the render worker) stores into the
game's dynamic vertex ring (three 1 MB buffers, 0x0AC20780 / 0x0AE30880 / 0x0B040980, by `sub_82355910`, memcpy)
while the host GPU still reads that buffer from an earlier submission; the guard waits until it is done. It appears
whenever the GPU is slower than the CPU (GPU 20.7 ms at 2x: CPU waits ~18 ms of each 22 ms frame), at 1.5x too since
this fix. Removing it would let the CPU overwrite vertices in flight; throughput would still be the GPU's.
`NFSMW_LOG_GUARD` lines now name the stalling thread.

**GPU at 2x** (`NFSMW_PASS_PROFILE`, 55 passes, 20.8 ms: 13.3 ms in passes, 7.5 ms between them): the main scene pass
4.0 ms, a second scene pass 2.4 ms, resolves and scaled untiles between passes up to 1.1 ms each. Experiments
(`NFSMW_GPU_EXP`, wrong picture, measurement only): skipping resolve copies (2) gives 16.0 ms / 57–59 fps, so
resolves cost ~4.7 ms at 2x (29 a frame, 156 MB); skipping texture loads (4) changes nothing (the tent goes black:
intended). Every scaled run has 55 passes against 39 at 1x and a fixed extra cost (1.5x: 17.1 ms for 2.25x the
pixels, 1x: 10.3 ms). Not fixed yet: the scaled resolve path is the next target for 60 at Auto. 2x picture checked
against 1x at the wedding tent (`NFSMW_CHECK_PRESENT_SEC`): lit tent walls correct.

**CPU after the fix** (1x, main thread 2368 samples): 90% recompiled code, 7% save/restore helpers and dyld stubs
(the weak `sub_` wrappers are exported, so calls go through stubs), 3% runtime. Top: `sub_820C3F50` (4x4 matrix
multiply, 25%), `sub_821094A0`, `sub_82355910` (memcpy), `sub_820C44E8`, `sub_82101270`. The main thread never
idles at 60 (it runs worker jobs while waiting), so its busy share isn't headroom.

`SB_GUEST_TSO` costs most of that: the acquire/release accesses are compiler barriers too, so every guest register
in `ctx` is stored and reloaded around each guest load and store (`sub_820C3F50`: 2060 host instructions with TSO,
1083 without). A microbenchmark of that function: 235 ns a call with TSO, 62 ns without; in game, 25% → 12.6% of the
main thread. DH1 runs with `SB_GUEST_TSO=OFF` (1x 60 fps, gameplay reached), but TSO stays on (the lock-free
handoffs it protects; see `cpu/guest_tso.h`). An inline-asm `ldapr`/`stlr` version is no better (opaque asm is a
barrier too). Plausible recompiler-level gains, not done: registers as locals (`non_argument_as_local`,
`non_volatile_as_local` etc. in `config/hp7/hp7.toml`, all off; f1–f13 are not covered by them), or a TSO-exempt list
of leaf compute functions; hidden visibility for the weak `sub_` wrappers (~3% of the main thread).

## 12. 60 fps at Auto (2x): the GPU's resolves (2026-11-28)

Same save and input script as §11, `NFSMW_GPU_TIMING=1`. Another agent's game instance shared the GPU in most runs
(GPU time jumps 20 → 27–36 ms while it runs), so every number here is an in-run A/B: `NFSMW_AB=<mask>` turns the
mask's features off in every other 120-frame window (`[ab] window ending: on|off` before each `[perf]` line) and
the gain is the median over adjacent window pairs. `NFSMW_PASS_PROFILE` now also times each piece of GPU work between
passes (`gap ... resolve / texture load / scaled untile / fill`; each mark costs a MoltenVK blit encoder, so the gap
total reads ~1.5 ms high).

**What the 7.5 ms between passes was** (2x profile, frame 4800): the scene's 1152x720 colour copies, scaled
(~0.2–0.4 ms each, 6 a frame); 1x depth copies from the 2x depth (~0.2–0.4 ms, 3); the shadow cascades' scaled
copies with a fill of 366 fresh scaled slots from 1x data (0.37 ms); scaled untiles of post-processing textures
(0.67 + 0.07 ms); 1x texture reloads of resolved textures.

Root causes and fixes (both on by default, generic in `gpu/renderer.cpp`'s `Resolve`; backport to the other X360
ports):

| Fix | Root cause | Switch / test | Paired gain (GPU ms/frame) |
|---|---|---|---|
| Repeated resolves skip their copy (`gpu/resolve_repeat.h`) | The game copies its scene's depth (094AF000) and colour (08E37000) out, then does both again with nothing drawn between, every frame | `NFSMW_RESOLVE_REPEAT=0`; `resolve_repeat_test` | 2x 0.75 |
| What a resolve writes whole (`gpu/resolve_cover.h`) | The 3072x1024 shadow map's memory is reused by the bloom/post buffers (09BFF000, 09CD7000, 0A013000 … inside it). Every frame the cascades' resolves trampled those buffers' pages, so (a) each cascade refilled its fresh scaled slots from 1x data first, though it rewrites those pages whole, and (b) each post resolve found its cached textures "written since their load": no store into them, so they were loaded again (1x) or untiled again from the scaled pool (2304x1440). Now a page a 32-bit resolve covers whole isn't filled first, and a texture of the resolve's surface whose texels it all writes takes its words whatever wrote the memory before | `NFSMW_RESOLVE_COVER=0`; `resolve_cover_test` (against the resolve shader's tiled addresses) | 2x 2.6 (with repeats on) |

Both together (`NFSMW_AB=3`, 150 s runs, `[resolve] per frame: 2.0 repeats skipped, 755 scaled slots not filled, 29
stores into textures written whole`; scaled loads 3 → 0, texture uploads 10 → 3 a frame):

| Internal resolution | Paired GPU gain | GPU ms, cleanest windows: before / after | fps (whole run, shared GPU) before / after |
|---|---|---|---|
| 1x | 1.7 ms | 10.4–10.7 / 9.9–10.0 (55-pass scene state: 17.2 / 15.2) | 57.0 / 60.1 |
| 1.5x | 3.3 ms | 17.9–18.6 / 16.6–17.1 | 40.2 / 44.4 |
| Auto (2x) | 3.9 ms | 21.2 / 19.2 | 28.5 / 32.5 (another instance on the GPU throughout) |

Picture: 2x and 1x screenshots (`NFSMW_CHECK_PRESENT_SEC=80,100`) with both on and both off show the same tent,
lighting, light shafts, bloom and shadows (NPC poses differ: not the same game frame).

**Tried, no gain, not kept:**
- *Fewer passes for the lens flares.* "55 passes at 2x vs 39 at 1x" in §11 is game state, not scale: with the
  sun's flares in view the game alternates a depth-only occlusion query and a colour-only flare nine times (18
  one-draw passes); 1x runs show 55 too once the camera turns (frame ~5900). A merge that starts a pass with both
  sets attached (draws masked as `NFSMW_PASS_MERGE` bit 2) cut 55 → 37 passes, but the paired GPU difference was
  within noise (≤ 0.3 ms): on the M1 Pro these tiny passes are cheap.
- *Copying the target into the hosted scaled texture* (a blit instead of the resolve shader's scattered stores):
  DH1's colour resolves all swap red and blue (`copy_dest_swap`), which an image copy can't; never applied.

**What limits 2x next** (19–20 ms GPU, idle machine): the scene passes, ~8.5 ms (the 111-draw pass 3.9–4.3 ms at 2x
but 2.6–3.0 at 1x: vertex/texture-bound, not pixels; the 110-draw pass 2.3 ms, pixel-bound); the scaled colour
resolves ~0.3 ms each (bandwidth: 4 samples to the pool or the hosted texture + the 1x average to guest memory and
the fused texture); the draw clears (one-draw passes that LOAD what they overwrite, ~0.9 ms, plus their blits into the
other EDRAM layouts). Ideas, not done: a colour version of the deferred shadow resolve (texture samples the target
in place; would remove most scaled colour resolve cost), clear passes as `DONT_CARE` loads, shader cost of the
111-draw pass.

## 13. 60 fps: faster recompiled code (2026-11-28)

Goal: CPU headroom for Gameplay Frame Rate 60 without changing what the code computes. Measured on the M1 Pro with
the wedding save at 1x/60 (§10's input script, 110–125 s runs, 5 s windows from 65 s on), the main thread's own CPU
time per thread (`proc_pidinfo` `PROC_PIDTHREADINFO`; not `sample`, which slows the game to 30–45 fps while it runs
and so made the main thread look 99% busy in §11). Another agent's game shared the GPU in some runs (GPU 20 ms,
45–50 fps); CPU per frame is the same in those.

What the cost was (a microbenchmark of `sub_820C3F50`, the 4x4 matrix multiply, 25% of the main thread): 245 ns a
call as built, 66 ns without `SB_GUEST_TSO`, 210 ns with the registers cached and TSO, 35 ns cached without TSO.
With TSO, acquire loads only: 210 ns; release stores only: 37 ns. So the `ldapr` loads are the cost (~3.5 ns each,
they serialize the loads), not the register traffic around them; the stores (`stlr`) are cheap.

Changes (XenonRecomp patch **0020**, `config/hp7/hp7.toml`, `runtime/cpu/guest_tso.h`, `recomp/CMakeLists.txt`):
- `cache_registers = true`: each function's guest registers are locals, loaded from `ctx` at entry, stored back
  before every call and return, reloaded after every call. Exact (nothing else touches a thread's `ctx` while its
  function runs; the runtime's hooks are calls). The `*_as_local` options (UnleashedRecompiled's set) stay off: they
  assume the ABI (a callee never reads r0/r11/r12/CR/CTR/XER from its caller, the save/restore helpers can be
  dropped) and give little once the registers are cached. With it, the GPR/FPR save/restore helpers
  (`__savegprlr_N`, `__restgprlr_N`, `__savefpr_N`, `__restfpr_N`) are inlined as their own instructions (the VMX
  ones stay calls). Instruction tests run both ways (`tests/run_instr_tests.sh`: 572 tests, 0 failures each).
- `tso_exempt`: 12 functions get plain guest loads and stores under TSO (a local `sbTsoExempt` hides the global
  in `guest_tso.h`). The recompiler refuses one with `lwarx`/`stwcx.`, a barrier or an MMIO store. Each is pure math
  or a copy on memory it is handed, with no spin loop and no integer flag store (the list's comments; `scripts/dis.sh`):
  the 4x4 and 3x3 matrix multiplies, the matrix-list multiply `sub_821094A0`, the CRT `memcpy` (`sub_82355910`:
  4 KB copies 534 → 109 ns), dequantize, a mesh interpolation, two CRT math routines, three box/min/max helpers. A
  handoff around them (a producer's flag, a consumer's index) is in their callers, whose acquire loads and release
  stores still order the plain accesses. The g13 vertex-ring copies (§11) go through `memcpy`; the GPU reads them
  after a later kick.
- `-fvisibility=hidden` on the recompiled library: the weak `sub_` wrappers were weak exports, bound by dyld, so
  every call went through a stub (`__stubs` 112 KB → 7.7 KB). The runtime's strong hooks still win at link time.

The generated C grows from 52 to 102 MB; `hpdh1` builds in 33–37 s (10 cores).

Per frame, main thread (ms of CPU; function shares from `sample` profiles scaled to the measured total):

| | Before | `cache_registers` | + `tso_exempt` | + hidden | + inline helpers (final) |
|---|---|---|---|---|---|
| Main thread | 9.1 (8.8–9.3) | 8.4 | 5.45 | 5.4 | **5.2** (4.9–5.6) |
| `sub_820C3F50` (4x4 multiply) | 2.25 | | | | 0.32 |
| `sub_821094A0` (matrix list) | 0.70 | | | | 0.16 |
| `sub_82355910` (memcpy) | 0.46 | | | | 0.28 |
| save/restore helpers | 0.57 | | | | 0 (inline) |
| dyld stubs | 0.09 | | | | 0.01 |
| everything else | 5.0 | | | | 4.4 |
| Process, all threads (% of a core) | 222% | | 197% | 196% | 193% |

fps: 60.0 before and after on an idle GPU (the frame is vsync-paced; GPU 11.5 ms). The main thread now has ~11 ms of
its 16.7 ms free. The next CPU item is not recompiled code: thread `g21` (entry 0x8227B2F8) uses a whole core in every
state (menus too: `g19`), which looks like a polling wait; `nfsmw-cp` takes 30%.

Verified with the final build: 0 FATAL / 0 ERROR; `ctest` 95 of 95; the wedding at 60 (`scripts/run_dev.sh`, 130 s,
no crash); the combat script of §5 for 490 s twice (Auto and 1x): no crash or hang, 3 autosaves, 30 fps except where
the GPU, shared with another game, was over 33 ms.

For the other X360 ports (hp5, hp6, ProStreet, Undercover): patch 0020, `cache_registers` and the visibility flag
apply as they are (nothing game-specific; a port with mid-asm hooks gets the cached registers by reference, the same
values). `tso_exempt` needs each game's own list from its profile and disassembly.

## 14. Lens flares through walls (2026-11-28)

**Bug (owner, 60 fps gameplay, Internal Resolution 2x):** star-shaped lens flares of street lamps drawn over walls,
Harry and the ground in the London alley and street and the Burrow at night, with the lamp hidden.

**How the game does it:** each frame the lights' occlusion test is 17 one-point draws (`vs_12047e14007765e9`,
`PA_SU_POINT_SIZE` 0x00080008 = 1 pixel, LEQUAL, no writes), each in its own ZPD bracket (reports at 0x076B3xxx;
three 64-byte blocks per light, used in turn). The flares are the `vs_8ecf0dd8bfef6e10` sprites later in the frame.
No viz queries: `PM4_VIZ_QUERY` never comes and no `DRAW_INDX` has a viz dword. The light's query ring
(sub_820E25B0: count at +640, index at +644, 20-byte entries) reads the oldest entry once, two frames after its
Issue, through GetData (0x820DCF70 → D3D's sub_82287550) and ignores the return value. D3D's GetData, for a query
whose report still holds Issue's 0xFFFFFEED marker (or whose fence is not passed), stores **1 sample** and returns
S_FALSE: a pending query reads as a visible light.

**Root cause:** counted occlusion queries (`NFSMW_OCCLUSION`, on by default) store an END's report when its
submission completes. At 2x the GPU is ~20 ms a frame, so the END reaches guest memory 30–40 ms after the command
processor: past the two frames (33 ms) the game waits at 60 fps. Every late light read 1 sample → flare drawn. At 30
fps (66 ms) or 1x (CP → store 8–11 ms) the counts landed in time, which is why it showed only at 60/2x. Evidence:
same view, 60 fps, 2x: every 0x076B3xxx count 0 (all lights hidden) yet flares drawn; `NFSMW_OCCLUSION=0` (zeros at
the command processor, never pending): no flares; `NFSMW_OCCLUSION_FAKE=5000`: the owner's flares exactly.
Xenia's "lights are not occluded" is its fake sample count, a different cause.

**Fix (runtime, generic):** a provisional END report. When the command processor reaches a counted END it stores
at once the count last stored at that address (`gpu::zpd::LastCounts`, the same light's query three frames back),
and the real count overwrites it when it lands. A first use (no count yet) stays pending as before. Visible lights
keep their flares (Shaftesbury Avenue's far lamps: counts 1, flares drawn); a light that changes takes a few frames
more, as the console's latency. `NFSMW_OCCLUSION_PROVISIONAL=0` turns it off (A/B); the `[zpd]` line counts
"provisional first".

| Run (alley, 60 fps) | CP → store | Flares on Harry and the wall |
|---|---|---|
| 1x, off / on | 11.0 / 7.5 ms | none / none |
| Auto (2x), off | 40.2 ms | yes |
| Auto (2x), on | 37.1 ms | none |

Perf at Auto: no cost (one 32-byte store per END, 18 a frame); fps 44–49 off vs 48–54 on in the same view (fewer
flare sprites; GPU shared with another agent, so noisy). Test: `tests/zpd_report_test.cpp` `Provisional()`.

For the other X360 ports (hp5, hp6, ProStreet, Undercover): the same runtime code, counting on by default; any game
that reads a query once without retrying (as here) sees a late one as 1 sample. Backport `LastCounts` and the
provisional store as they are; check with the `[zpd]` line.

## 15. Sliding night shadows: the cascades kept each other's casters (2026-11-28)

Owner's play-test (2026-11-28, after the param_gen fix f8de0e3): big hard-edged dark polygons and light wedges on the
ground and walls at the wedding tent, the Burrow lawn and the London street and alley, sliding with the camera.

**How the shadows work.** Per frame: 3 sun cascades, each 1024x1024, drawn into one depth surface (EDRAM base 0x4C0,
1x, pitch 1040) and resolved side by side into a 3072x1024 `k_24_8` texture (09B27000, +0x20000 per cascade). The
forward-lit pixel shader (`ps_a822c0b3f8ae18b1`, vertex shader `a041b74ea0f1a0b1`) gets each cascade's light-space x,
y and depth in interpolators 7, 8, 9 (one cascade per component), picks the first cascade that holds the pixel, and
does a 4-tap point-filtered PCF. Past the cascades it fades to "in shadow" by view distance (24.6 m, 6.15 m ramp).

**Ruled out** (static camera in dialogue, the shadow on the street changes from frame to frame; same pattern every
run): 1x vs Auto, `NFSMW_RESOLVE_REPEAT=0` + `NFSMW_RESOLVE_COVER=0`, `NFSMW_SHADOW_DEFER=0`, `NFSMW_FUSE_PARTIAL=0`,
`NFSMW_RESOLVE_TO_TEXTURE=0`, `NFSMW_OCCLUSION_FAKE`, predicated tiling (no packet skipped), hardware depth bias (the
game sets none), clipping (`PA_CL_CLIP_CNTL` 0x80000). The caster and receiver matrices agree (caster `c0-c2` = the
receiver's scale times its light rows; the caster depth offsets are the receiver's + 7e-6..3.7e-5, the game's bias).

**Evidence.** Debug pixel shaders (the translated GLSL patched at load, temporary) showed:
- Cascades 1 and 2 both hold the street in front of the player but disagree: cascade 1's map is empty there (depth
  1.0), cascade 2's is 0.1 m+ above the street (receiver depth - map > 2e-4).
- Skipping the draws of cascade 0's casters alone (a temporary per-frame draw counter) changed cascade 2's map at the
  street; skipping cascade 2's own casters left cascade 0's and 1's shapes in its third of the atlas. The surface
  was not cleared between cascades.
- The clears (`NFSMW_DRAW_LOG_VERTICES`): a 1x rectangle x 959.5..1023.5 and a 4x rectangle at pitch 520 x
  -0.5..479.5, y -0.5..511.5 (1x columns 0-959), z 1, depth-only mode, `RB_DEPTHCONTROL` 0x76 (z ALWAYS, written).
  At the frame's start `RB_COLORCONTROL` is 0x06 and both are classified as clears; between cascades it is 0x0E
  (alpha test on, left by the alpha-tested casters), `Classify` returned "not a clear", and the 4x part stayed in the
  pitch-520 layout. The 1x layout kept the earlier cascades' depths in columns 0-959.

So each later cascade cast the earlier cascades' casters through its own (camera-fitted) matrix: shadows of things
that aren't there, which move whenever the cascade fits move with the camera.

**Fix** (`gpu/draw_clear.h`, `renderer.cpp`): `Draw::pixelShaderRuns`. A depth-only draw runs no pixel shader
(`depth_only.h`; the renderer already draws it without one), so neither the alpha test nor the bound shader's kills,
fetches or depth export can stop it from being a clear. `NFSMW_DRAW_CLEAR_DEPTH_ONLY=0` keeps the old rule;
`draw_clear_test` has DH1's cascade clear.

**After** (same save and script): the street is evenly moonlit with Harry's own shadow, the wedge is gone; still camera:
no frame-to-frame change; right-stick orbit (`NFSMW_VIRTUAL_PAD`): no dark polygons following the camera. Same at 1x
and Auto.

Cost: each cascade clear now goes through `PropagateDrawClear` both ways (the 1x strip to the 4x layout, the 4x part to
the 1x one): 6 depth blits and pass breaks a frame. Sequential 100 s runs, same save, the last 6 `[perf]` windows: GPU
busy 12.7 -> 13.4 ms at 1x, 22.05 -> 22.4 ms at Auto (2x). If it matters, a clear written as a clear of the other
layout's rectangle (one value) could replace the blit.

Tools left behind: none (the debug shader patch, draw skip counter and clear log were temporary). The scratch
translator for dumped shaders (`NFSMW_DUMP_SHADERS` writes guest byte order: byte-swap before `TranslateShader`) is a
dozen lines around `gpu::TranslateShader`.

Not checked here: the wedding tent and the Burrow (no save there); they use the same cascade path and clear.
Backport: OotP, HBP, ProStreet and Undercover have the same `draw_clear.h` (`Classify` refuses any alpha-tested
draw); the fix is generic (a depth-only draw never runs a pixel shader) and safe to copy, then check each game's
shadows.
