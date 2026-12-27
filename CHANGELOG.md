# Changelog

## 0.2.0 (2026-12-27)

The port has a new base and draws with Metal. The picture can fill wider screens, and the graphics are prepared from your disc when you install. **HDR Output**, **Upscaling** and the automatic resolution are gone.

### Graphics

- Changed: the game draws with Metal. Vulkan and MoltenVK are removed.
- New: **Aspect Ratio**, with 16:10, 21:9, 32:9 or the shape of your screen. You see more of the world. Films and the main menu stay in 16:9.
- Improved: the graphics are prepared when you install, not while you play.
- Improved: **Resolution Scale** goes up to 5x. New players start at 2x.
- Improved: **Anti-Aliasing** now draws the scene itself with more detail at the edges (2x or 4x). It is off until you choose it.

### Controls

- New: **Keyboard as Controller**. The keyboard can also be one more controller.
- Changed: the keyboard plays when no controller is connected. In version 0.1 it always did. **Keyboard as Controller** changes this.

### Performance

- Improved: with **Frame Rate** 60, an M1 Pro draws most of Gringotts at 2x with 60 pictures a second. Version 0.1 reached that only at 1x.

### Settings

- New: **Picture Look**, **Contrast**, **Gamma**, **Saturation** and **Warmth**.
- Improved: **Show FPS** also shows the slowest picture of each second, in milliseconds. **FPS Corner** and **FPS Size** place the numbers.
- Changed: some settings have new names. **Internal Resolution** is now **Resolution Scale**, **Gameplay Frame Rate** is **Frame Rate**, **Performance Overlay** is **Show FPS**.
- Removed: **HDR Output**, **HDR Strength**, **Upscaling**, **Mipmaps**, **Xbox 360 Display Gamma**, the 1.5x step, **Check for Updates** and **Save Bug Report**.

### Saves

- Changed: saves have a new folder, `saves/`. Your saves of version 0.1 are copied there at the first start.

### Installer

- New: the installer can remove the game. Your saves stay unless you choose to delete them.
- New: you can choose the folders of the app, the game files, the saves and the logs.

### Technical

- Changed: the port has a new base, the porting kit's own Xbox 360 code.
- Changed: the project is now under the MIT license. Version 0.1 stays under GPL-3.0-or-later.

### Before you update

- These settings are gone: **HDR Output**, **HDR Strength**, **Upscaling**, **Mipmaps**, **Xbox 360 Display Gamma**, the automatic resolution and the 1.5x step. If you need them, keep version 0.1.0.
- **Anti-Aliasing** starts at **Original**, whatever you chose before.

### How to update

- Open the new installer and choose your disc image again. It takes the place of version 0.1.0.
- At its first start the game copies your saves, keys and most settings of version 0.1.0. The old files stay where they are.

### Good to know

- **Master Volume** has a new scale: 70% of version 0.1 becomes 50% and is as loud as before.
- The new version uses the folder `game/` of version 0.1.0. **Remove** leaves it there, about 5 GB: delete it by hand, but only after **Remove**.
- Another choice of **Anti-Aliasing** prepares the graphics again at the next start.

## 0.1.0 (2026-11-28)

First release: Harry Potter and the Deathly Hallows - Part 2 (USA Xbox 360 disc), built on your Mac from your own disc image by the installer.

- Plays from a new game through Gringotts to Hogsmeade, with saving and Continue.
- The game's own 30 fps, or 60 fps (Settings > Display > Gameplay Frame Rate).
- Up to 3x the console's resolution; Auto picks 1x at 60 fps and up to 2x at 30 on a Mac's built-in GPU.
- Anti-aliasing, HDR, brightness, sharpening and upscaling options.
- B skips any cutscene, the first time too.
- A settings menu over the game: Back + Start, F1 or Cmd+,.
- Controllers (Xbox, PlayStation, MFi) and the keyboard; vibration.
- Known limits: 1.5x and 2x run below 60 fps on an M1 Pro; chapters after Hogsmeade aren't tested.
