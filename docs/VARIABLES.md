# Console variables

This file gives the console variables that the modern build adds or
changes: what each one does, its default, and the `MODERN.md` item that
added it. The console commands are in [`CONSOLE.md`](CONSOLE.md). The
other changes of the modern build are in [`MODERN.md`](MODERN.md).

This file does not give all the variables of the engine and the game.

## How to set a variable

- In the modern build, open the console (`CONSOLE.md`) and type
  `Name value`.
- On the command line, give `+Name value` (for example
  `+MasterServer host:port`).
- Put the line in `autoexec.cfg` in the game directory. The game reads
  this file when it starts.
- The options menus set most of these variables. The table gives the
  menu item where there is one.

"Saved in autoexec.cfg" in the table means that the game writes the value
to `autoexec.cfg`, so the value stays for the next start.

## Modern build

| Variable | Type | Default | What | Id |
|---|---|---|---|---|
| `WindowMode` | int | (none: a first run, then 2) | With `Windowed` 1: 2 gives a borderless window at the resolution of the desktop. Other values give a window with a title bar. Options, Graphics, "Window mode". Saved in autoexec.cfg. A config without it starts borderless, if `Windowed` is not 1 | M-9 |
| `Windowed` | int | (engine) | The existing variable of the engine (the two renderers read it when they start). Now, "Window mode" also sets it: 0 is full screen, 1 is a window (of the two kinds). The game sets the mode again when it changes | M-9 |
| `MenuScale` | int | 100 | The page of the menus, as a percent of the height of the screen that it fills (0: the retail size; never smaller than the retail size, never wider than the screen). Options, Graphics, "Menu size". Saved in autoexec.cfg | M-15 |
| `HUDScale` | int | 75 | The scale of the HUD, as a percent of the height of the screen over 480 (0: the retail size; never smaller than the retail size). Options, Graphics, "HUD size". Saved in autoexec.cfg | M-16 |
| `MasterServer` | string | (empty = `master.333networks.com`) | The GameSpy master server. The game reads the Internet list from it, and a hosted Internet game reports to it (host or host:port; `none`: neither). `+MasterServer`, saved in autoexec.cfg. A dedicated server uses `-MasterServer` | M-17 |
| `UpdateRate30`, `Connection30` (profile), `Bandwidth30` (server config) | flags | -- | These show that the one-time increases of M-19 are done | M-19 |
| `NetPosLog` | int | 0 | (Modern debug build only.) 1: on each multiplayer frame, the game writes the positions of the other characters to netpos.log | M-19 |
| `FieldOfView` | int | 90 | The horizontal field of view of the player at 4:3, in degrees (60..130). The field of view of each character changes with it. A wide screen makes it wider again. Options, Graphics, "Field of view" (75..120). Saved in autoexec.cfg | M-3 |
| `RestrictCinematicsTo4x3` | int | 0 | 1: black next to the centred 4:3 area while a cinematic plays. Options, Graphics, "Cinematics" (Widescreen, 4:3). Saved in autoexec.cfg | M-2 |
| `FramerateLimit` | int | 240 | The maximum frames a second of the client (0: no limit), in single player and multiplayer, but not while a world loads. Options, Graphics, "Frame rate limit" (60, 120, 144, 240, None). Saved in autoexec.cfg | M-13 |
| `PadLookSpeed` | float | 1 | The right stick of the controller: the turn rate, times 180 degrees a second across and 120 up and down. Controller, "Look speed" | M-7 |
| `PadInvertY` | int | 0 | Up on the right stick looks down. Controller, "Invert look" | M-7 |
| `PadLookCurve` | float | 2 | The response of the right stick: the game raises its deflection past the dead zone to this value (1: linear) | M-7 |
| `PadLookDeadZone` | float | 0.15 | The radial dead zone of the right stick (0..0.9 of its travel). Controller | M-7 |
| `PadMoveDeadZone` | float | 0.2 | The radial dead zone of the left stick. Controller | M-7 |
| `Antialiasing` | int | 0 | `d3d9.ren`: samples for each pixel (0 off, 2, 4, 8), read when the renderer starts | M-29 |
| `RenderD3D9` | flag | -- | This shows that the one-time change of a config from `d3d.ren` to `d3d9.ren` is done | M-29 |
| `ConsoleBackdrop` | int | 0 | The backdrop of the console: 0 `console.pcx` (the art of the retail console of the engine), 1 black | M-25 |
| `LoadScreenWait` | int | 1 | 1: after a level of a single-player mission loads, the loading screen stays with "Press any key to continue." until a key, the left mouse button or a controller button is pressed. The game does not run while it waits. 0: straight into play (the variable of NOLF2) | M-30 |
| `OldMouseLook` | int | 0 | The retail mouse look (the DirectInput offsets of the engine, `CursorCenter 1`) in place of raw input. Controls, Mouse, "Legacy mouse look". Saved in autoexec.cfg | M-6 |
| `NoRawInput` | int | 0 | The new mouse look from the motion of the cursor (the game puts the cursor back in the middle of the window on each frame), in place of raw input. Saved in autoexec.cfg | M-6 |
| `MouseYRatio` | float | 0.55 | The vertical turn for a mouse count divided by the horizontal turn, in angle (0.05..10; 1: equal). 0.55 is the retail ratio: 1.1 (the vertical scale over the horizontal scale) x 45 (degrees of pitch for an offset of 1) / 90 (degrees of yaw). Raw input: the vertical offset is the horizontal offset x `MouseYRatio` x 2. `OldMouseLook 1`: the vertical offset of the engine x `MouseYRatio` / 0.55. Not the controller. Controls, Mouse, "Vertical sensitivity" (percent). Saved in autoexec.cfg | M-6 |
| `VSync` | int | 0 | `d3d9.ren`: 1 waits for the refresh of the display. `d3d.ren` in full screen: 1 is the retail flip, which waits for the vertical blank; 0 copies the frame with a `Blt`, and the frame-rate limit sets the rate. Under Proton, the Steam overlay shows with `d3d.ren` only with `VSync 1` | M-24 |
| `LockOnFlip` | int | 0 | `d3d.ren`: 1 locks a corner of the back buffer before each flip, as retail did. Under Wine and Proton, this lock makes each frame slow | M-23 |
