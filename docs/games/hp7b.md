# Game notes: Harry Potter and the Deathly Hallows - Part 2 (Xbox 360)

Facts about this game for developers and AI agents. How each was found: [port notes](../PORTING-hp7b.md).

## The game

| | |
|---|---|
| Developer, publisher | EA Bright Light, Electronic Arts |
| Year | 2011 |
| Engine | EA Bright Light's own, as in Part 1 (porting kit: `docs/engines/ea-bright-light-hp7.md`); sound by Wwise; films WMV through Microsoft's player (XMV) |
| Original picture and speed | 1152x720 with one sample a pixel (no anti-aliasing), shown as 16:9; 30 pictures a second |
| Program | `default.xex`, linked as `Game_FINAL.exe`; title 45410955, media id 0F058029 |
| Files on the disc | 145 files, 5,473,867,610 bytes: `default.xex` (XDK 2.0.20500), levels `*.bin.gz` (one zlib stream each) with `*_anim.bin`, sound and speech `*.pck`, films in `hd/` and `pal/` |

## Supported discs

| Version | Works | Program | SHA-1 or SHA-256 of the program |
|---|---|---|---|
| USA (English, French, German, Italian, Spanish), title 45410955 | yes | 7,479,296 bytes | SHA-256 `885309ad787514674f35673287c74db0b2aced1906f2b4b962ec34ff3e247357` |

How the installer recognises the disc: by the title id and the SHA-256 of `default.xex`. It checks every copied file against
`games/hp7b/files.json`.

## What is special in this game

- The world follows the measured time, so 60 pictures a second run at the same speed. Films, the title and the main menu keep 30.
- Every shader lies in the level files, as compiled containers with the passes of each effect (`games/hp7b/levels.cpp`). The installer makes all
  graphics ahead from the player's disc.
- Films are opened as `HD\<language>\<name>.wmv` first, then as `HD\<name>.wmv`. The backgrounds of the title and the main menu are films too.
- **Skipping a film.** The game notes the films a save has seen, up to 32, at save + 308. B is action 172. Its own skip stops the film, the film's
  sound (`DH2_CS*.pck`) and the timeline of the level script.
- XMA sound is only the music of the title and the story text. The sound of play and films is not XMA.
- The game's clock limits one step to 100 ms.
- The game saves by itself. The first autosave is before the opening film, so **Continue Game** shows that film again.
- Saves and settings of version 0.1.0 are copied once (`engine/x360/host/import_old.cpp`); checked with a save and
  settings written by 0.1.0.
- The scene has one sample a pixel: seen in every pipeline that draws Gringotts; only the clear of the surface uses four
  (600 wide with 4 samples covers the same memory as 1200 wide with one).
- The program still holds the developers' 402 named variables, the renderer's own among them.

## Traps

| What happens | Why | What to do |
|---|---|---|
| After a skipped film its sound goes on and the level waits | only the film's reads were ended, as Part 1 allows | use the game's own skip |
| The front end asks for British English files | the disc has `eng_gb` only | nothing: region FF and language 1 choose it |
| A film may open with one green picture (told by another project, not seen here) | its new textures are zero until the first picture | look at the first pictures of each film |

## Addresses and hooks

Valid only for the program above. How we know: read in the code, seen in a run, or concluded.

| What | Address | How we know |
|---|---|---|
| Tells the GPU how long a picture stays; device word +13872 | 823877E0 | read; hooked (60 pictures) |
| The film player draws a picture | 823C2BD8 | read; hooked (films stay at 30) |
| Notes a film as seen, answers whether it was | 8236F438 | read; hooked (B skips the first time too) |
| Game clock object, its update | 82721258, 821CC870 | seen in runs |
| The clock adds the time of a picture (r4, microseconds) | 821CC558 | read; hooked, measured |
| Real-time clock object | 827211A0 | seen in runs |
| Sets how long a picture stays | 82382F20 | read |
| Stops for good after a fatal error; "Out of Memory" message | 82365230, 82160428 | read |
| Pointer to the heap manager | 82609A2C | read |
| Gives the language | 8236FFA8 | read |
| memset, memcpy | 82541260, 82540D30 | read |
| Main loop, swap, present | 82370C08, 82387C10, 8213DD48 | seen in runs |
| Save loader | 821D7300 | seen in runs |
| setjmp, longjmp | 825473F0, 825470D0 | read |
| Registers a developer variable (r4 name, r5 handler and address) | 823E2A00 | read |
| The renderer's variables, as offsets of its object | 8219A950 | read, not tried |
| Renderer's set-up; writes the picture's shape (16/9) to its object + 0xEF88, read by 15 functions | 8213FD90 | read, not tried |
| Direct3D's clear shaders: vertex, pixel | 8203DB30, 8203DB08 | the same bytes as in Part 1 |

## Fixes

| Problem | Cause | Fix | Notes |
|---|---|---|---|
| The game's clock runs slower at 60 | game time is rounded down to whole milliseconds each picture | hook of 821CC558 | [4](../PORTING-hp7b.md#4-fixes-found-while-playing) |
| B skips a film only on the second time | the game keeps a list of films seen | hook of 8236F438 | [4](../PORTING-hp7b.md#4-fixes-found-while-playing) |
| Graphics compiled during play | passes without a pixel shader and some blend states were not prepared | `games/hp7b/levels.cpp`, `shaders.cpp` | [3](../PORTING-hp7b.md#3-the-graphics-are-prepared-ahead) |
