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

## Build

You need Docker, the submodules (`git submodule update --init`) and your
own images of the three discs, in `isos/`.

```sh
make            # build both games into out/avp2-legacy-release/
make test       # start each game under Xvfb and Wine (results in out/play/test/)
make progress   # compare the build with the retail binaries
make modern     # the modern build, in out/avp2-modern-release/
make help       # show all the commands
```

[`docs/BUILDING.md`](docs/BUILDING.md) gives the details: the discs, the
variant builds, the build without the discs, the game directory, the
archives, how to start the games, and the dedicated servers.

## Contributing

The remaining work is functions that are written but not yet
byte-identical, and functions not written yet. `ext/tools/guides/` tells
the method, from how to read the retail machine code to the compiler
quirks that decide the last bytes. `make progress` (after `make`) shows
where the work is. It also stops a change that breaks a function that
matched before. The CI has no retail games. It builds without them and
checks the build against the hashes that `make progress-update` records
(`make ci`; see [`progress/README.md`](progress/README.md) and
[`docs/BUILDING.md`](docs/BUILDING.md), "The build without the retail
games"). It cannot find new matches. Thus, run `make progress-update`
with your disc images before you send a change.

The retail bugs that you find go in
[`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md). Their fixes go in the
modern build, behind `AVP2SRC_MODERN`, with an id in
[`docs/MODERN.md`](docs/MODERN.md).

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
  Deck. Also **333networks** (<https://333networks.com>). Its master server
  replaces the GameSpy master server for the Internet games of the modern
  build.
- **redump**, for the verified dumps of the discs. The disc images are
  named here by their redump names.
