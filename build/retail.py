# The retail game's layout, for ext/tools/retailextract.py (it reads this file
# from build/; see its header): Aliens versus Predator 2: Primal Hunt
# (Europe), version 1.0.2.2, as build/discs.py installs it from your own disc
# images (out/retail/avp2-ph-eu, build/retail.sh). Primal Hunt (Third Law, June 2002) is the last release
# of the game: it "includes all of the changes made in Aliens Versus
# Predator 2 patches up to version 1.0.9.6" (its readme), and its engine,
# renderer, server and game DLLs are the newest there are. No later patch
# is known. Its European and USA releases are the same files; the Italian
# one differs only in its language archive, launcher and dedicated server.
#
# Primal Hunt installs beside AvP2, never over it, and plays only its own
# campaigns: AvP2's are AvP2's game DLLs' (build/retail_avp2.py, read with
# RETAIL_LAYOUT=build/retail_avp2.py).

# Its own archives. The launcher builds the rez stack in code, from these
# and from AvP2's install (AvP2's InstallDir in the registry: AVP2.REZ,
# SOUNDS.REZ, ALIEN/MARINE/PREDATOR.REZ, by PrimalHunt.exe's strings), with
# a "PatchRez" registry value and "custom"; the order is the launcher's to
# show (docs/PLAN.md, package 7). phunrez.bat unpacks AVP2.REZ, SOUNDS.REZ,
# AVP2L.REZ, AVP2DLL.REZ and AVP2X.REZ, in that order.
REZ = ["AVP2P.REZ", "AVP2DLL.REZ", "AVP2L.REZ", "MULTI.REZ", "DIALOGUE.REZ",
       "AVP2X.REZ", "AVP2P1.REZ"]

DATA_DIRS = ["ServerData"]
RETAIL_COPIES = [("autoexec.cfg", "autoexec.cfg.retail"), ("Profiles/Default.prf", "Default.prf.retail")]

# THIRD-PARTY RUNTIME: Bink and Smacker (the movies) and Miles (mss32.dll
# and its MP3 decoder), which the engine imports or loads: licensed
# middleware with no source. Every binary of Monolith's and Third Law's
# links the C runtime statically: setup installs no Microsoft runtime DLL.
# The Sierra updater the launcher can run (SierraUp.exe, SierraPt.dll, its
# language DLLs) is left out: its servers are long gone, and nothing needs
# it to play.
THIRD_PARTY_NAMES = {"binkw32.dll", "smackw32.dll", "mss32.dll", "mp3dec.asi", "mp3dec.as6"}

# The engine's binaries, ours to build: the engine, its server, the
# Direct3D renderer, the message strings and the CD-audio music driver
# (cdaudio.dll, CRedMgr: lithshared's redmgr.h).
BUILT_ENGINE = ["lithtech.exe", "server.dll", "d3d.ren", "ltmsg.dll", "cdaudio.dll"]

# The retail images the checks compare against: the engine; the launcher,
# PrimalHunt.exe, with NOLF's launcher DLL Launch.dll (AvP2's, the same
# file) and AVP2XUp.dll (the Sierra updater's resources); the dedicated
# server AVP2XServ.exe; and Primal Hunt's game DLLs out of AVP2DLL.REZ and
# AVP2L.REZ, under names apart from AvP2's (build/retail_avp2.py).
REFERENCE = BUILT_ENGINE + ["PrimalHunt.exe", "Launch.dll", "AVP2XUp.dll", "AVP2XServ.exe"]
REFERENCE_GAME = [("cshell.dll", "PHCShell.dll", "AVP2DLL.REZ"),
                  ("object.lto", "PHObject.lto", "AVP2DLL.REZ"),
                  ("cres.dll", "PHCRes.dll", "AVP2L.REZ"),
                  ("sres.dll", "PHSRes.dll", "AVP2L.REZ")]

