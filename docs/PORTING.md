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
