# Installing and playing

This guide is for players. It tells you how to go from a release download
to a game that runs. To build the games from source, see the "Building"
section of [`README.md`](../README.md#building).

Each release holds two games:

- `AVP2/`: *Aliens versus Predator 2* 1.0.9.6. This directory plays the
  AvP2 campaigns.
- `PrimalHunt/`: *Aliens versus Predator 2: Primal Hunt* 1.0.2.2. This
  directory plays the Primal Hunt campaigns. It uses the AvP2 archives in
  `../AVP2/`. Thus, keep the two directories together. Primal Hunt is
  optional: without its disc, the installer installs AvP2 only.

## What to download

Each release has these archives. Their names contain the version of the
release (for example, `v0.1.0-alpha`):

| Archive | What it is |
|---|---|
| `avp2src-<version>.tar.gz` | **This is the one you want.** The two games, built from source. This is the modern build, with its fixes and new features ([`MODERN.md`](MODERN.md)). |
| `avp2src-debug-<version>.tar.gz` | The same build, with symbols and more logs. Use it when you report a bug. |

Each archive unpacks to a directory with the name of the archive
(`avp2src-debug-<version>/` for the debug archive).

To try changes before the next release, use the nightly build. It is the
pre-release `nightly` on the Releases page of the project on GitHub. It is
the latest `master`. Each change that goes into `master` builds it again,
if the builds pass. Its archives have the name of the commit that they
come from: `avp2src-nightly-<commit>.tar.gz` and
`avp2src-debug-nightly-<commit>.tar.gz` (`<commit>` is the first seven
digits of the commit hash). The nightly build had no tests other than the
builds. Thus, expect some new bugs. In a bug report, tell us that you use
a nightly build, and give the commit. You install it as you install a
release.

The legacy build is the games as they were in 2001 and 2002, with their
bugs. We keep it for the archive. The releases do not include it. To get
it, build it (README.md, "Building"). Each CI run on GitHub Actions also
keeps the public archive of each build as an artifact, for some time. The
installer of a legacy archive needs all three discs (the two AvP2 discs
and the Primal Hunt disc). This guide is for the modern build.

**No game data from the discs is included.** Each archive has an
installer for each platform. The installer copies the data of the games from your own disc
images, and it checks each file that it writes. If you do not have the
images that the installer expects, you can copy the files from an
installed game (see [Manual install](#manual-install)). The installer reads the
images. It does not run a program from them. The programs built from
source contain the retail art of the launchers and of the Primal Hunt
dedicated server, as the retail programs do. The archive also contains the
data of the last AvP2 patch, 1.0.9.6, which was released free to the
public (`AVP2/avp2src.rez`, see [The versions](#the-versions)).

**Each release is the full game, not a patch.** For a first
installation, unpack the archive into a new, empty directory. Then run the
installer.

**To upgrade, unpack the new release over your installed game.** Use the
same build (legacy or modern) as the installed game. Each archive holds
one directory with the name of its release. Put the files that are in
that directory into the directory of the installed game. On Linux, do
this command:

```sh
tar xzf avp2src-<version>.tar.gz --strip-components=1 -C /path/to/installed/game
```

On Windows or a Mac, unpack the archive. Then copy the files in its
directory into the folder of the installed game, and replace the files
that are there. Do not run the installer with your disc images again. The
release replaces all of our files, and the files from your discs stay.
Your saved games (`Save/`), your profiles (`Profiles/`) and your settings
also stay. Then check the files from your discs with the `--verify`
option of the installer (see
[Checking the installation](#checking-the-installation)):

```sh
./linux-install.sh --verify          # Linux
./mac-install.command --verify       # Mac, in Terminal
windows-install.bat --verify         # Windows, in a command prompt
```

An installation of a release before the data of the 1.0.9.6 patch was in
the archive has the patch's `AVP2DLL.REZ`, `AVP2L.REZ` and `AVP2P1.REZ`,
from the Primal Hunt disc. The new release uses the files of the AvP2
discs (1.0), and loads the data of the patch from `AVP2/avp2src.rez`. But
the prepared `AVP2DLL.REZ` and `AVP2L.REZ` of the patch also stay
correct: the game works the same with them. Thus, keep them. `--verify`
accepts them, and shows them as `OK (the 1.0.9.6 patch's version)`. You
need not run the installer with your disc images again. (If you do, it
keeps these two files.) You can delete `AVP2/AVP2P1.REZ`, which the game
does not use now.

## What you need

- **Your images of the two AvP2 discs**: the two discs of *Aliens versus
  Predator 2*. Both must be from the European release, or both from the
  USA release.
- **If you have it, your image of the Primal Hunt disc** (optional): the
  disc of *Primal Hunt*, from the European release, from the USA
  release, or from the Gold Edition. It can be from a different release
  than the AvP2 discs. Without it, the installer installs AvP2 only. You
  can run the installer again later with this image to add Primal Hunt.

  These are the images that the installer expects (the redump dumps of the
  discs):

  | Disc | Europe | USA |
  |---|---|---|
  | AvP2, disc 1 | `Aliens Versus Predator 2 (Europe) (Disc 1)`, redump ID 35861 | `Aliens Versus Predator 2 (USA) (Disc 1)`, redump ID 12832 |
  | AvP2, disc 2 | `Aliens Versus Predator 2 (Europe) (Disc 2)`, redump ID 35862 | `Aliens Versus Predator 2 (USA, Asia) (Disc 2)`, redump ID 12831 |
  | Primal Hunt (optional) | `Aliens Versus Predator 2 - Primal Hunt (Europe)`, redump ID 35760 | `Aliens Versus Predator 2 - Primal Hunt (USA)`, redump ID 21538 |
  | Primal Hunt (optional), Gold Edition | | `Aliens Versus Predator 2 - Primal Hunt (USA) (Alt)`, redump ID 62701 |

  An image can be:

  - a plain `.iso` (2048-byte sectors);
  - a raw `.bin` (2352-byte sectors), or its `.cue`;
  - a `.zip` that holds the `.bin`.

  The installer first converts a `.bin` or a `.zip` to a temporary `.iso`
  in the game directory. This needs up to 0.6 GB of free space for each
  disc. The installer removes the temporary file at the end.

  The installer identifies each image by its size and its SHA-256. Thus,
  it accepts only these seven images. For other regions and other copies
  of the discs, see [Manual install](#manual-install).

- **On Linux:** Wine with 32-bit support, or Proton (Steam). The installer
  needs `bash`, `python3`, `sha256sum`, `stat` and `sed`. A Steam Deck has
  all of them. (`--prepare` needs `python3`, and `--verify` needs
  `sha256sum`.)
- **On Windows:** nothing more. The games are 32-bit Windows programs.
  The installer uses the PowerShell that each Windows 10 and 11 has.
- **On a Mac:** CrossOver, or a different Wine for macOS, to run the
  games. The installer needs nothing more. It is a Perl script, and each
  Mac has Perl.

### The versions

- The two AvP2 discs hold the first release of AvP2 (1.0).
- The last official AvP2 patch, 1.0.9.6, was released free to the public.
  The archive contains its data (`AVP2/avp2src.rez`, and its
  `readme1096.txt` and `changelog.txt`), and the programs built from
  source are those of 1.0.9.6. Thus, you need no patch, and AvP2 is
  1.0.9.6 also without the Primal Hunt disc. (The Primal Hunt disc has
  the same patch, `Updates/avp2_en_096.exe`. The installer does not use
  it.)
- The Primal Hunt disc holds Primal Hunt 1.0.2.2. This is the last
  release of Primal Hunt. We know of no later patch.

The two releases (Europe and USA) give the same games. Only three texts
are different: the AvP2 `EULA.txt` and `readme.txt`, and the Primal Hunt
`license.txt`. The installer copies the texts of your discs. No program
reads these texts. Thus, `RETAIL.sha256` does not list them, and
`--verify` does not check them.

### The Gold Edition

redump lists the two USA AvP2 discs above for the original USA release
and for the Gold Edition. The Primal Hunt disc of the Gold Edition is a
different dump: `Aliens Versus Predator 2 - Primal Hunt (USA) (Alt)`
(redump ID 62701). Its image has the same size as the USA image. Only two
bytes are different, in the volume descriptor of the disc. The files on
the disc are the same. The installer accepts this image, and it installs
the same files as from the USA Primal Hunt disc.

## Linux

1. Unpack the archive:

   ```sh
   tar xzf avp2src-v0.1.0-alpha.tar.gz    # the version that you downloaded
   cd avp2src-v0.1.0-alpha
   ```

2. Install the data of the games from your disc images, in any order:

   ```sh
   ./linux-install.sh /path/to/avp2-disc1.zip /path/to/avp2-disc2.zip /path/to/primalhunt.zip
   ```

   Without the Primal Hunt image, the installer installs AvP2 only, and it
   tells you that Primal Hunt is not installed.

   If you do not give the images, the installer looks for them in the game
   directory and in the directory above it. You can run it again. It
   checks the files that are already in place and keeps them. At the end,
   it prepares the files (`--prepare`) and checks them (`--verify`). It
   shows each file as `OK`, and then "all the retail files are correct".

3. Play:

   ```sh
   ./linux-run-avp2.sh     # Aliens versus Predator 2
   ./linux-run-ph.sh       # Primal Hunt (if it is installed)
   ```

   Each script starts its game immediately, with your saved settings. The
   game uses its own Wine prefix, `~/.wine-avp2`. The script makes it on
   the first start. Thus, your own prefix does not change. To use a
   different prefix, set `WINEPREFIX`. The scripts write nothing to the
   registry in the modern build.

The two scripts have these options:

- `--launcher`: start the launcher (`AVP2Launcher.exe` or
  `PrimalHuntLauncher.exe`), not the game. Its Display and Advanced pages
  set the renderer, the resolution and the options of the engine.
- `--fullscreen`: use full screen.
- `--windowed`: use a window with a title bar.
- `--borderless`: use a window with no border, at the resolution of the
  desktop.
- `--res WxH`: use this resolution, for example `--res 1280x720`.
- `--help`: show the options.

The window options apply to this start and to the next starts. If you do
not give a window option, the game starts as you left it. The first start
uses a borderless window at the resolution of the desktop. The script
gives all other arguments to the engine. For example,
`./linux-run-avp2.sh +DisableSound 1` starts the game with no sound.

Sound needs the audio of Wine on your computer (`winecfg`, Audio tab). The
music needs nothing more: each game directory has its own DirectMusic.

## Steam Deck and Proton

1. In Desktop Mode, unpack the archive and run `linux-install.sh`, as
   above.
2. In Steam, use Games > Add a Non-Steam Game. Select `AVP2/AVP2.exe` in
   the game directory. For Primal Hunt, add `PrimalHunt/PrimalHunt.exe`
   too.
3. In the Properties of each shortcut, go to Compatibility and force a
   Proton version.

`AVP2.exe` and `PrimalHunt.exe` start the game immediately. If you add a
launcher (`AVP2Launcher.exe`, `PrimalHuntLauncher.exe`) instead, it stays
open while the game runs. Thus, the Steam overlay and Steam Remote Play
continue to work. The controller works as an Xbox pad (see
[Controller](#controller)). You need no winetricks or Protontricks.

The Proton support had less testing than Wine on Linux. Please report how
it works.

## Windows

1. Unpack the archive into a new, empty folder (7-Zip and the Explorer of
   Windows 11 both open `.tar.gz`). To upgrade, copy the files of its
   folder over the installed game, and do not do step 2 (see
   [What to download](#what-to-download)).
2. Drop the disc images (the two AvP2 discs, and the Primal Hunt disc if
   you have it) onto `windows-install.bat`. Or put them into the game
   folder (or the folder above it) and double-click it.
3. Play:
   - `AVP2\AVP2.exe` starts Aliens versus Predator 2 immediately.
   - `PrimalHunt\PrimalHunt.exe` starts Primal Hunt immediately.
   - `AVP2\AVP2Launcher.exe` and `PrimalHunt\PrimalHuntLauncher.exe` are
     the launchers. Use them to change the settings of the launcher, or
     click Launch.

`windows-run.bat` also starts a game: `windows-run.bat avp2` or
`windows-run.bat ph`. It has the window options of the Linux scripts
(`--fullscreen`, `--windowed`, `--borderless`, `--res WxH`), and it gives
all other arguments to the engine.

`windows-install.bat` writes nothing to the registry: the programs of the
modern build need nothing there. (The installer of a legacy archive writes
the registry values that the retail setups wrote, because the retail
launchers need them.)

Windows had less testing than Linux. The programs are not signed. Thus,
SmartScreen can show a warning before the first start. If you find a
problem, please report it.

## Mac (CrossOver)

The games are Windows programs. On a Mac, they run in CrossOver (or in a
different Wine). You install their data in macOS, with
`mac-install.command`.

1. Unpack the archive into a folder of its own: double-click it in
   Finder.
2. Put the disc images (the two AvP2 discs, and the Primal Hunt disc if
   you have it) into the game folder. Then double-click
   `mac-install.command`. It runs in a Terminal window, and it tells you
   when it is done.

   macOS can refuse to open the script, because you downloaded it and it
   is not signed. If this occurs, allow it in System Settings > Privacy &
   Security ("Open Anyway"). Or run it in Terminal. In Terminal, it can
   also take the images from a different folder:

   ```sh
   cd ~/Downloads/avp2src-v0.1.0-alpha    # the game folder
   ./mac-install.command /path/to/disc1.zip /path/to/disc2.zip /path/to/primalhunt.zip
   ```

3. In CrossOver, make a new bottle (Windows 10). Use Run Command in the
   bottle, go to the game folder, and run `AVP2/AVP2.exe` or
   `PrimalHunt/PrimalHunt.exe`. "Save command as a launcher" keeps the
   command for the next time. The game starts immediately. To open a
   launcher, run `AVP2Launcher.exe` or `PrimalHuntLauncher.exe` in the
   same bottle.

The games, their movies and their music need nothing installed in the
bottle. We did not test the games in CrossOver yet. Please report how it
works.

## Manual install

Use the manual install if you cannot use the installer with disc images.
For example:

- You have a different edition of the games (not the European or the USA
  discs above).
- You have the games installed already, from discs or from a different
  source, but you do not have the disc images.
- You have only an installed AvP2 with the 1.0.9.6 patch.
- You have a different dump of the discs, which the installer does not
  identify.

In the manual install, you copy the retail files from an installed game
into the game directory yourself. Then the installer prepares them
(`--prepare`) and checks them (`--verify`). The installer with the redump
disc images is the supported automatic procedure. The manual install gives
the same game.

These installed games are good sources:

- AvP2: an installation of *Aliens versus Predator 2* 1.0 (without a
  patch), or of AvP2 with the 1.0.9.6 patch. The patch changes only two
  of the files that you copy, `AVP2DLL.REZ` and `AVP2L.REZ`. `--verify`
  accepts the files of the patch, after `--prepare`, and shows them as
  `OK (the 1.0.9.6 patch's version)`. You do not need the other files of
  the patch (for example `AVP2P1.REZ` and its programs): the archive has
  the data of the patch (`AVP2/avp2src.rez`) and our own programs.
- Primal Hunt: an installation of *Primal Hunt* 1.0.2.2.

1. Unpack the archive into a new, empty directory, as for the usual
   installation.
2. Copy each file of the tables below from your installed game into the
   game directory. The first column gives the path in the directory of the
   installed game. The second column gives the path in the game directory.
   Copy the files. Do not use links: `--prepare` changes two archives.
   - AvP2: copy the files of an installation of *Aliens versus Predator 2*
     1.0, or of AvP2 with the 1.0.9.6 patch.
   - Primal Hunt (optional): copy the files of an installation of *Primal
     Hunt* 1.0.2.2.

   The texts (`EULA.txt`, `readme.txt`, `license.txt`) are optional. No
   program reads them, and `--verify` does not check them. Primal Hunt's
   `FontData.fnt` is also optional: it is a font cache, and the game makes
   it again.
3. Prepare the files. This writes zeros over the retail game DLLs inside
   `AVP2DLL.REZ` and `AVP2L.REZ` (the game uses the DLLs built from
   source), and it makes `autoexec.cfg` and `Profiles/Default.prf` from
   the shipped settings. It finds the DLLs by name in the directory of each
   archive. A file that is prepared already does not change. Thus, you can
   do this step again.

   ```sh
   ./linux-install.sh --prepare          # Linux
   ./mac-install.command --prepare       # Mac, in Terminal
   windows-install.bat --prepare         # Windows, in a command prompt
   ```

4. Check the files:

   ```sh
   ./linux-install.sh --verify           # Linux
   ./mac-install.command --verify        # Mac, in Terminal
   windows-install.bat --verify          # Windows, in a command prompt
   ```

   `--verify` shows each file as `OK`, `MISSING` or `DIFFERENT`, and then
   a summary. If each file is `OK`, the installation is complete. Play as
   in the sections above.

If `--verify` shows `MISSING`, copy that file (step 2), and do steps 3 and
4 again. If `--verify` shows `DIFFERENT` after `--prepare`, the file is
not the file that this release expects. Your edition is not supported
(for example, a translated edition). Use the installer with the redump
images ([What you need](#what-you-need)).

The files of AvP2, from the directory of the installed AvP2 (1.0, or with
the 1.0.9.6 patch):

<!-- retail-files AVP2 -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `ALIEN.REZ` | `AVP2/ALIEN.REZ` |  |
| `autoexec.cfg` | `AVP2/autoexec.cfg.retail` | `--prepare` makes `AVP2/autoexec.cfg` from it |
| `AVP2.REZ` | `AVP2/AVP2.REZ` |  |
| `AVP2DLL.REZ` | `AVP2/AVP2DLL.REZ` | `--prepare` zeroes `CShell.dll`, `Object.lto`; the 1.0.9.6 patch's version is good too |
| `AVP2L.REZ` | `AVP2/AVP2L.REZ` | `--prepare` zeroes `CRes.dll`, `SRes.dll`; the 1.0.9.6 patch's version is good too |
| `childmodel.map` | `AVP2/childmodel.map` |  |
| `console.PCX` | `AVP2/console.PCX` |  |
| `Profiles/Default.prf` | `AVP2/Default.prf.retail` | `--prepare` makes `AVP2/Profiles/Default.prf` from it |
| `EULA.txt` | `AVP2/EULA.txt` | a text: not checked |
| `MARINE.REZ` | `AVP2/MARINE.REZ` |  |
| `Movies/foxlogo.bik` | `AVP2/Movies/foxlogo.bik` |  |
| `Movies/lithlogo.bik` | `AVP2/Movies/lithlogo.bik` |  |
| `Movies/ltlogo.bik` | `AVP2/Movies/ltlogo.bik` |  |
| `Movies/sierralogo.bik` | `AVP2/Movies/sierralogo.bik` |  |
| `MULTI.REZ` | `AVP2/MULTI.REZ` |  |
| `PREDATOR.REZ` | `AVP2/PREDATOR.REZ` |  |
| `readme.txt` | `AVP2/readme.txt` | a text: not checked |
| `SOUNDS.REZ` | `AVP2/SOUNDS.REZ` |  |
<!-- end retail-files AVP2 -->

The files of Primal Hunt (optional), from the directory of the installed
Primal Hunt:

<!-- retail-files PrimalHunt -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `autoexec.cfg` | `PrimalHunt/autoexec.cfg.retail` | `--prepare` makes `PrimalHunt/autoexec.cfg` from it |
| `AVP2DLL.REZ` | `PrimalHunt/AVP2DLL.REZ` | `--prepare` zeroes `CSHELL.dll`, `OBJECT.lto` |
| `AVP2L.REZ` | `PrimalHunt/AVP2L.REZ` | `--prepare` zeroes `CRES.dll`, `SRES.dll` |
| `AVP2P.REZ` | `PrimalHunt/AVP2P.REZ` |  |
| `AVP2P1.REZ` | `PrimalHunt/AVP2P1.REZ` |  |
| `AVP2X.REZ` | `PrimalHunt/AVP2X.REZ` |  |
| `childmodel.map` | `PrimalHunt/childmodel.map` |  |
| `console.PCX` | `PrimalHunt/console.PCX` |  |
| `Profiles/Default.prf` | `PrimalHunt/Default.prf.retail` | `--prepare` makes `PrimalHunt/Profiles/Default.prf` from it |
| `DIALOGUE.REZ` | `PrimalHunt/DIALOGUE.REZ` |  |
| `FontData.fnt` | `PrimalHunt/FontData.fnt` | a cache that the game writes again: not checked |
| `license.txt` | `PrimalHunt/license.txt` | a text: not checked |
| `MULTI.REZ` | `PrimalHunt/MULTI.REZ` |  |
| `readme.txt` | `PrimalHunt/readme.txt` | a text: not checked |
| `ServerData/default.txt` | `PrimalHunt/ServerData/default.txt` |  |
<!-- end retail-files PrimalHunt -->

The installer of a legacy archive also needs the retail middleware (the
modern build replaces it with open-source programs), and it needs Primal
Hunt:

<!-- retail-files legacy -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `binkw32.dll` | `AVP2/binkw32.dll` |  |
| `MP3DEC.AS6` | `AVP2/MP3DEC.AS6` |  |
| `MP3DEC.ASI` | `AVP2/MP3DEC.ASI` |  |
| `mss32.dll` | `AVP2/mss32.dll` |  |
| `Smackw32.dll` | `AVP2/Smackw32.dll` |  |
| `binkw32.dll` | `PrimalHunt/binkw32.dll` |  |
| `MP3DEC.AS6` | `PrimalHunt/MP3DEC.AS6` |  |
| `MP3DEC.ASI` | `PrimalHunt/MP3DEC.ASI` |  |
| `mss32.dll` | `PrimalHunt/mss32.dll` |  |
| `Smackw32.dll` | `PrimalHunt/Smackw32.dll` |  |
<!-- end retail-files legacy -->

`build/mkinstall.py` makes these tables from the same data as
`RETAIL.sha256`. Each build of the public archive compares them with this
file, and stops if they are different. To write them again, do
`python3 build/mkinstall.py <game directory> <output directory>
--write-doc`.

## Checking the installation

In the game directory, run the installer with `--verify` (see
[Manual install](#manual-install), step 4). It checks each retail file
against `RETAIL.sha256`, and the Primal Hunt files against
`RETAIL-PrimalHunt.sha256` if Primal Hunt is installed. It also accepts
the 1.0.9.6 patch's `AVP2DLL.REZ` and `AVP2L.REZ`, after `--prepare`, and
shows them as `OK (the 1.0.9.6 patch's version)`.

You can also do the check with the usual tools. These files have the
standard `sha256sum` format:

```sh
sha256sum -c SHA256SUMS                  # our files: the files of the archive
sha256sum -c RETAIL.sha256               # the files from your discs: AvP2
sha256sum -c RETAIL-PrimalHunt.sha256    # the files from your discs: Primal Hunt
```

On a Mac, use `shasum -a 256 -c` in place of `sha256sum -c`.

- `SHA256SUMS` lists each file of the archive (our files). It passes
  immediately after you unpack the archive.
- `RETAIL.sha256` lists the files from your discs that AvP2 needs, after
  `--prepare`. `RETAIL-PrimalHunt.sha256` lists the files of Primal Hunt.
  `RETAIL.sha256` lists only the files of the AvP2 discs (1.0). Thus,
  `sha256sum -c RETAIL.sha256` shows the 1.0.9.6 patch's `AVP2DLL.REZ` and
  `AVP2L.REZ` as `FAILED`. `--verify` accepts them (see
  [Manual install](#manual-install)).
  (In the legacy archive, `RETAIL.sha256` lists the files of the two
  games, because its installer needs the three discs.)
- The lists do not include the settings that the games write again
  (`AVP2/autoexec.cfg`, `PrimalHunt/autoexec.cfg` and the profiles in
  `Profiles/`), the texts (`EULA.txt`, `readme.txt`, `license.txt`), or
  `PrimalHunt/FontData.fnt`. Primal Hunt keeps the measurements of its
  fonts in that file, and it writes the file again when it measures a
  font (at its first start in the modern build). Thus, the lists are
  correct for each edition, and for a game that you played.

If Primal Hunt is not installed, `linux-run-ph.sh`, `windows-run.bat ph`,
`PrimalHunt.exe`, `PrimalHuntLauncher.exe` and `linux-server-ph.sh` tell
you that Primal Hunt is not installed.

## First start

- **Screen.** The first start uses a borderless window at the resolution
  of the desktop. Set the resolution and the window mode in Options,
  Graphics. "Window mode" can be full screen, a window, or a borderless
  window. The game starts as you left it. Wide screens are supported. The
  menus keep 4:3, and the game uses the full screen.
- **Field of view.** Options, Graphics, "Field of view" sets the
  horizontal field of view at 4:3, from 75 to 120 degrees (the default is
  90, the retail value). A wide screen makes the view wider.
- **Cinematics.** Options, Graphics, "Cinematics" has two choices:
  Widescreen and 4:3. With 4:3, the cinematics stay at 4:3 on a wide
  screen, with black at the sides.
- **Frame rate.** The default limit is 240 frames a second. Options,
  Graphics, "Frame rate limit" gives 60, 120, 144, 240 or None. The limit
  applies to single player and multiplayer. The speed of the game and of
  the animations does not change with the frame rate.
- **Menus and HUD.** Options, Graphics, "Menu size" and "HUD size" set
  their size.
- **Mouse.** The game reads the mouse through raw input. Options,
  Controls, Mouse, "Legacy mouse look" gives the retail mouse look. "Vertical sensitivity"
  sets the vertical speed.
- **Loading.** After a single-player level loads, the game shows "Press
  any key to continue." Press a key, the left mouse button or a
  controller button to start.

## The renderer

The default renderer is `d3d9.ren`, our Direct3D 9 renderer. It gives up
to 16x anisotropic filtering and up to 8x antialiasing: Options,
Graphics, Custom Performance, General, "Texture filtering" and
"Antialiasing".

`d3d7.ren` is the old renderer: the code of the retail DirectX 7
renderer, built from source. It has no antialiasing. Use it if you see
problems with `d3d9.ren`. To select it, do one of these steps:

- In the Display dialog of the launcher (`AVP2Launcher.exe`,
  `PrimalHuntLauncher.exe`, or `./linux-run-avp2.sh --launcher`), select
  `d3d7.ren`.
- Put these two lines into the `autoexec.cfg` of the game (`AVP2/` or
  `PrimalHunt/`):

  ```
  "RenderDll" "d3d7.ren"
  "CardDesc" "display"
  ```

The game keeps this choice. For one start only, give the arguments
`+RenderDll d3d7.ren +CardDesc display`, for example
`./linux-run-avp2.sh +RenderDll d3d7.ren +CardDesc display`.

An `autoexec.cfg` of an older build that names `d3d.ren` changes to
`d3d9.ren` one time. After that, the renderer that you select stays.

Under Proton, the Steam overlay works with `d3d9.ren` at all frame rates.
With `d3d7.ren` in full screen, the overlay shows only with `VSync 1`
(type it in the console, or put `"VSync" "1"` into `autoexec.cfg`). Then
the frame rate cannot go above the refresh rate of the display.

We tested `d3d9.ren` under Wine on Linux. It is not yet confirmed on
Windows or under Proton.

## Controller

An Xbox pad (XInput) works in the menus and in the game. Steam Input
also gives this type of pad for the controls of the Steam Deck and for
most other pads. The game reads the first connected pad.

- In the game, the left stick moves and the right stick looks. The right
  trigger fires, and the left trigger does the alternative fire.
- A jumps. Click the left stick to run, and the right stick to center the
  view. Back shows the objectives or the scores. Up on the d-pad selects
  the next vision mode.
- Each species has its own bindings for the other buttons. For example,
  the Marine has B Duck, X Activate, Y Reload, and the bumpers for the
  next and the previous weapon.
- Start opens the menu. A skips a cinematic or a line of dialogue, and it
  continues after a death in single player.
- In the menus, use the d-pad or the left stick to move. A selects. B and
  Start go back. The right bumper is Tab.
- Options, Controls, Controller (the Joystick page of the retail game)
  sets the look speed, the inverted look and the dead zones. Customize
  Controls binds the buttons as keys (for example, "Pad A Button").

[`MODERN.md`](MODERN.md) (M-7) gives all the default bindings.

## Console and cheats

The retail games have no console that a player can open. The modern build
adds one, in single player only. Press the key to the left of `1`, or
Shift+Esc, to open it. The game pauses while it is open. Customize
Controls has the control "Console", which you can bind to a different
key.

- `Help` lists the commands.
- `Cheats` lists the cheat codes and what each code does.
- `GetPos` shows your position, and `SetPos x y z` moves you there.

## Where things are

Each game directory (`AVP2/` and `PrimalHunt/`) has these files:

| File | What it is |
|---|---|
| `autoexec.cfg` | Your settings. The game writes it again when it exits. Delete it to start again from the defaults (`autoexec.cfg.retail`). |
| `Profiles/` | The player profiles, with the key bindings and the controller bindings for each species. |
| `Save/` | The saved games. |
| `custom/` | The game DLLs, built from source. The engine loads them after the retail archives. |
| `launcher.ini` | The settings of the launcher. The retail launchers kept them in the Windows registry. |
| `ServerData/` | The configurations of the dedicated server. The Host menu of the game saves them. |
| `server-console.log` | The console of the dedicated server, in the modern build. |
| `MANIFEST.txt` | The origin of each file: built from source, from your discs, or from an open-source project. |

## Multiplayer

GameSpy and WON closed their servers. The Internet list of the modern
build uses the OpenSpy master server (`master.openspy.net`). The modern
build needs no CD key. The console variable `MasterServer` names a
different master server (`none` gives no Internet list).

The modern build and the retail games cannot play together. Our game
DLLs are not the retail files. Thus, a server disconnects a client of the
other type with "Some game resources differ from the server".

## A dedicated server

Each game has a dedicated server: `AVP2\AVP2Serv.exe` (AvP2) and
`PrimalHunt\AVP2XServ.exe` (Primal Hunt). A dedicated server has no
player of its own. Players join it from the Multiplayer menu, on the
Internet list or on the LAN list.

On Linux, use `./linux-server-avp2.sh` or `./linux-server-ph.sh`. On
Windows, start the server with a configuration, for example
`AVP2\AVP2Serv.exe -config server`. The server uses UDP port 27888. Let
this port through the firewall. For the Internet list, also forward this
UDP port on your router to the server computer.

The section "A dedicated server" of [`README.md`](../README.md#a-dedicated-server)
gives the options of the scripts, the configurations and the ports.

## Reporting problems

The games are 32-bit Windows programs. We test them on Linux with Wine.
Windows and the Mac had less testing. Please report problems on the
issues page of the project on GitHub. Tell us the release (or the nightly
commit), the platform and the renderer.
