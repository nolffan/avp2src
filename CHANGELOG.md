# Changelog

What the modern build changes from the retail games: _Aliens versus
Predator 2_ 1.0.9.6 and _Primal Hunt_ 1.0.2.2.

The legacy build is the retail games, built again from source, with no
change and with their bugs. Nothing below applies to it.
[`docs/MODERN.md`](docs/MODERN.md) gives each change in detail, under its
id (M-1 and so on). [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) gives
the retail bugs.

## Unreleased

There is no numbered release yet. The `nightly` release on GitHub has
the newest modern build.

- The game starts again on Windows when its directory has the retail
  `MP3DEC.ASI`. A nightly of December 2026 stopped at the start with a
  stack overflow in `mss32.dll` (an OpenMiles fix). The game now ignores
  the Miles plugins in its directory.
- Internet play uses the 333networks master server. OpenSpy, the master
  server before, closed in December 2026. A setting that still names
  `master.openspy.net` gets the new one (M-17).

## The modern build, compared with retail

### Graphics and display

- Widescreen at all aspect ratios: the menus keep 4:3, and the game uses
  the full width (M-1).
- An option to keep the cinematics at 4:3 on a wide screen (M-2).
- A field-of-view setting, `FieldOfView` (M-3).
- The menus and the HUD scale with the screen: `MenuScale`, `HUDScale`
  (M-15, M-16).
- Full screen, a window at all sizes, or a borderless window at the
  resolution of the desktop (M-9).
- Alt+Tab in a window or a borderless window: the game comes back as it
  was (M-21).
- The game is DPI-aware on Windows. With display scaling above 100%, it
  fills the screen and the clicks hit the buttons (M-27).
- A Direct3D 9 renderer, `d3d9.ren`, is the default renderer, with up to
  16x anisotropic filtering and up to 8x antialiasing (M-29, M-4, M-5).
  The retail renderer's code is beside it as `d3d7.ren`.
- No lock of the back buffer before each flip, and a `VSync` setting
  (M-23, M-24).

### Frame rate and timing

- A frame-rate limit, `FramerateLimit`: 60, 120, 144, 240 (the default)
  or no limit, in single player and multiplayer (M-13).
- The world stays at real time at all frame rates, the animations lose
  no time, and the clocks come from the performance counter (M-10..M-12).
- Amounts that the game applied one time each frame are now for each
  60th of a second (M-14).
- The rate of fire of a weapon whose fire animation does not loop does
  not change with the frame rate (M-37).

### Controls

- Raw mouse input. The mouse look does not change with the frame rate
  (M-6).
- Controllers through XInput, in place of DirectInput joysticks (M-7).

### Console

- A console in single player: the `ToggleConsole` control or Shift+Esc
  (M-25). See [`docs/CONSOLE.md`](docs/CONSOLE.md).
- A command with a character above 127 is not cut (M-28).
- "Press any key to continue." after a level loads, `LoadScreenWait`
  (M-30).

### Sound, music and movies

- Open-source middleware: our Bink player on FFmpeg, and OpenMiles in
  place of Miles. There is no RAD or Miles binary (M-X1..M-X3,
  M-X5..M-X7).
- The music plays through the Microsoft DirectMusic, also under Wine and
  Proton (M-X4).

### Multiplayer

- Internet play through a GameSpy master server, by default 333networks
  (`MasterServer`), without WON and without a CD key (M-17, M-18).
- The other players move smoothly (M-19).
- The console of a dedicated server shows the game's text as text, and
  writes `server-console.log` (M-20).
- Dedicated servers on Linux, on our own `server.dll` (M-26).
- Text from the network goes into its buffers with a limit, and the
  server enforces its refusal of a client (M-31, M-32).
- Each join and its result go to the console, and a client joins again
  after a time-out (M-33, M-34).

### Launcher and installation

- `AVP2.exe` and `PrimalHunt.exe` start the game directly.
  `AVP2Launcher.exe` and `PrimalHuntLauncher.exe` are the launchers
  (M-8).
- The launchers stay open while the game runs, so the Steam overlay and
  Steam Remote Play work (M-22).
- The launchers keep their options in `launcher.ini` beside the program,
  not in the registry (M-35). The scripts write nothing to the registry
  (M-38, M-39).

### Game

- The Corporate radar pulse of Primal Hunt is a circle from the centre of
  the radar (M-36).

### Bug fixes

- The retail bugs of the engine, the renderers, the game DLLs, the
  launchers and the libraries (M-B01..M-B131). Each one is an entry in
  [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md).
