# The retail data we commit

This directory holds three sets of files: `rez/` and `game/`, the data of
AvP2's English 1.0.9.6 patch, and `art/`, the retail art that two of our
programs are compiled with. These files are retail data. They are
unchanged: `.gitattributes` keeps git from changing their bytes.

With these files, the repository holds this retail data, and no other:

- `assets/rez/` and `assets/game/` (below);
- `assets/art/` (below);
- the resources that `src/` already holds: Monolith's source release has
  the icons and bitmaps of `AVP2Serv.exe` and the cursors of `CRes.dll`;
  `src/AVP2/AVP2Up/res/` holds the icons and bitmaps of the Sierra
  updater's resource DLLs (`AVP2Up.dll`, `AVP2XUp.dll`), and
  `src/engine/ltmsg/ltmsg.rc` holds the engine's message strings
  (`docs/LICENSE_NOTES.md`);
- Monolith's prebuilt `lithshared` libraries in `progress/reference/`, for
  comparison only.

All other game data comes only from the player's own discs. The modern
build changes no retail data file, so there is no `assets/modern/`.

## rez/ and game/: the data of the 1.0.9.6 patch

These files are what the English 1.0.9.6 patch for *Aliens versus
Predator 2* adds to the game, other than code. The patch was released
free to the public: `avp2_en_096.exe`, 7,297,476 bytes, SHA-256
`8314c512fa7ee3b190f19c63e4cec7f0ad8092e34275b04658a762f3a3913398`. The
Primal Hunt disc has the same file, byte for byte, as
`Updates/avp2_en_096.exe` (the two copies were compared: thus their
cabinets and every file in them are the same). The release ships the
patch's data, so that the modern public archive installs AvP2 from its two
discs alone, with no Primal Hunt disc.

The patch installs ten files. This table gives each one, and what this
repository does with it:

| File (as installed) | Size | SHA-256 | Here |
|---|---|---|---|
| `AVP2DLL.REZ` | 5,284,080 | `62b7ad0659fbfb5832ad369174be8c9fa66d1acfd7941fb80f69b5d34e8f4c9d` | nothing: it replaces 1.0's whole, and its only entries that differ from 1.0's are the game DLLs `cshell.dll` and `object.lto`, built from source |
| `AVP2L.REZ` | 2,961,956 | `5d1963fee979c213f67bc4724e4dfdfa235d87fdadde326f9ae97ec6dcdffc79` | the ten attribute files that differ from 1.0's, in `rez/Attributes/`; its game DLLs `cres.dll` and `sres.dll` are built from source |
| `AVP2P1.REZ` | 4,659,497 | `3a5b8dafb7b6a39ff06fa661ab2dbc1255aca06b4e0a05f0b53db89f1376f6c1` | all its 13 entries (data only), in `rez/` |
| `readme1096.txt`, `changelog.txt` | | | in `game/` |
| `lithtech.exe`, `server.dll`, `d3d.ren` | | | none: the engine, built from source |
| `AVP2Serv.exe` | | | none: the dedicated server, built from source |
| `SierraUp.cfg` | | | none: the Sierra updater's settings (the game directory has no updater) |

The patch removes no entry of the 1.0 archives. Thus the discs' 1.0
archives, with `rez/` packed into one archive on top of them, give the
1.0.9.6 data. `rez/` holds the entries at their paths in the patch's
archives (their case too): 23 files, 6,514,924 bytes.