OPEN_RUNTIME = [
    ("binkw32.dll", "src/modern/binkw32 + ext/ffmpeg: our Bink player"),
    ("mss32.dll", "ext/openmiles: OpenMiles"),
    ("d3d9.ren", "src/modern/render: our Direct3D 9 renderer"),
]

# --- the public archive's install scripts (build/mkinstall.py) -------------
# A game directory holds both games, each in a directory of its own as the
# retail setups install them (build/all.sh): AVP2/, Aliens versus Predator 2
# (Europe) 1.0 with the data of the English 1.0.9.6 patch (avp2src.rez,
# from assets/), and PrimalHunt/, Primal Hunt (Europe). Their retail data is
# copied out of the player's own disc images -- the two discs of AvP2 (its
# InstallShield 6 cabinets span both: data1.cab, data2.cab on disc 1,
# data3.cab on disc 2; the campaigns' archives lie on disc 1 as they are)
# and Primal Hunt's one disc -- by build/game-scripts/linux-install.sh,
# windows-install.ps1 and mac-install.command with the list
# build/mkinstall.py writes. The patch's data ships in the archive, so no
# script reads the patch. Where each file is on which disc is
# build/retail-files.txt (build/discs.py, which installs the retail games
# for the build from the same discs): the European discs first, the USA
# ones as a second set (with the USA Primal Hunt disc or the Gold
# Edition's). The two sets give the same files, but for three texts
# (AvP2's EULA.txt and readme.txt, Primal Hunt's license.txt): each disc
# gives its own. The legacy build's scripts need all three discs of one
# set. The modern build's need the two AvP2 discs of one set, and install
# Primal Hunt too if its disc (of either set) is given: Primal Hunt's files
# come from its disc alone, and AvP2's archives that it plays on are the
# same in both sets (INSTALL_OPTIONAL).
# Each game's directory in the game directory, its release (its directory
# in out/retail/ and in build/retail-files.txt) and its layout.
INSTALL_GAMES = [
    {"dir": "AVP2", "release": "avp2-eu-1.0", "layout": "build/retail_avp2.py"},
    {"dir": "PrimalHunt", "release": "avp2-ph-eu", "layout": "build/retail.py"},
]
# The games the modern build's scripts install only if their disc is given
INSTALL_OPTIONAL = ["PrimalHunt"]
# The retail files the scripts copy that no program reads: the texts of the
# discs. Their contents change with the edition (the Europe and USA discs
# have different EULA.txt, readme.txt and license.txt), thus RETAIL.sha256
# does not list them, and one list fits all editions. A file with variants
# (build/retail-files.txt's A lines) must be one of them.
#
# PrimalHunt/FontData.fnt is not a text, but it is a cache: the font manager
# keeps the character offsets of each bitmap font in it, and writes the file
# again when it measures a font (lithbitmapfont.cpp). The modern build uses
# a new version of the file (LTF_OFFSETS_VERSION 1.02), so the game replaces
# the disc's file at its first start, and the retail game can also change it.
# The game makes the file again if it is not there, thus the scripts copy
# it, but they do not check it.
INSTALL_UNCHECKED = ["AVP2/EULA.txt", "AVP2/readme.txt",
                     "PrimalHunt/license.txt", "PrimalHunt/readme.txt",
                     "PrimalHunt/FontData.fnt"]
