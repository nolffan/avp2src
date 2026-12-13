#!/usr/bin/env bash
# A game directory's avp2cmds.txt, as a fresh build writes it:
#
#   build/avp2cmds.sh avp2 [retail|open]   AVP2/avp2cmds.txt: Aliens versus Predator 2
#   build/avp2cmds.sh ph [retail|open]     PrimalHunt/avp2cmds.txt: Primal Hunt
#
# Both retail launchers (AVP2.exe, PrimalHunt.exe) write the engine's
# command line to avp2cmds.txt and run "lithtech.exe -cmdfile avp2cmds.txt"
# (src/launcher/LauncherDlg.cpp, LaunchGame); linux-run-*.sh and
# build/playtest.sh start the engine the same way with this one. Later
# archives override earlier ones; custom/ holds the game DLLs built from
# source, and no archive after it holds one (the retail ones are zeroed:
# build/all.sh, step 1).
#
#   AvP2: its launcher's order -- AVP2.REZ, the sound and the campaigns'
#     archives, MULTI.REZ, AVP2DLL.REZ, AVP2L.REZ (the discs' 1.0 archives),
#     custom -- and then, where the 1.0.9.6 patch's "Update Command Line"
#     put its AVP2P1.REZ, avp2src.rez: the patch's data, committed in
#     assets/ (build/all.sh step 1b; assets/README.md). It holds what the
#     patch's AVP2DLL.REZ and AVP2L.REZ changed and AVP2P1.REZ added, less
#     the game DLLs; the patch removed no entry, so these archives give the
#     1.0.9.6 data. (The launcher also names avp2p.rez and avp2p2.rez,
#     which no release installs.)
#   Primal Hunt: AvP2's archives, from AvP2's directory beside it (the
#     retail launcher finds them by AvP2's InstallDir in the registry), then
#     Primal Hunt's own: MULTI.REZ, AVP2DLL.REZ, AVP2L.REZ, DIALOGUE.REZ,
#     its patch data (AVP2P.REZ, AVP2P1.REZ), its worlds and data
#     (AVP2X.REZ), custom. What the retail launcher does here lies in the
#     pages its protection wrapper keeps encrypted (docs/PLAN.md, package
#     8); its string pool has " -rez multi.rez", "dll.rez", "l.rez",
#     " -rez dialogue.rez", PatchRez, " -rez custom" in this order. The
#     order of Primal Hunt's own archives is the order of its dedicated
#     server (AVP2XServ.exe, ServerDlg.cpp's AddResources). The two must
#     agree: MULTI.REZ and AVP2P1.REZ (Primal Hunt's; AvP2's is in
#     avp2src.rez) both hold DM_Compound and
#     Over_Compound, in two versions, and a client that loads the other
#     version cannot join ("world version is different": docs/MODERN.md,
#     M-26).
#
# +DisableMovies skips the intro logos (RAD's Bink under Wine: as
# nolfsrc's) -- in the legacy builds ("retail", the default) only: the
# modern build's own Bink player ("open", its open middleware) plays them.
# The display is the harness's (linux-run-*.sh, playtest.sh).
set -e
MOVIES=" +DisableMovies 1"
[ "${2:-retail}" = open ] && MOVIES=""
case "${1:-}" in
avp2)
    printf -- '-rez AVP2.REZ -rez SOUNDS.REZ -rez ALIEN.REZ -rez MARINE.REZ -rez PREDATOR.REZ -rez MULTI.REZ -rez AVP2DLL.REZ -rez AVP2L.REZ -rez custom -rez avp2src.rez%s\r\n' "$MOVIES" ;;
ph)
    A='..\AVP2'
    printf -- '-rez %s\\AVP2.REZ -rez %s\\SOUNDS.REZ -rez %s\\ALIEN.REZ -rez %s\\MARINE.REZ -rez %s\\PREDATOR.REZ -rez %s\\MULTI.REZ -rez MULTI.REZ -rez AVP2DLL.REZ -rez AVP2L.REZ -rez DIALOGUE.REZ -rez AVP2P.REZ -rez AVP2P1.REZ -rez AVP2X.REZ -rez custom%s\r\n' \
        "$A" "$A" "$A" "$A" "$A" "$A" "$MOVIES" ;;
*)  echo "usage: build/avp2cmds.sh avp2|ph" >&2; exit 2 ;;
esac