| File | Size | SHA-256 |
|---|---|---|
| `rez/Attributes/AnimationButes.txt` | 329,450 | `a6390e393f49316049a5c408e623c95861c738cc4a249e0a6d89cf63c4b46832` |
| `rez/Attributes/Attachments.txt` | 11,277 | `12c361a62ad407d926f77c19ae2adcbec4505902b8720c7de71712e0c8f30986` |
| `rez/Attributes/CharacterButes.txt` | 120,991 | `c856c79c0206c9eac69ed42d6ec748d6ad31c0db70850296c3b10938daccc467` |
| `rez/Attributes/FX.txt` | 618,923 | `76a268b20a04948507540fca8be00b282561e3d627fa029803a5f034959563d9` |
| `rez/Attributes/ModelButes.txt` | 258,359 | `953df02c4ba065e1a47a3c7ac4831174c49845d6bca16a0da1a391af2c73356f` |
| `rez/Attributes/PickupButes.txt` | 39,160 | `2d8a5ee2a7e84e205a32402e4b986ee805e8aaece0137c9c721815bda18e669b` |
| `rez/Attributes/SoundButes.txt` | 140,446 | `2421298b264476ec0432966724f79da5f76e18c133df73763deb7b73c5549c5d` |
| `rez/Attributes/SpawnButes.txt` | 34,802 | `bea40876ef9a5969dc4c7588f5b5c47eabd409dcd6139060bcd70ba802076d0d` |
| `rez/Attributes/VisionModeButes.txt` | 29,345 | `5898068c4936bc27fcf9b88c7a5bcec19da89d6d0e2c6998673081e418d9dfdd` |
| `rez/Attributes/Weapons.txt` | 274,569 | `9d563238231c3ec807aa3c91cedb9d74c4dc0b3ff470af4f570691196d564e65` |
| `rez/Models/Characters/MP/ExoSuit.abc` | 494,895 | `3ce93d5d201ded07addb611200f56419992f5aeed5eb18f7a408182ac30df936` |
| `rez/Models/Characters/MP/queen.abc` | 1,414,850 | `d7f2b04edb1b696a46b99eb4f477d0da7cef9740042ffa913229660f7324b402` |
| `rez/Models/Props/weld2.abc` | 7,348 | `b0ed8a06aa0f9b96928fbcfa5fc2fcf4452424c57e3c9ddf67861ee85f3a9433` |
| `rez/Models/Props/weld3.abc` | 5,620 | `c5c7455a0aa5516a2e2e52abf618a35db3b329f946514837b503b1f0805146c2` |
| `rez/Models/Weapons/Exosuit/eFlamer_pv.abc` | 66,056 | `bdb3288427a5e2499ff0f59d3dd66bc51bc9e12d8ca892af77696eaed40e101a` |
| `rez/Models/Weapons/Exosuit/eMinigun_pv.abc` | 188,572 | `96f24fc07258ba4f9ed6e74ac3d862509e2a031a0d68c66f7a7de2da4d1ff176` |
| `rez/Models/Weapons/Marine/mMinigun_pv.abc` | 85,687 | `414d45f3ecb95b1d87e4ea24e3681e37640825c719d1ae058a2807131ea11d66` |
| `rez/Skins/Props/turret2base.dtx` | 43,684 | `e17e877e5772a156dc3746ad245216831630f321b188970f57f18ce3e8fe17e6` |
| `rez/Sounds/Footsteps/Queen_Empress/gratemetal1a.wav` | 2,620 | `f45ad273eb760db72ec7729b303b3c91e1629206ed31acae62c085b4e3259fa7` |
| `rez/Sounds/Footsteps/Queen_Empress/gratemetal2a.wav` | 2,620 | `9e55515aa19e7091c38334e680328146e3e31b06a656af40b3e16871f4e01d0f` |
| `rez/Worlds/Multi/DM/DM_Compound.dat` | 1,114,458 | `d00ca84230fcf290e8a9d74234fff683cf80b6129acbd6ea011227037d1d95ac` |
| `rez/Worlds/Multi/Overrun/Over_Compound.dat` | 1,223,599 | `33030fb9b5cbc6e5dfc078d1fc5543980d6022660ecd319d6c980fca6ec01b8f` |
| `rez/Worlds/SinglePlayer/a7s1.txt` | 7,593 | `53f7f94a296f6ba534a7892a90fd978cd30f978eb4e7f6c76ab9245f43324243` |

`game/` holds the patch's readme (`readme1096.txt`) and change log
(`changelog.txt`), which the game directory has beside AvP2's readme:

| File | Size | SHA-256 |
|---|---|---|
| `game/changelog.txt` | 8,832 | `b514ec5f35177c1283879d236c1e0d985005ed4121a8f5b9cf9bc02ea9b2207b` |
| `game/readme1096.txt` | 9,352 | `eec8b9a1424be275ab1737cee7c18886da536a3b09c488b503881809913f8d91` |