# Other versions of a prepared file that the scripts accept: --verify shows
# such a file as OK, with the note, and the install with the disc images
# keeps it. RETAIL.sha256 does not list them: it lists only the files that
# the scripts write. Each is <game path>: [(release, retail path, prepared
# size, prepared SHA-256, note)]. build/mkinstall.py checks each against
# build/retail-files.txt (the release's file has that size) and, if the
# retail game is in out/retail/, zeroes the release's file by its directory
# (the entries of the P line) and compares the SHA-256.
#
# AvP2's 1.0.9.6 patch replaced AVP2DLL.REZ and AVP2L.REZ. The game
# directory takes the 1.0 archives of the discs, and the patch's data from
# avp2src.rez, last in the rez stack. The patch's two archives, prepared,
# work the same: --prepare zeroes the same four game DLLs in them, and
# avp2src.rez replaces the rest of their data. Installs made by releases
# before avp2src.rez have them (their installers copied the patch's
# archives), and so does a manual install from an installed AvP2 with the
# patch. Thus the scripts accept them, and such an install verifies OK
# without the discs.
INSTALL_ACCEPTED = {
    "AVP2/AVP2DLL.REZ": [("avp2-eu-1.0.9.6", "AVP2DLL.REZ", 5284080,
                          "48e221495acb95e0ce4de32774693caf87b27db9e43e5d6709cc686d9f36f58d",
                          "the 1.0.9.6 patch's version")],
    "AVP2/AVP2L.REZ": [("avp2-eu-1.0.9.6", "AVP2L.REZ", 2961956,
                        "b75f5e69cbb26691c72341cc5cbc3c0082bab18f63980005c2946bb0223ec6c6",
                        "the 1.0.9.6 patch's version")],
}
INSTALL_TAG = "AVP2"
INSTALL_BAT_HEADER = r"""@echo off
rem windows-install.bat -- install the game data from your AvP2 and Primal Hunt discs.
rem
rem   Drop the images of your discs onto this file -- or put them in this
rem   folder or the one above it and double-click it.
rem   @DISCS@
rem   AvP2's 1.0.9.6 patch is in this folder already (AVP2\avp2src.rez).
rem   An image is a plain .iso, a raw .bin (or its .cue), or a .zip that
rem   holds the .bin; a .bin or .zip is first converted to a temporary .iso
rem   in this folder (up to 0.6 GB a disc, removed at the end).
rem
rem   windows-install.bat --prepare   prepares the retail files that you
rem                                   copied here yourself: zeros over the
rem                                   retail game DLLs in the .rez archives
rem   windows-install.bat --verify    checks the retail files here against
rem                                   RETAIL.sha256 (and
rem                                   RETAIL-PrimalHunt.sha256); the
rem                                   1.0.9.6 patch's AVP2DLL.REZ and
rem                                   AVP2L.REZ, prepared, are OK too
rem
rem It checks each image's SHA-256, copies the games' data out of them into
rem this folder's AVP2 and PrimalHunt folders and checks every file it
rem writes. Then it does what --prepare and --verify do. Nothing is
rem installed or run from them. In the legacy build it then registers both
rem games as their setups did (the registry values the retail launchers
rem read: each game's folder, the patch's archive). The modern build writes
rem nothing to the registry: its programs need nothing there.
setlocal
set "AVP2SRC_SELF=%~f0"
set "AVP2SRC_PS1=%TEMP%\avp2-install-%RANDOM%%RANDOM%.ps1"
set "AVP2SRC_MODE=install"
if /i "%~1"=="--prepare" set "AVP2SRC_MODE=prepare"
if /i "%~1"=="--verify" set "AVP2SRC_MODE=verify"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$t=[IO.File]::ReadAllText($env:AVP2SRC_SELF); $m='#'+'__AVP2_PS__'; $a=$t.IndexOf($m); $b=$t.IndexOf($m,$a+1); [IO.File]::WriteAllText($env:AVP2SRC_PS1,$t.Substring($a,$b-$a))"
if errorlevel 1 goto failed
if not "%AVP2SRC_MODE%"=="install" goto mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%AVP2SRC_PS1%" "%~f0" %*
goto ran
:mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%AVP2SRC_PS1%" "%~f0"
:ran
set "AVP2SRC_RC=%errorlevel%"
del "%AVP2SRC_PS1%" 2>nul
pause
exit /b %AVP2SRC_RC%
:failed
echo Could not start PowerShell.
pause
exit /b 1"""

# Microsoft's DirectMusic in the modern build's game directory, with the
# manifest that points lithtech.exe's COM at it (src/modern/directmusic/).
DIRECTMUSIC_MANIFESTS = [("src/modern/directmusic/lithtech.exe.manifest", "lithtech.exe.manifest")]
