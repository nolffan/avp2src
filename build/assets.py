#!/usr/bin/env python3
"""Check assets/rez/ and assets/game/ against AvP2's retail 1.0.9.6 patch.

  build/assets.py check <retaildir>

assets/ holds the data of AvP2's English 1.0.9.6 patch, which the release
ships (assets/README.md): assets/rez/ is what the patch's archives give on
top of the discs' 1.0 archives, less the game DLLs, and assets/game/ the
patch's loose files that the game directory has. <retaildir> is
out/retail/ (build/retail.sh): avp2-eu-1.0 (the two discs) and
avp2-eu-1.0.9.6 (the same with the patch, from the Primal Hunt disc). The
check fails unless

  * each file of assets/rez/ is, byte for byte, the entry of the same path
    in the patch's archives: in AVP2P1.REZ, which the patch adds, or in
    AVP2DLL.REZ or AVP2L.REZ, which it replaces whole, where that entry is
    not the same as in the 1.0 archive of that name;
  * every such entry that is not a PE file (the game DLLs, which we build)
    is in assets/rez/;
  * no entry of the 1.0 archives is gone from the patch's (the patch
    removes nothing, so a .rez on top of the 1.0 archives gives 1.0.9.6);
  * each file of assets/game/ is the retail file of the same name, and one
    that build/retail-files.txt says the patch installs.

build/all.sh runs it before it packs avp2src.rez (step 1b), when it has the
retail games; `make art-check` runs it too.
"""
import os
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "build"))
sys.path.insert(0, os.path.join(REPO, "ext", "tools"))
import discs  # noqa: E402
from rezextract import Rez  # noqa: E402

BASE = "avp2-eu-1.0"
UPDATE = "avp2-eu-1.0.9.6"
# The patch's archives: those it replaces whole, and the one it adds
REPLACED = ["AVP2DLL.REZ", "AVP2L.REZ"]
ADDED = ["AVP2P1.REZ"]
ASSETS_REZ = os.path.join(REPO, "assets", "rez")
ASSETS_GAME = os.path.join(REPO, "assets", "game")


def files_of(top):
    out = {}
    for root, _dirs, names in os.walk(top):
        for fn in names:
            full = os.path.join(root, fn)
            out[os.path.relpath(full, top).replace(os.sep, "/")] = full
    return out


def entries(path):
    """{lower-case path: (path, bytes)} of a .rez."""
    rez = Rez(path)
    out = {}
    for ename, pos, size in list(rez.walk()):
        rez.f.seek(pos)
        out[ename.lower()] = (ename, rez.f.read(size))
    rez.f.close()
    return out


def check(retaildir):
    lst = discs.List()
    bad = []
    wanted = {}                            # lower-case path -> (archive, path, bytes)
    for name in REPLACED + ADDED:
        new = entries(os.path.join(retaildir, UPDATE, name))
        old = entries(os.path.join(retaildir, BASE, name)) if name in REPLACED else {}
        for k in sorted(set(old) - set(new)):
            bad.append(f"{UPDATE}/{name}: no {old[k][0]}, which 1.0 has (a .rez cannot remove it)")
        for k, (ename, data) in new.items():
            if k in old and old[k][1] == data:
                continue
            if data[:2] == b"MZ":
                continue                   # a game DLL: built from source
            if k in wanted:
                bad.append(f"{ename}: in two of the patch's archives")
            wanted[k] = (name, ename, data)
    have = files_of(ASSETS_REZ)
    for rel, full in sorted(have.items()):
        e = wanted.get(rel.lower())
        if e is None:
            bad.append(f"assets/rez/{rel}: not data that the patch changes or adds")
        elif open(full, "rb").read() != e[2]:
            bad.append(f"assets/rez/{rel}: not the bytes of {e[0]}:{e[1]}")
    for k in sorted(set(wanted) - {r.lower() for r in have}):
        a, n, _b = wanted[k]
        bad.append(f"{UPDATE}/{a}:{n}: not in assets/rez/")

    update_files = {f.path.lower(): f for f in lst.files
                    if f.release == UPDATE and f.origin == "update"}
    game = files_of(ASSETS_GAME)
    for rel, full in sorted(game.items()):
        f = update_files.get(rel.lower())
        if f is None:
            bad.append(f"assets/game/{rel}: not a file that the patch installs (build/retail-files.txt)")
            continue
        theirs = os.path.join(retaildir, UPDATE, f.path)
        if not os.path.isfile(theirs) or open(full, "rb").read() != open(theirs, "rb").read():
            bad.append(f"assets/game/{rel}: not the bytes of the retail {f.path}")
    if bad:
        for b in bad:
            print(f"assets: {b}", file=sys.stderr)
        sys.exit("assets: assets/ is not the data of the 1.0.9.6 patch (assets/README.md)")
    print(f"== assets/: {len(have)} files of assets/rez/, each the patch's archive entry, and "
          f"{len(game)} of assets/game/, each the patch's file, unchanged")


if __name__ == "__main__":
    a = sys.argv[1:]
    if len(a) == 2 and a[0] == "check":
        check(a[1])
    else:
        sys.exit(__doc__)