The patch changes no setting and no profile: the `autoexec.cfg` and
`Profiles/Default.prf` that the game starts from come from the discs.

How the build uses them:

- `build/all.sh` step 1b packs `rez/` into the game directory's
  `AVP2/avp2src.rez` with lithtools' `lithrez` (`build/lithrez.sh`, from
  the `ext/lithtools` submodule). It gives every entry the fixed time
  1014756896 (the time of the patch's `AVP2P1.REZ`, February 26, 2002),
  keeps the names' case and numbers the entries as AvP2's LithRez 1.00
  did. Thus every build makes the same bytes (6,517,654). It copies
  `game/` into `AVP2/`. `MANIFEST.txt` gives these files the origin
  `asset`.
- The game loads `avp2src.rez` where the patch's setup put `AVP2P1.REZ`:
  last, after `custom/` (`build/avp2cmds.sh`; the registry value that the
  legacy launcher reads, `Update Command Line` `-rez avp2src.rez`, which
  `linux-run.sh`, `linux-server.sh` and `windows-install.bat` write; the
  modern launcher adds it itself, MODERN.md M-8; the dedicated server
  reads it from `customrez.txt`). `AVP2DLL.REZ` and `AVP2L.REZ` in the game
  directory are the 1.0 ones of the discs. Primal Hunt reads none of
  these: of AvP2's archives it reads only `AVP2.REZ`, `SOUNDS.REZ`, the
  three campaigns' and `MULTI.REZ`, which the patch does not change.
- A build without the retail games (`make NODISCS=1`, the CI build) makes
  the same `avp2src.rez`, and its public archive has it.

`build/assets.py check` compares each file of `rez/` with the entry of
the same path in the patch's archives (as `make retail` installs the
patched game in `out/retail/avp2-eu-1.0.9.6/`), makes sure that every data
entry that the patch changes or adds is in `rez/` and that the patch
removes no entry, and compares each file of `game/` with the patch's file.
`build/all.sh` (step 1b) and `make art-check` run it.

The retail install (`make retail`) still installs the patched game from
the three discs: its game DLLs, engine, launcher and dedicated server are
the reference that `make progress` compares our binaries with. The game
directory takes nothing from it.

## art/

About 12 MB:

| Directory | What | Compiled into |
|---|---|---|
| `art/launcher/avp2/` | the art of the AvP2 launcher: its two icons (`launcher.ico`, `launcher2.ico`), its cursor (`launcher.cur`), its bitmaps (the background and the buttons, `launcher_*.bmp`), its sounds (`launcher_WAVE_*.bin`) and its animation (`launcher_AVI_221.bin`) | `AVP2.exe`, and the modern build's `AVP2Launcher.exe` |
| `art/launcher/ph/` | the same files of the Primal Hunt launcher | `PrimalHunt.exe`, and the modern build's `PrimalHuntLauncher.exe` |
| `art/avp2xserv/` | the splash bitmap of the Primal Hunt dedicated server (`splash.bmp`) | `AVP2XServ.exe` |

The source of each set is a retail binary: `AVP2.exe` (AvP2 1.0.9.6),
`PrimalHunt.exe` and `AVP2XServ.exe` (Primal Hunt 1.0.2.2). Monolith's
source release does not have this art: `src/launcher/launcher.rc` and
`src/AVP2/AVP2Serv/ServerApp.rc` (with `PRIMAL_HUNT`) include it from
their `res\` directories. It is committed so that every build compiles
complete binaries, also a build without the discs (`NODISCS=1`, the CI
build). Thus the binaries in the public archives are complete, and the
same as in a build with the discs.

- Every build copies the files into the directories that the resource
  scripts include from (`build/build.mk`: `src/launcher/<dir>/res/`,
  `src/AVP2/AVP2Serv/PrimalHunt/res/`).
- `make art` writes them again from the retail binaries (`build/art.py
  write`, with `ext/tools/rsrc2rc.py`).
- `make art-check`, and every build with the retail games, compares them
  with the retail binaries, and fails if they are different.

Do not edit these files.
