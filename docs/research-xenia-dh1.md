# Research: Xenia / emulators for HP Deathly Hallows Part 1 (454108F9)

Researched 2026-11-27. "UNVERIFIED" marks anything not read from a source.

## 1. Xenia compatibility reports

**xenia-project #1969** (https://github.com/xenia-project/game-compatibility/issues/1969), "454108F9 - Harry Potter DH1", opened 2022-06-27, open, locked 2025-03-11. Labels: state-gameplay, apu-silent.
- Xenia build: master commit 2606fa570 (no release version).
- Reported: audio plays but eventually goes silent; lights not occluded; low FPS with low CPU/GPU use; rumble stuck on ("vibrates uncontrollably"), and levels will not load until it stops.
- Progress: new game played until Grimmauld Place. Saves work. Only setting mentioned: vsync disabled.
- No config flags, no workarounds, no fixes in comments. The only comment (Margen67) links Canary #518.

**xenia-canary #518** (https://github.com/xenia-canary/game-compatibility/issues/518), opened 2025-03-10, label state-gameplay, no comments.
- Canary commit 01fc219fc (https://github.com/xenia-canary/xenia-canary/commit/01fc219fc2503250fef987dfae94dfa6f3fa7ae2).
- Entire report: "720/1440p no issues." No flags.

**DH2 (title 45410955)**:
- Canary #519 (https://github.com/xenia-canary/game-compatibility/issues/519): same commit, "720/1440p no issues", state-gameplay.
- xenia-project #686 (https://github.com/xenia-project/game-compatibility/issues/686): 2016 report, "gameplay with graphic artifacts". 2022 comment (commit 3a115ae6a): "fully playable. A strange sound plays over the gameplay at all times, but audio otherwise works".

Takeaways: no one documents a flag fix. Canary users report the game plays fine, so Xenia (which really decodes XMA and runs the GPU) does not show our symptoms. The only emulator-side hint is audio going silent on old master (APU), and stuck rumble (XInputSetState vibration from the game; we should make sure vibration is cleared or ignored).
Generic Xenia flags (apu, gpu, vsync, protect_zero, mount_cache, render_target_path, use_fuzzy_alpha_epsilon) were NOT mentioned by any report for this game. UNVERIFIED that any of them matters.

## 2. Patches / per-game config
- Searched the full tree of xenia-canary/game-patches (524 paths) via https://api.github.com/repos/xenia-canary/game-patches/git/trees/main?recursive=1: **no file for 454108F9 or 45410955**, nothing matching "harry"/"hallows". Repo: https://github.com/xenia-canary/game-patches. So no 60 fps/resolution patches and no per-game toml exist. (Snapshot of the tree on 2026-11-27.)

## 3. Engine info (EA Bright Light), frame pacing, emulator bugs
- Developer/publisher: EA Bright Light / EA; release Nov 2010; Kinect missions on 360 (https://en.wikipedia.org/wiki/Harry_Potter_and_the_Deathly_Hallows_%E2%80%93_Part_1_(video_game)).
- macXenos (a Xenia Canary fork on Mac) runs both DH1 and DH2 at a fixed 30 fps on M4 mini / M4 Pro / M1 Max (see section 4 link). This confirms the 30 fps lock. Its DH1 row has no notes, i.e. no known issue listed.
- Nothing found online on Bright Light engine internals, DH1/DH2 frame pacing, or emulator bugs beyond the above. UNVERIFIED anything else.

## 4. Xbox 360 emulation on macOS Apple Silicon (late 2026)
**Yes, one practical option exists: macXenos.**
- macXenos 1.1 (released 2026-11-25), a Mac port of Xenia Canary, signed and notarized universal DMG. Releases: https://github.com/bourbonicfisky/macXenos/releases. Site: https://macxenos.com. Announcement: https://blog.greggant.com/posts/2026/11/13/announcing-macxenos-xbox-360-emulation-for-mac.html. BSD-3-Clause, source public; build doc: https://github.com/bourbonicfisky/macXenos/blob/main/docs/building.md (Xcode, brew cmake ninja python molten-vk vulkan-loader; macOS only; Vulkan renderer bundles MoltenVK; compatibility page mentions "Metal renderer", so UNVERIFIED which path DH1 uses).
- Requirements: macOS 15+, Apple Silicon (Intel with AMD RX 580 best effort).
- Install: download macXenos-1.1.dmg, drag to Applications, File > Open an .iso / .zar / unpacked default.xex, plug controller. First launch of each game stutters while shaders build (https://macxenos.com).
- **DH1 and DH2 are in its tested list** (https://github.com/bourbonicfisky/macXenos/blob/main/docs/compatibility.md, lines 241-242): DH1 test reaches "In the motorbike sidecar above the clouds", 30 fps on M4 mini, M4 Pro, M1 Max, build 1.1 (2026-11-25). DH2: "Gringotts caverns ledge", 30 fps. The test only plays the opening; later problems are not covered. Audio is not described for any game in the table. UNVERIFIED whether DH1 music/SFX is right.
- **Use as a reference**: run our own legal copy in macXenos to see correct visuals/audio of the chase and tunnel (stripes, "(A) Talk" prompt, music). Source is available to see how its XMA/audio and eDRAM/Metal paths handle this game. Caveat: the compat test stops at the sidecar scene, before the tunnel section probably.
- Other Mac Xenia efforts: https://github.com/blasian01/Xenia_Apple_Silicone (experimental, Vulkan->MoltenVK->Metal, pushed 2026-11-24; audio status not stated; build with CMake, ad-hoc codesign, xattr -cr); rustybusgaming/xenia-canary PRs #1 and #2 (https://github.com/rustybusgaming/xenia-canary/pull/2: Skate 3 menus on M3; MoltenVK lacks geometry shaders/cull distances so rectangle lists are expanded in the vertex shader; vblank loop fixed for non-Windows). Upstream: xenia-canary PR #839 "Initial port to Apple Silicon macOS" still open (https://github.com/xenia-canary/xenia-canary/pull/839); #1247 closed unmerged (https://github.com/xenia-canary/xenia-canary/pull/1247).
- MoltenVK-specific note useful for our "yellow stripes/moiré": MoltenVK lacks cull distances/geometry shaders (PR #2 above); similar missing-clip-plane or rect-list behaviour could cause artifacts on Metal. UNVERIFIED link to our bug.
- Not found/not checked: UTM x86 emulation, CrossOver+Xenia on Mac. UNVERIFIED; expect poor performance (Xenia needs x64 JIT + Vulkan; CodeWeavers only lists the PC Part 1 game: https://codeweavers.com/compatibility/crossover/harry-potter-and-the-deathly-hallows-part-1).

## 5. Reference footage (YouTube; durations/timestamps not checked, I cannot watch video)
Opening chapter is "The Seven Potters" (Privet Drive, then sky/bike chase) in the walkthrough listings. Marketplace page: https://marketplace.xbox.com/en-gb/Product/Harry-Potter-and-the-Deathly-Hallows-Part-1/66acd000-77fe-1000-9115-d802454108f9
- Part 1 (Seven Potters), PS3/360/PC/Wii, 4TH AJG PLAYS: https://www.youtube.com/watch?v=yWWkIKTRyBU
- Xbox 360 full game longplay 4K60, Game Master TV: https://www.youtube.com/watch?v=1mhLWJDsLh4 (the Seven Potters and bike chase should be early; seek about 0:10-0:40, UNVERIFIED)
- 100% walkthrough Part 1 and Part 2 (PS3/X360/PC), HogwartsIsHome: https://www.youtube.com/watch?v=AQ6TnPnmdms and https://www.youtube.com/watch?v=1z7IjeluFFE (note: other listing says chapter 1 is "The Wedding at the Burrow", so the bike chase may be in a later part, UNVERIFIED chapter order)
- Walkthrough Part 1 "The Wedding" (Wishingtikal): https://www.youtube.com/watch?v=74oPbZyHYJY ; Part 1 BeemoManTV: https://www.youtube.com/watch?v=GBBy3PqB-zM ; Part 2 Cafe & Grimmauld Place: https://www.youtube.com/watch?v=2zJX_sX5ek8
- Full game, Video Game Universe: https://www.youtube.com/watch?v=65QYg9lhKu8 ; DS longplay (different version): https://www.youtube.com/watch?v=5zEjIuN7GPc
- Xbox 360 short, Tom Fiftey: https://www.youtube.com/watch?v=bH-GsKTS8xY
- Film scene reference (not the game): https://www.youtube.com/watch?v=rUrSb-UJj-k
- No text source describing tunnel wall appearance or the "(A) Talk" HUD was found. Look at the videos directly.
