# avp2src

*Aliens versus Predator 2* (Monolith, 2001) and its expansion *Primal
Hunt* (Third Law, 2002), built from source.

<p align="center">
  <img src="screenshots/00-avp2-main-menu.jpg" alt="The main menu of Aliens versus Predator 2" width="49%">
  <img src="screenshots/01-avp2-space-ship.jpg" alt="The opening of the Marine campaign: the USS Verloc approaches the orbit of LV-1201" width="49%">
  <img src="screenshots/02-avp2-marine.jpg" alt="The Marine campaign: marines outside a building in a canyon at night" width="49%">
  <img src="screenshots/03-avp2-predator.jpg" alt="The Predator campaign, seen through a vision mode of the Predator" width="49%">
  <img src="screenshots/04-avp2ph-alien.jpg" alt="Primal Hunt: aliens in a hive" width="49%">
  <img src="screenshots/05-avp2ph-alien.jpg" alt="Primal Hunt: aliens in a facility, seen through the alien vision" width="49%">
  <img src="screenshots/06-avp2ph-corp1.jpg" alt="Primal Hunt, the Corporate campaign: a flamethrower and a soldier in a dark corridor" width="49%">
  <img src="screenshots/07-avp2ph-corp2.jpg" alt="Primal Hunt, the Corporate campaign: aliens attack soldiers through flamethrower fire" width="49%">
</p>

<p align="center"><sub>The modern build at 3840x2160: Aliens versus Predator 2 (top) and Primal Hunt (bottom). The menus keep 4:3, and the game uses the full widescreen.</sub></p>

> [!WARNING]
> **Work in progress.** The reconstruction is not complete. Not all the
> functions compile to the retail bytes yet (see
> [`progress/README.md`](progress/README.md)). Work continues to add and
> test the features of the modern build. But the games are playable: AvP2
> and Primal Hunt both start and play on these builds. Expect bugs.

The last release of the game is Primal Hunt 1.0.2.2. Its engine, renderer
and server are the newest. Its game code continues the game code of AvP2
1.0.9.6, which is the last AvP2 patch. Primal Hunt plays only its own
campaigns. Thus the game has two parts:

- The Primal Hunt engine, launcher, dedicated server and game DLLs.
- The AvP2 1.0.9.6 game DLLs, launcher and dedicated server. These play
  the AvP2 campaigns.

Monolith released the AvP2 game code, at 1.0.9.6, in 2002. The release
has these parts:

- the client and server game DLLs,
- their resource DLLs,
- the dedicated server,
- the engine SDK headers,
- the `lithshared` libraries.

