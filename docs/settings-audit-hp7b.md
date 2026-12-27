# Settings audit

State of version 0.2.0.

One line per row of the settings menu (`engine/x360/host/rows.cpp`, `games/hp7b/game.cpp`). A row is `proven` when its effect was seen
in this game: a picture, a log line, a measurement. `open`: not tried in this game.

| Page | Row | How proven | Status |
|---|---|---|---|
| Graphics | Display mode | window and full screen by the menu, both seen; kept after a restart | proven |
| Graphics | VSync | Off by the menu; kept after a restart. Its effect does not show in a still picture | kept; effect open |
| Graphics | Aspect Ratio | 21:9 and 16:10, by eye: title, main menu, story film, cut scenes and play in Gringotts, status display; 0 pipelines compiled in play. By the menu 21:9 has bars above and below, 16:10 at the sides of a 16:9 window; kept after a restart. 32:9 not run | proven at 21:9 and 16:10 |
| Graphics | Resolution Scale | 2x and 3x timed in full screen at the start of Gringotts, 60.0 each ([notes](PORTING-hp7b.md#8-speed)); 3x by the menu kept after a restart; 4x and 5x not run | speed measured, choice kept |
| Graphics | Anti-Aliasing | 2x by the menu, kept after a restart; edges not compared | kept; effect open |
| Graphics | Anisotropic Filtering | 16x against Original on the ground: 31 dB, two equal pictures 50 dB; kept after a restart | proven |
| Graphics | Sharpening | 100% against Off on the ground: 36 dB, two equal pictures 50 dB; kept after a restart | proven |
| Graphics | Picture Look, Brightness, Contrast, Gamma, Saturation, Warmth | each changed alone and back in Gringotts, seen; kept after a restart | proven |
| Graphics | Frame Rate | 59.5 to 60 pictures a second in Gringotts at 2x; films at 30.0; game clock against real time the same as at 30 (main menu). By the menu: 30.0, 60.0, 30.0; kept after a restart | proven |
| Graphics | Show FPS, FPS Corner, FPS Size | numbers on, bottom right, large: seen; kept after a restart | proven |
| Sound | Master Volume | 50% by the menu, kept after a restart; loudness not measured | kept; effect open |
| Sound | Mute | the sound given to the Mac is 0 for the 5 s it was on, and back after it | proven |
| Sound | Mute in Background | on by the menu, kept after a restart; not tried behind another app | kept; effect open |
| Controls | Test controller and keys | a scripted controller: the page names it and shows the stick at 0.15 as the game receives it (picture) | works |
| Controls | Vibration | On: felt with a PS4 controller over Bluetooth; Off is written and kept after a restart | On works; Off not felt |
| Controls | Stick Dead Zone | the stick at 15 % of its way: the game receives 0.15 with the dead zone at its lowest, nothing with 25% (pictures); kept after a restart | proven |
| Controls | Trigger Dead Zone, Keyboard as Controller | changed by the menu, written and kept after a restart; the effect was not looked at | value only |
| Controls | Keyboard keys: the table of keys, Reset to default | the table is shown and the row asks for the new key (picture); no key was changed | partly |
| Other | Game files, Saves, Logs: Open | | open |
| Other | About | version and day of the install shown | proven |
| Other | All settings: Reset to default | every row back to its default, the settings file empty | proven |

## Resolution Scale

The menu names multiples of 1280x720. The game draws its scene 1152 wide and it is shown in 16:9. 2x is the default: it keeps 60 pictures a second on an M1 Pro. 2x is marked as
measured smooth (`SMOOTH_SCALE`). Resolution Scale and Anti-Aliasing need a restart; the other rows apply at once.

The menu keeps its choices in `player/settings.ini`.

Anti-Aliasing, Anisotropic Filtering, Master Volume and Stick Dead Zone have help texts of this game (`games/hp7b/game.cpp`).

## Rows left out

This game gives the shared rows no hooks for Motion Blur, Bloom, Ambient Occlusion and Detail Distance, so they are not in its menu.
