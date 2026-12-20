# Sourced by build/all.sh, build/reference.sh and the Makefile: the retail
# games the build takes its data from, installed from your own images of
# their three discs by build/discs.py, and whether they are the right ones:
#
#   Aliens versus Predator 2 (Europe) 1.0, as its two discs install it: the
#     game directory's AvP2 data (build/retail_avp2.py). The data of its
#     1.0.9.6 patch is committed in assets/ (assets/README.md), so that the
#     modern public archive installs AvP2 from its two discs alone.
#   AvP2 (Europe) with the English 1.0.9.6 patch, its last, whose game
#     DLLs, engine, launcher and dedicated server are what make progress
#     compares AvP2's against, and whose archives build/assets.py checks
#     assets/ against. The patch is a file on the Primal Hunt disc. Its
#     files that are the same as 1.0's are hard links to them.
#   Primal Hunt (Europe) 1.0.2.2, the last release, whose engine, launcher,
#     dedicated server and game DLLs are the newest (build/retail.py).
#
# The USA discs give the same games: the same files, but for three texts
# (build/retail-files.txt). The Gold Edition's Primal Hunt disc is the USA
# one. The release names stay those of Europe.
#
# AvP2 had no GOTY edition.
#
# RETAIL_RELEASE              the install directory of Primal Hunt
# RETAIL_AVP2_RELEASE         the install directory of AvP2 1.0
# RETAIL_AVP2_UPDATE_RELEASE  the install directory of AvP2 1.0.9.6
# AVP2SRC_RETAIL              where they are installed: out/retail/ by
#                             default (build/variant.sh sets it to the
#                             checkout's, for its tree)
# retail_root          prints out/retail
# retail_dir           prints out/retail/avp2-ph-eu, if it is installed
# retail_avp2_dir      prints out/retail/avp2-eu-1.0, if it is installed
# retail_avp2_update_dir  prints out/retail/avp2-eu-1.0.9.6, if it is
#                      installed
# retail_install  installs them from the disc images in isos/ (or
#                 $AVP2SRC_ISOS), unless they are installed already from the
#                 same build/retail-files.txt (`make retail` runs it; every
#                 build does)
# retail_verify   checks every installed file against build/retail-files.txt
#                 (the Makefile runs it before every build;
#                 AVP2SRC_SKIP_RETAIL_CHECK=1 skips it)
RETAIL_RELEASE=avp2-ph-eu
RETAIL_AVP2_RELEASE=avp2-eu-1.0
RETAIL_AVP2_UPDATE_RELEASE=avp2-eu-1.0.9.6

retail_repo() { (cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); }

retail_root() { echo "${AVP2SRC_RETAIL:-$(retail_repo)/out/retail}"; }

_retail_check() {  # <release> <file>...: prints its directory if installed
    local root d rel=$1 f
    shift
    root="$(retail_root)"
    d="$root/$rel"
    if [ -f "$root/.retail-files" ]; then
        for f in "$@"; do [ -f "$d/$f" ] || d=; done
        [ -n "$d" ] && { echo "$d"; return 0; }
    fi
    echo "error: the retail game $rel is not installed in $root/$rel" >&2
    echo "       run make retail (it needs your three disc images in isos/: see README.md, Building)" >&2
    return 1
}

retail_dir() { _retail_check "$RETAIL_RELEASE" lithtech.exe PrimalHunt.exe AVP2X.REZ; }
retail_avp2_dir() { _retail_check "$RETAIL_AVP2_RELEASE" lithtech.exe AVP2.exe AVP2L.REZ; }
retail_avp2_update_dir() { _retail_check "$RETAIL_AVP2_UPDATE_RELEASE" lithtech.exe AVP2.exe AVP2P1.REZ; }

retail_install() {
    local root list
    root="$(retail_root)"
    list="$(retail_repo)/build/retail-files.txt"
    if [ -f "$root/.retail-files" ] && cmp -s "$root/.retail-files" "$list"; then
        return 0
    fi
    echo "== installing $RETAIL_AVP2_RELEASE, $RETAIL_AVP2_UPDATE_RELEASE and $RETAIL_RELEASE from your disc images (build/discs.py, once)"
    python3 "$(retail_repo)/build/discs.py" install "$root"
}

retail_verify() {
    local root
    root="$(retail_root)"
    retail_dir >/dev/null && retail_avp2_dir >/dev/null && retail_avp2_update_dir >/dev/null || return 1
    [ "${AVP2SRC_SKIP_RETAIL_CHECK:-0}" = 1 ] && return 0
    # a stamp skips re-hashing 2 GB on every build while the files are unchanged
    local stamp key
    stamp="$(retail_repo)/out/.retail-verified"
    key="$( { cat "$(retail_repo)/build/retail-files.txt";
              cd "$root" && find "$RETAIL_RELEASE/" "$RETAIL_AVP2_RELEASE/" "$RETAIL_AVP2_UPDATE_RELEASE/" \
                  -type f -printf '%p %s %T@\n' | sort; } |
            sha256sum | cut -d' ' -f1)"
    if [ -f "$stamp" ] && [ "$(cat "$stamp")" = "$key" ]; then
        return 0
    fi
    echo "== checking $root against build/retail-files.txt"
    if ! python3 "$(retail_repo)/build/discs.py" verify "$root"; then
        echo "error: the installed retail games do not match build/retail-files.txt." >&2
        echo "       Install them again: rm -rf $root && make retail" >&2
        return 1
    fi
    mkdir -p "$(dirname "$stamp")" && echo "$key" > "$stamp"
}