Monolith did not release the engine. Nobody released the Primal Hunt code.
AvP2 uses LithTech "Talon", which is the engine generation of *No One Lives
Forever* (2000). Thus the engine here starts from the reconstruction of the
NOLF engine in [nolfsrc](https://github.com/nolffan/nolfsrc). It is changed,
function by function, until it agrees with the Primal Hunt binaries. The
Primal Hunt game DLLs start from the 1.0.9.6 source of Monolith. They are
changed until they agree with the Third Law binaries. As for my other recomp. projects:

- **legacy**: Primal Hunt (Europe) 1.0.2.2 and Aliens versus Predator 2
  (Europe) 1.0.9.6. The source compiles back to the retail binaries byte
  for byte, as far as possible. The build uses the compilers that Monolith
  and Third Law used. These are Visual C++ 6.0, in the revision that the
  Rich header of each binary names, under Wine.
- **modern**: the same source, with fixes and new features (`AVP2SRC_MODERN`).

When the source compiles back to the retail bytes, it also compiles the
bugs of the retail game. The fixes for these bugs are behind
`AVP2SRC_MODERN`, in the modern build only. Thus the legacy build continues
to agree with the retail game.

## Play

To install and play a release, see [`docs/INSTALL.md`](docs/INSTALL.md).
It tells you what to download, which discs you need, and how to install,
start, upgrade and check the games on Linux, the Steam Deck, Windows and
a Mac. [`docs/MODERN.md`](docs/MODERN.md) gives the changes of the modern
build.

## Progress

The table in [`progress/README.md`](progress/README.md) shows how much of
each binary compiles to exactly the bytes of the retail game. That file
also tells how the score is calculated.

## Building

### Requirements

You must have Docker.

You must also have the submodules. To get them, do this command:

```sh
git submodule update --init
```

The submodules are:

- `ext/toolchains/`: the compilers.
- `ext/tools/`: the reconstruction tools.
- `ext/lithtools/`: the LithTech tools. The build uses its `lithrez` to
  pack the data of the 1.0.9.6 patch (`assets/rez/`) into `avp2src.rez`.
- `ext/openmiles/` and `ext/ffmpeg/`: the open-source audio and video
  libraries. Only the modern build uses them.

You must also have your own images of the three discs: the two discs of
Aliens versus Predator 2 and the disc of Primal Hunt. All three must be
from the European release, or all three from the USA release. The build
takes the data of the games from them. This repository does not
supply them. Put the three images in `isos/` at the root of the checkout,
or set `AVP2SRC_ISOS=<directory>` (make gives that directory to the
container, read-only). The directory must hold the files, not symbolic
links to files outside it: the container cannot follow those. A hard link
is good, and it uses no more disk: `ln <image> isos/`. An image can be:

- a `.iso`, with 2048-byte sectors (your own copy, for example);
- a raw `.bin`, with 2352-byte sectors, with or without its `.cue`;
- a `.zip` that holds one `.bin` or `.iso` (the build reads it in place).

For example, the redump dumps of the discs are good images. These are
the two sets:

- Europe: `Aliens Versus Predator 2 (Europe) (Disc 1)` (redump ID 35861),
  `Aliens Versus Predator 2 (Europe) (Disc 2)` (redump ID 35862) and
  `Aliens Versus Predator 2 - Primal Hunt (Europe)` (redump ID 35760).
- USA: `Aliens Versus Predator 2 (USA) (Disc 1)` (redump ID 12832),
  `Aliens Versus Predator 2 (USA, Asia) (Disc 2)` (redump ID 12831) and
  `Aliens Versus Predator 2 - Primal Hunt (USA)` (redump ID 21538), or the
  Gold Edition's Primal Hunt disc, `Aliens Versus Predator 2 - Primal Hunt
  (USA) (Alt)` (redump ID 62701).

You cannot mix the discs of the two sets. If all six images are
available, the build uses the European set. Any correct copy of the discs
is good: the build does not check the image as a whole. It finds each disc
by its volume label and size, and it checks each file that it installs.
The two sets install the same files, but for three texts: the AvP2
`EULA.txt` and `readme.txt`, and the Primal Hunt `license.txt`. Each set
installs its own texts.

The Gold Edition has the two USA AvP2 discs. Its Primal Hunt disc is the
redump dump `Aliens Versus Predator 2 - Primal Hunt (USA) (Alt)` (redump
ID 62701). This image is different from the USA image only in two bytes
of the volume descriptor, and every file on it is the same. `make retail`
and the install scripts of the public archives accept it as the USA
Primal Hunt disc.

`make retail` (each build does it first) installs three releases from the
images into `out/retail/` one time, as their setups and the patch do
(`build/discs.py`): AvP2 1.0 (`avp2-eu-1.0`, from the two AvP2 discs),
AvP2 with its 1.0.9.6 patch (`avp2-eu-1.0.9.6`: the patch is on the Primal
Hunt disc), and Primal Hunt (`avp2-ph-eu`). The files that two releases
share are hard links, so the second release uses almost no disk. The game
directory takes the AvP2 1.0 files. The data of the 1.0.9.6 patch is in
this repository (`assets/rez/`, `assets/game/`: the patch was released
free to the public; `assets/README.md`), and the build packs it into
`AVP2/avp2src.rez`. The patched install is the reference of the checks
(`make progress` compares our binaries with its binaries, and the build
compares `assets/` with its archives). `build/retail-files.txt` is the list of the installed
files: for each file, its size, its SHA-256, and where it is on which
disc. It holds no game data. Without the images, `make` stops with a
message that tells you what to supply.

### Commands

```sh
make            # build both games into out/avp2-legacy-release/
make test       # start each game under Xvfb and Wine (results in out/play/test/)
make progress   # compare the build with the retail binaries
make help       # show all the commands
```

There are three more builds:

- `make debug`: the legacy build with symbols and `AVP2SRC_DEBUG` logs.
  The output is in `out/avp2-legacy-debug/`.
- `make modern`: the modern build, with `AVP2SRC_MODERN`. The output is in
  `out/avp2-modern-release/`. [`docs/MODERN.md`](docs/MODERN.md) gives
  the changes.
- `make modern-debug`: the modern build with symbols and logs. The output
  is in `out/avp2-modern-debug/`.

These three builds use a copy of the source tree in `out/build-<variant>/`
(`build/variant.sh`). `make progress` does not compare them with the
retail binaries.

### The build without the retail games

`make NODISCS=1` (also with `debug`, `modern` or `modern-debug`) builds
without the disc images. The CI does this
(`.github/workflows/ci.yml`). It compiles all the binaries, the same as a
build with the discs: the retail art that the launchers and the Primal
Hunt dedicated server use is in `assets/art/` (`assets/README.md`). It
copies no game data, and no Bink, Smacker or Miles. Its game directory is
`out/<name>-nodiscs/`, with the file `NOT-PLAYABLE.txt`. You cannot play
this directory: the run scripts and `make test` refuse it. Its public
archive, `out/<name>-public.tar.gz`, is the same as the public archive of
a build with the discs, and you can install it from your discs. It has no
private archive.

`make progress-ci` checks a build against `progress/hashes/`, without the
retail games (`progress/README.md`). `make ci` does the two steps of the CI
for the legacy build: `make NODISCS=1`, then `make progress-ci`.

### The game directory

Each build makes one game directory. The game directory has two
directories, the same as the retail setups make:

- `AVP2/`: Aliens versus Predator 2 1.0.9.6. It has its own engine,
  because the Primal Hunt engine cannot run the AvP2 game DLLs. It also
  has its launcher, the dedicated server `AVP2Serv.exe`, the game DLLs
  in `custom/`, and `avp2src.rez`, the data of the 1.0.9.6 patch. The
  archives of the discs (1.0) load first, and `avp2src.rez` loads last.
- `PrimalHunt/`: Primal Hunt 1.0.2.2. It has its engine, its launcher,
  the dedicated server `AVP2XServ.exe`, and the game DLLs in `custom/`.
  It uses the AvP2 archives in `../AVP2/`.

This project builds all the binaries. The file `MANIFEST.txt` in each
directory gives the source of each file. Only these files come from the
retail games:

- The `.rez` archives of the discs (AvP2's are those of 1.0). The build
  sets the retail game DLLs in them to zero.
- The movies.
- The other data files: `console.PCX`, `childmodel.map` and, for Primal
  Hunt, `FontData.fnt`.
- The readme files, the default `autoexec.cfg` and the default profile.
- Bink, Smacker and Miles, in the legacy builds only. There is no source
  for them. The modern builds use open-source replacements. `build/ext.sh`
  builds the replacements from `ext/`.

The launcher starts each game with this command:
`lithtech.exe -cmdfile avp2cmds.txt`. The file `avp2cmds.txt` gives the
archives and the game DLLs (`build/avp2cmds.sh`).

### The archives

Each build also makes two archives of its game directory
(`build/package.sh`):

- `out/<name>-private.tar.gz`: with the retail data. Use it on your own
  computers only.
- `out/<name>-public.tar.gz`: without the retail data. You can give it to
  other persons.

Players: [`docs/INSTALL.md`](docs/INSTALL.md) tells how to install and
play a release archive. The text below is for developers.

The public archive has install scripts (`build/mkinstall.py`). The scripts
copy the data from the player's own disc images. They accept a `.iso`
file, or a raw `.bin`/`.cue` file, or a `.zip` file that holds one. The
data of the 1.0.9.6 patch is in the archive (`AVP2/avp2src.rez`), so no
script reads the patch. They make sure that each file they write is
correct.

- The legacy archives need the three discs: the two AvP2 discs and the
  Primal Hunt disc, all three European or all three USA (the USA Primal
  Hunt disc or the Gold Edition's).
- The modern archives need only the two AvP2 discs, both European or both
  USA. The Primal Hunt disc is optional: with it (of either set, or the
  Gold Edition's), the scripts also install Primal Hunt. Without it, the
  scripts install AvP2 only, and the Primal Hunt programs and scripts say
  that Primal Hunt is not installed. To add Primal Hunt later, do the
  install script again with the image of its disc. A Primal Hunt disc of
  the other set is safe: Primal Hunt's files come from its disc only, and
  the AvP2 archives that it uses are the same in the two sets.

`build/mkinstall.py` needs no disc image and no retail game:
`build/retail-files.txt` and `build/retail-ranges.txt` give where each file
is on the discs. The archive ships all our files (the binaries, the
scripts, `MANIFEST.txt`) at their real paths.

Each install script has three modes:

- With no option, it does the full installation from the disc images. It
  copies the retail files out of the images, then it does `--prepare` and
  `--verify`.
- `--prepare` prepares the retail files that are in the game directory.
  It writes zeros over the retail game DLLs inside the `.rez` archives
  (`AVP2DLL.REZ`: `CShell.dll`, `Object.lto`; `AVP2L.REZ`: `CRes.dll`,
  `SRes.dll`; the same in `PrimalHunt/`). It reads the directory of each
  archive, and finds these entries by name. Thus, it works on the archives
  of each edition. It makes the live settings (`autoexec.cfg`,
  `Profiles/Default.prf`) from the shipped settings, if they are not
  there. A prepared file does not change.
- `--verify` checks each retail file against `RETAIL.sha256` (and
  `RETAIL-PrimalHunt.sha256`), and shows each file as `OK`, `MISSING` or
  `DIFFERENT`. Its exit status is 0 only if each file is `OK`. It needs no
  disc image. It also accepts the 1.0.9.6 patch's `AVP2DLL.REZ` and
  `AVP2L.REZ`, prepared, and shows them as "`OK` (the 1.0.9.6 patch's
  version)" (`INSTALL_ACCEPTED` in `build/retail.py`). The game works the
  same with them: `--prepare` zeroes the same game DLLs in them, and
  `avp2src.rez` replaces the rest of their data. The full installation
  keeps them too.

Thus, a player who has no redump images can copy the retail files from an
installed game, and then do `--prepare` and `--verify` ("Manual install"
in [`docs/INSTALL.md`](docs/INSTALL.md)). An installed AvP2 1.0, or AvP2
with the 1.0.9.6 patch, is a good source, and so is an installed Primal
Hunt 1.0.2.2. The result is the same, byte for byte, as the result of the
full installation (from AvP2 with the patch, but for the two archives of
the patch, which `--verify` accepts).

The archive has three checksum files, in the standard `sha256sum` format:

- `SHA256SUMS` lists our files: the files of the archive. `sha256sum -c
  SHA256SUMS` passes immediately after unpacking.
- `RETAIL.sha256` lists the retail files that the player gives, after
  `--prepare`, with their paths in the game directory. It lists the 1.0
  files of the discs only: `sha256sum -c` shows the 1.0.9.6 patch's two
  archives as `FAILED`, and `--verify` accepts them. In the modern
  archives, the files of Primal Hunt are in `RETAIL-PrimalHunt.sha256`,
  because Primal Hunt is optional. In the legacy archives, `RETAIL.sha256`
  lists the files of the two games, because their scripts need the three
  discs.
- The lists do not include the settings that the games write again, or the
  texts that no program reads (`AVP2/EULA.txt`, `AVP2/readme.txt`,
  `PrimalHunt/license.txt`, `PrimalHunt/readme.txt`), or Primal Hunt's font
  cache, `PrimalHunt/FontData.fnt`, which the game writes again
  (`INSTALL_UNCHECKED` in `build/retail.py`). The texts are different on the
  European and USA discs. Thus, one list is correct for each edition.

`build/mkinstall.py` checks `build/retail-ranges.txt` (the fixed ranges of
the zeroed DLLs) against the directories of the archives: the entries
that `--prepare` finds must be at these ranges, and the retail archive in
`out/retail/`, zeroed by its directory, must have the SHA-256 of the
list. It also writes the table of retail files in `docs/INSTALL.md` from
the same data as `RETAIL.sha256`, and stops if the table is different
(`--write-doc` writes it again).

To install on Linux, do this command:

```sh
avp2-modern-release/linux-install.sh avp2-1.zip avp2-2.zip ph.zip
```

(The modern archive installs AvP2 alone without `ph.zip`.)

To install on a Mac (for CrossOver), do this command:

```sh
avp2-modern-release/mac-install.command avp2-1.zip avp2-2.zip ph.zip
```

To install on Windows, drop the images onto `windows-install.bat`. In the
legacy build, this script also writes the registry values that the retail
setups wrote (the retail launchers need them). In the modern build it
writes nothing to the registry.

If you do not give the images, the scripts look for them in the game
directory and in the directory above it. You can do the scripts again.

To upgrade, unpack the new release over your installed game. Use the same
build (legacy or modern) as the installed game. Each archive holds one
directory with the name of its release, so put the files that are in that
directory into the directory of the installed game. On Linux:

```sh
tar xzf avp2src-<release>.tar.gz --strip-components=1 -C /path/to/installed/game
```

On Windows or a Mac, unpack the archive, then copy the files in its
directory into the folder of the installed game, and replace the files that
are there. Do not run the install script with the disc images again: the
release replaces all of our files, and the files from your discs stay.
Your saved games (`Save`), your profiles and your settings stay too. Then
do the install script with `--verify` to check the files from the discs.
(An installation of a release before `avp2src.rez` has the patch's
`AVP2DLL.REZ` and `AVP2L.REZ`, prepared. They stay: the game works the
same with them, and `--verify` shows them as "`OK` (the 1.0.9.6 patch's
version)". `AVP2/AVP2P1.REZ` is then not used, and you can delete it.)

### Starting the games

Both archives have scripts that start the games (`build/game-scripts/`).

On Linux, use `linux-run-avp2.sh` or `linux-run-ph.sh`. Each script starts
the game under Wine, in its own Wine prefix (`~/.wine-avp2`). The prefix
has the registry values that the retail setups wrote. These are the
options:

- `--launcher`: start the launcher, not the game.
- `--fullscreen`: use full screen.
- `--windowed`: use a window.
- `--borderless`: use a window with no border, at the desktop resolution.
  Only the modern build has this mode.
- `--res WxH`: use this resolution, for example `--res 1280x720`.
- `--help`: show the options.

If you do not give a window option, the game uses the settings from the
last time.

On Windows, use `windows-run.bat avp2` or `windows-run.bat ph`. You can
also use the launchers:

- In the legacy build, the launchers are `AVP2\AVP2.exe` and
  `PrimalHunt\PrimalHunt.exe`.
- In the modern build, the launchers are `AVP2\AVP2Launcher.exe` and
  `PrimalHunt\PrimalHuntLauncher.exe`. `AVP2.exe` and `PrimalHunt.exe`
  start the game directly.

The modern build draws with `d3d9.ren`, our Direct3D 9 renderer. Our
DirectX 7 renderer (the retail renderer's code) is beside it as
`d3d7.ren`. To use `d3d7.ren`, select it in the Display dialog of the
launcher, or put `"RenderDll" "d3d7.ren"` and `"CardDesc" "display"` into
`autoexec.cfg`. The game keeps this choice. A config of an older build
that names `d3d.ren` changes to `d3d9.ren` one time
(`src/modern/render/README.md`). This is not yet confirmed on Windows or
under Proton.

### A dedicated server

Each game has a dedicated server: `AVP2\AVP2Serv.exe` (AvP2) and
`PrimalHunt\AVP2XServ.exe` (Primal Hunt). A dedicated server has no
player of its own. Players join it from the Multiplayer menu, on the
Internet list or on the LAN list. Each server reads its settings from a
configuration, `ServerData\<name>.txt` in its game directory. The Host
menu of the game saves these files.

On Linux, use `linux-server-avp2.sh` or `linux-server-ph.sh`
(`build/game-scripts/linux-server.sh`, docs/MODERN.md M-26). Each script
starts the server under Wine. These are the options:

- `--config <name>`: use `ServerData/<name>.txt`. The default name is
  `server`. If the file does not exist, the script writes it with default
  settings: deathmatch, 8 players, UDP port 27888, and a random
  server-control password (the script shows it). In the legacy build, the
  server of this file is LAN only. A legacy server that is not LAN only
  crashes (docs/RETAIL_BUGS.md).
- `--wizard`: show the dialog of the server. It lists the configurations
  in `ServerData/`. Select one to start the server.
- `--headless`: run without a display, under `xvfb-run` (install the
  `xvfb` package). This is the default when `$DISPLAY` is not set. The
  server then uses its own Wine prefix: `~/.wine-avp2-server-AVP2` or
  `~/.wine-avp2-server-PrimalHunt`. If a server stopped by force (Ctrl+C),
  the script clears its prefix before the next start.
- `--help`: show the options.

The script gives all other arguments to the server: `-port <n>`,
`-name <text>`, and in the modern build `-MasterServer <host>`. For
example:

```sh
./linux-server-avp2.sh -name "My server"
```

On Windows, start the server with a configuration, for example
`AVP2\AVP2Serv.exe -config server`. Without `-config`, it shows its
dialog. `AVP2XServ.exe` finds the archives of AvP2 through the registry
values of AvP2. `windows-install.bat` writes them, when you run it as an
administrator.

The server uses UDP port 27888 (or the `PortID` of the configuration, or
`-port`). Let this port through the firewall of the server computer.
Players on your LAN need nothing more. For the Internet list, also
forward this UDP port on your router to the server computer. The server
sends its address to the master server. Each player then asks the server
for its details and joins it on this port. Only the modern build has an
Internet list (M-17). The master servers of the legacy build do not
exist now.

## Credits

This project uses the work of others:

- **Monolith Productions**, for *Aliens versus Predator 2* and the LithTech
  engine. Monolith and **Fox Interactive** released the AvP2 game source
  code (v1.0.9.6, 2002). `src/AVP2/` and `src/LT2/` are this source code.
  Monolith also released the *No One Lives Forever 2* source code. The
  launchers and much of `src/lithshared/` come from it
  ([`docs/LICENSE_NOTES.md`](docs/LICENSE_NOTES.md)).
- **Third Law Interactive**, for *Primal Hunt*, and **Sierra**, its
  publisher.
- **OpenMiles** (<https://github.com/maci0/openmiles>), the open
  reimplementation of the Miles Sound System. The modern build uses it in
  place of Miles. Also the miniaudio and TinySoundFont libraries, which
  OpenMiles includes in its source.
- **FFmpeg** (<https://ffmpeg.org>). The Bink player of the modern build
  uses FFmpeg. Also **zlib**, and **Capstone**. The tools use Capstone to
  read the retail machine code.
- **Wine** and **Proton**, which run the game on Linux and on the Steam
  Deck. Also **OpenSpy** (<https://openspy.net>). Its master server
  replaces the GameSpy master server for the Internet games of the modern
  build.
- **redump**, for the verified dumps of the discs. The disc images are
  named here by their redump names.
