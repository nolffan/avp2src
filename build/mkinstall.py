#!/usr/bin/env python3
"""The install scripts and retail checksum lists of a game directory's
public archive, for both games.

  build/mkinstall.py <gamedir> <outdir> [--write-doc]

A game directory holds two retail games, each in a directory of its own
(build/all.sh): AVP2/, Aliens versus Predator 2 1.0 with the data of the
English 1.0.9.6 patch (avp2src.rez, from assets/: it ships in the archive),
and PrimalHunt/, Primal Hunt. Their data -- the .rez archives (with the
retail game DLLs inside them zeroed), the movies, the loose files the games
read, the shipped settings, and Bink, Smacker and Miles in the legacy
builds -- came from the retail games (each MANIFEST.txt's `data` and
`THIRD-PARTY` rows). The public archive (build/package.sh) leaves all of
that out. The player puts it back with one install script for each
platform:

  linux-install.sh       bash, coreutils and python3 (its zlib inflates)
  windows-install.bat    cmd running the PowerShell it carries (5.1, as every
                         Windows 10 and 11 has; .NET's DeflateStream inflates)
  mac-install.command    the Perl every Mac has, with its own modules (its
                         Compress::Raw::Zlib inflates), for CrossOver or
                         another Wine

Each script has three modes:

  (no option)  The full install from the player's disc images (the Europe
               set or the USA set; the Gold Edition's Primal Hunt disc is
               found as the USA one: the list's I line), as .iso images or
               raw .bin/.cue images (or a .zip of one), which the scripts
               convert to the .iso first. It copies each retail file out of
               the images as it is, then does --prepare, then --verify.
               A legacy build's scripts need all three discs of one set. A
               modern build's (its MANIFEST.txt has EXT rows: its open
               middleware) need the two AvP2 discs of one set, and install
               the games of build/retail.py's INSTALL_OPTIONAL (Primal
               Hunt) only if a disc that has their files is given, of
               either set (the list's G line).
  --prepare    Prepares the retail files that are in the game directory:
               it writes zeros over the data of the retail game DLLs inside
               the .rez archives (P lines: the entries, by name; the script
               reads each archive's own directory, thus it works on an
               archive of any edition), and it makes the live settings
               from the shipped ones if they are not there (O lines). A
               prepared file stays as it is.
  --verify     Checks each retail file against RETAIL.sha256 and the
               optional lists (RETAIL-<directory>.sha256). It needs no disc
               image.

None of them reads ISO 9660 or an InstallShield header. An image is
recognised by its size and SHA-256 (those of the .iso: a .bin is converted,
then checked), and then every byte the games need is known. This script
writes it as a list (the format is below): the discs (D, R, and I: a disc
found as another), the patch's payload (M, if a file needs it), the sets of
discs (S), the optional games (G <directory> <disc>...: the modern build),
each retail file the games need and the ways to read it (V, W), each file
of the game directory copied from one (F, C, E), the archives --prepare
zeroes (P), the settings it makes (O) and the other versions of a prepared
file that the scripts accept (X).

  <TAG>INSTALL 3
  D <id> <size> <SHA-256> <name>      a disc's .iso
  R <id> <size>                       its raw .bin's size
  I <id> <id>                         a disc found as another
  M <id> <disc> <offset> <size> <SHA-256>   the patch's payload
  S <name> <id>...                    a set of discs
  G <directory> <id>...               an optional game and its discs
  V <n> <size> <SHA-256> <path>       a retail file
  W copy|is <id>:<offset>:<length>... a way to read it
  F <path> <size> <SHA-256> -|alt <n> a file of the game directory, from V n
  C <length>                          its bytes
  E                                   its end
  P <path> <size> <SHA-256> <entry>...  an archive --prepare zeroes: its
                                      prepared size and SHA-256, and the
                                      entries it zeroes
  O <path> <path>                     the live settings, and the file
                                      --prepare copies to them
  X <path> <size> <SHA-256> <note>    another version of a prepared file
                                      that the scripts accept (--verify:
                                      OK, with the note; the install keeps
                                      it): build/retail.py's
                                      INSTALL_ACCEPTED

This script needs neither the retail games nor a disc image. It reads two
lists: build/retail-files.txt (where each retail file is on which disc,
its size and SHA-256) and build/retail-ranges.txt (the zeroed DLLs in each
archive, and the archive's SHA-256 after that). The fixed ranges of
retail-ranges.txt are only a check here: a game directory built with the
retail games is checked against them (the zeroed entries that each
archive's directory gives must be at those ranges, and the retail archive
in out/retail/, zeroed by its directory, must give the SHA-256 of the
list). Each file the scripts write must be in the game directory as they
write it. One built without them (NODISCS=1: it has the file
NOT-PLAYABLE.txt) has no game data to check, and gives the same scripts.

A set of discs that does not have every file the games need is left out
of the list, and said so; the first set must be complete.

A retail file with variants (build/retail-files.txt's A lines: the texts
that the Europe and USA discs do not share) gives one V line for each
variant, and the game file made from it one F record for each variant,
with the flag `alt`. A script writes the first of them whose retail file
the images found have, and keeps a file in place that is any of them. Such
a file must be in build/retail.py's INSTALL_UNCHECKED: no program reads
those texts, and RETAIL.sha256 does not list them.

The list goes at the end of each script, after a marker line (in the Perl
one, after its __END__); the scripts' code is
build/game-scripts/linux-install.sh, windows-install.ps1 (the .bat's
header is build/retail.py's INSTALL_BAT_HEADER) and mac-install.command.

Writes <outdir>/linux-install.sh, <outdir>/windows-install.bat,
<outdir>/mac-install.command; <outdir>/disc-files.txt, the game
directory's paths the scripts write (the archive leaves them out); and
<outdir>/RETAIL.sha256, the prepared retail files in `sha256sum` format,
but the live settings (autoexec.cfg, Profiles/Default.prf), which the
games rewrite, and the INSTALL_UNCHECKED texts. It lists only the files
that the scripts write, not the INSTALL_ACCEPTED versions (X). In a
modern build the files of an optional game are in
<outdir>/RETAIL-<directory>.sha256 instead.

The table of retail files in docs/INSTALL.md ("Manual install") comes from
the same data. This script compares it with the blocks between the
`<!-- retail-files <name> -->` and `<!-- end retail-files <name> -->`
lines, and stops if they are not the same. --write-doc writes them. A
modern build checks the blocks AVP2 and PrimalHunt; a legacy build checks
these and the block legacy (the retail middleware, the THIRD-PARTY rows).
"""
import hashlib
import os
import re
import struct
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "build"))
import discs as disclist  # noqa: E402  (build/discs.py)

SCRIPTS = os.path.join(REPO, "build", "game-scripts")
DOC = os.path.join(REPO, "docs", "INSTALL.md")
# the retail games, as build/discs.py installs them (build/variant.sh sets
# AVP2SRC_RETAIL: its tree has no out/retail/)
RETAILDIR = os.environ.get("AVP2SRC_RETAIL") or os.path.join(REPO, "out", "retail")
SECTOR = 2048
RAW_SECTOR = 2352
CHUNK = 1 << 20
NODISCS_MARK = "NOT-PLAYABLE.txt"   # build/all.sh, AVP2SRC_NODISCS=1
# the files the games rewrite: their shipped copies (<name>.retail) and the
# live file each starts, which --prepare writes only if there is none
SETTINGS = {"autoexec.cfg.retail": "autoexec.cfg",
            "Default.prf.retail": "Profiles/Default.prf"}


def layout():
    ns = {}
    path = os.path.join(REPO, "build", "retail.py")
    with open(path) as f:
        exec(compile(f.read(), path, "exec"), ns)
    return ns


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest()


def rez_entries(f):
    """{lower-case name: (name, offset, size)} of each resource of a REZ
    archive (an open binary file), from its own directory. The name is the
    path in the archive, then a dot and the extension that the resource's
    type gives (its four bytes, reversed: "LLD" is .dll). The algorithm of
    the install scripts' --prepare."""
    f.seek(0, 2)
    end = f.tell()
    f.seek(0)
    head = f.read(139)
    if len(head) < 139 or b"RezMgr" not in head[:127]:
        raise ValueError("not a REZ archive")
    version, root, rsize = struct.unpack_from("<3I", head, 127)
    if version != 1:
        raise ValueError(f"REZ version {version}, not 1")
    out, todo, seen = {}, [(root, rsize, "")], set()

    def cstr(data, off):
        z = data.index(b"\0", off)
        return data[off:z].decode("latin-1"), z + 1
    try:
        while todo:
            pos, size, prefix = todo.pop()
            if pos + size > end or (pos, size) in seen:
                raise ValueError("a damaged directory")
            seen.add((pos, size))
            f.seek(pos)
            data = f.read(size)
            off = 0
            while off < size:
                kind, = struct.unpack_from("<I", data, off)
                if kind == 1:
                    dpos, dsize, _t = struct.unpack_from("<3I", data, off + 4)
                    name, off = cstr(data, off + 16)
                    todo.append((dpos, dsize, f"{prefix}{name}/"))
                elif kind == 0:
                    rpos, rlen, _t, _id, rtype, nkeys = struct.unpack_from("<6I", data, off + 4)
                    name, off = cstr(data, off + 28)
                    _desc, off = cstr(data, off)
                    off += 4 * nkeys
                    ext = struct.pack("<I", rtype).rstrip(b"\0")[::-1].decode("latin-1").lower()
                    full = f"{prefix}{name}" + (f".{ext}" if ext else "")
                    if rpos + rlen > end:
                        raise ValueError(f"{full} goes past the end")
                    out[full.lower()] = (full, rpos, rlen)
                else:
                    raise ValueError("a damaged directory")
    except (struct.error, ValueError, UnicodeDecodeError) as e:
        raise ValueError(f"a damaged directory ({e})")
    return out


def prepared(path, names):
    """(the zeroed entries [(offset, size, name)], the prepared size and
    SHA-256) of an archive: zeros over the data of the named entries."""
    with open(path, "rb") as f:
        ents = rez_entries(f)
        f.seek(0)
        data = bytearray(f.read())
    hits = []
    for n in names:
        if n.lower() not in ents:
            sys.exit(f"mkinstall: {path} has no entry {n}")
        full, pos, size = ents[n.lower()]
        hits.append((pos, size, full))
        data[pos:pos + size] = bytes(size)
    return sorted(hits), len(data), hashlib.sha256(data).hexdigest()


def doc_table(rows):
    """A Markdown table of (retail path, game path, note) rows."""
    out = ["| Retail file (in the installed game) | Copy it to | Note |",
           "|---|---|---|"]
    for rp, rel, note in rows:
        out.append(f"| `{rp}` | `{rel}` | {note} |")
    return "\n".join(out) + "\n"


def doc_blocks(text):
    """{name: (start, end)} of the generated blocks of INSTALL.md (their
    contents: between the two marker lines)."""
    out = {}
    for m in re.finditer(r"^<!-- retail-files (\S+) -->\n", text, re.M):
        e = text.find(f"<!-- end retail-files {m.group(1)} -->", m.end())
        if e < 0:
            sys.exit(f"mkinstall: {DOC}: no end of the block {m.group(1)}")
        out[m.group(1)] = (m.end(), e)
    return out


def check_doc(blocks, write):
    text = open(DOC, encoding="utf-8").read()
    have = doc_blocks(text)
    stale = [n for n in blocks if n not in have or text[have[n][0]:have[n][1]] != blocks[n]]
    if not stale:
        return
    if not write:
        sys.exit(f"mkinstall: the table of retail files in docs/INSTALL.md is not what the "
                 f"install data gives (blocks {', '.join(stale)}): run "
                 "build/mkinstall.py <gamedir> <outdir> --write-doc")
    for n in sorted(stale, key=lambda n: -have[n][0] if n in have else 0):
        if n not in have:
            sys.exit(f"mkinstall: {DOC} has no block {n} (<!-- retail-files {n} -->)")
        s, e = have[n]
        text = text[:s] + blocks[n] + text[e:]
    with open(DOC, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(f"   install scripts: wrote the blocks {', '.join(stale)} of docs/INSTALL.md")


def main():
    args = [a for a in sys.argv[1:] if a != "--write-doc"]
    if len(args) != 2:
        sys.exit(__doc__)
    write_doc = "--write-doc" in sys.argv[1:]
    ns = layout()
    games, tag, bat_header = ns["INSTALL_GAMES"], ns["INSTALL_TAG"], ns["INSTALL_BAT_HEADER"]
    unchecked = set(ns.get("INSTALL_UNCHECKED", []))
    accepted = ns.get("INSTALL_ACCEPTED", {})
    xlines = []
    marker = f"__{tag}_INSTALL_DATA__"
    game, outdir = args[0].rstrip("/"), args[1]
    nodiscs = os.path.isfile(os.path.join(game, NODISCS_MARK))
    # the modern build: its open middleware's EXT rows (build/all.sh)
    modern = any(line.startswith("EXT ") for line in
                 open(os.path.join(game, games[0]["dir"], "MANIFEST.txt")))
    optional = set(ns.get("INSTALL_OPTIONAL", [])) if modern else set()
    lst = disclist.List()
    ranges = disclist.Ranges()
    retail = {(f.release, f.path.lower()): f for f in lst.files}
    set_names = [name for name, _ids in lst.sets]

    sources, vlines, records, preps, written = {}, [], [], [], []
    sums = {None: []}                     # RETAIL.sha256, and each optional game's
    sums.update({d: [] for d in optional})
    opt_discs = {d: set() for d in optional}  # the discs an optional game's files are on
    blocks = {}                           # INSTALL.md's tables
    crosschecked = 0
    nsources = 0
    lacking = {}                          # set -> the files it lacks
    for g in games:
        rel_dir, release = g["dir"], g["release"]
        wanted, origin = {}, {}           # game path -> retail path, its MANIFEST origin
        for line in open(os.path.join(game, rel_dir, "MANIFEST.txt")):
            line = line.rstrip("\n")
            if line.startswith("#") or "\t" not in line:
                continue
            frm, rel = line.split("\t", 1)
            m = re.match(r"(data|THIRD-PARTY) ([^:]+):(.+?)( \(.*\))?$", frm)
            if not m:
                continue
            if m.group(2) != release:
                sys.exit(f"mkinstall: {rel_dir}/{rel} came from {m.group(2)}, not {release}")
            wanted[f"{rel_dir}/{rel}"] = m.group(3)
            origin[f"{rel_dir}/{rel}"] = m.group(1)
        for rel in list(wanted) + list(wanted.values()):
            if re.search(r"[\s\"'`$\\%!|]", rel):
                sys.exit(f"mkinstall: {rel}: a name the scripts do not quote")

        # each variant of each retail file once, with its ways to read it
        for rp in sorted(set(wanted.values()), key=str.lower):
            f = retail.get((release, rp.lower()))
            if f is None:
                sys.exit(f"mkinstall: {release}:{rp} is not in build/retail-files.txt")
            have = set()
            sources[(release, rp)] = []
            for v in f.variants:
                n = nsources = nsources + 1
                sources[(release, rp)].append(n)
                vlines.append(f"V {n} {v.size} {v.sha} {rp}")
                for sets, kind, rr in v.ways:
                    have.update(sets)
                    if rel_dir in optional:
                        opt_discs[rel_dir].update(i for i, _o, _k in rr)
                    vlines.append(f"W {kind} " + " ".join(f"{i}:{o}:{k}" for i, o, k in rr))
            for s in set_names:
                if s not in have:
                    lacking.setdefault(s, []).append(f"{rel_dir}/{rp}")

        rows = {"data": [], "THIRD-PARTY": []}
        lst_sums = sums[rel_dir if rel_dir in optional else None]
        for rel in sorted(wanted, key=str.lower):
            rp = wanted[rel]
            f = retail[(release, rp.lower())]
            key = f"{release}/{f.path}"
            path = os.path.join(game, rel)
            base = rel[len(rel_dir) + 1:]
            src = sources[(release, rp)]
            if len(f.variants) > 1 and rel not in unchecked:
                sys.exit(f"mkinstall: {rel} has variants, but it is not in "
                         "build/retail.py's INSTALL_UNCHECKED")
            if rel in unchecked and (key in ranges.zsum or base in SETTINGS):
                sys.exit(f"mkinstall: {rel}: an unchecked file can be neither zeroed nor a setting")
            # the file as the scripts copy it, and as --prepare leaves it
            if key in ranges.zsum:
                psize, psha = ranges.zsum[key]
                if psize != f.size:
                    sys.exit(f"mkinstall: {key}: build/retail-ranges.txt and retail-files.txt "
                             "do not agree on its size")
                zero = sorted(ranges.zero.get(key, []))
                names = [e for _o, _n, e in zero]
                preps.append(f"P {rel} {psize} {psha} {' '.join(names)}")
                note = "`--prepare` zeroes " + ", ".join(f"`{e}`" for e in names)
                # the other versions that the scripts accept: the same
                # entries, zeroed in the release's file, give their SHA-256
                for arel, arp, asize, asha, anote in accepted.get(rel, []):
                    af = retail.get((arel, arp.lower()))
                    if af is None or af.size != asize:
                        sys.exit(f"mkinstall: INSTALL_ACCEPTED {rel}: {arel}:{arp} is not a file "
                                 f"of {asize} bytes in build/retail-files.txt")
                    if re.search(r"[\"`$\\%!|]", anote):
                        sys.exit(f"mkinstall: INSTALL_ACCEPTED {rel}: a note the scripts do not quote")
                    araw = os.path.join(RETAILDIR, arel, af.path)
                    if os.path.isfile(araw) and os.path.getsize(araw) == asize:
                        _hits, s, h = prepared(araw, names)
                        if (s, h) != (asize, asha):
                            sys.exit(f"mkinstall: {araw}, zeroed by its directory, is not the "
                                     f"file INSTALL_ACCEPTED gives for {rel}")
                        crosschecked += 1
                    xlines.append(f"X {rel} {asize} {asha} {anote}")
                    note += f"; {anote} is good too"
                # the cross-check of the fixed ranges: the archive's own
                # directory gives the same entries, at the same places; and
                # the retail archive, zeroed by it, gives the same file
                if not nodiscs:
                    hits, _s, _h = prepared(path, names)
                    if [(o, n, e.lower()) for o, n, e in hits] != \
                       [(o, n, e.lower()) for o, n, e in zero]:
                        sys.exit(f"mkinstall: {rel}: its directory gives other entries than "
                                 "build/retail-ranges.txt")
                    crosschecked += 1
                raw = os.path.join(RETAILDIR, release, f.path)
                if os.path.isfile(raw) and os.path.getsize(raw) == f.size:
                    _hits, s, h = prepared(raw, names)
                    if (s, h) != (psize, psha):
                        sys.exit(f"mkinstall: {raw}, zeroed by its directory, is not the "
                                 "file build/retail-ranges.txt gives")
                    crosschecked += 1
            else:
                psize, psha = f.size, f.sha
                note = ""
            if rel in unchecked:
                note = ("a text: not checked" if rel.lower().endswith(".txt") else
                        "a cache that the game writes again: not checked")
            elif base in SETTINGS:
                note = f"`--prepare` makes `{rel_dir}/{SETTINGS[base]}` from it"
            if rel in unchecked:
                if not nodiscs and not f.matches(path):
                    sys.exit(f"mkinstall: {rel} in {game} is none of the variants the "
                             "scripts would write (build/retail-files.txt)")
            elif not nodiscs and (not os.path.isfile(path) or os.path.getsize(path) != psize
                                  or sha256(path) != psha):
                sys.exit(f"mkinstall: {rel} in {game} is not what the scripts would write "
                         "(build/retail-files.txt, build/retail-ranges.txt)")
            # one F record for each variant: the scripts copy the first that
            # the images have
            flag = "alt" if len(f.variants) > 1 else "-"
            for v, n in zip(f.variants, src):
                records.append(f"F {rel} {v.size} {v.sha} {flag} {n}")
                records.append(f"C {v.size}")
                records.append("E")
            written.append(rel)
            if rel not in unchecked:
                lst_sums.append(f"{psha}  {rel}")
            if base in SETTINGS:
                live = f"{rel_dir}/{SETTINGS[base]}"
                records.append(f"O {live} {rel}")
                written.append(live)
            rows[origin[rel]].append((rp, rel, note))
        blocks[rel_dir] = doc_table(rows["data"])
        if rows["THIRD-PARTY"]:
            if modern:
                sys.exit(f"mkinstall: the modern {rel_dir} has retail middleware (THIRD-PARTY rows)")
            blocks.setdefault("legacy", [])
            blocks["legacy"] += rows["THIRD-PARTY"]
    if "legacy" in blocks:
        blocks["legacy"] = doc_table(blocks["legacy"])
    check_doc(blocks, write_doc)

    # Only the sets that have every file; the first must.
    kept = []
    for name, ids in lst.sets:
        if name in lacking:
            if not kept:
                sys.exit(f"mkinstall: the {name} discs lack {', '.join(lacking[name])}")
            print(f"   install scripts: no {name} set (not on its discs: {', '.join(lacking[name])})")
            continue
        kept.append((name, ids))
    used = {i for _name, ids in kept for i in ids}
    # a disc found as another (the Gold Edition's Primal Hunt disc)
    aliases = {a: t for a, t in lst.aliases.items() if t in used}
    # the payload of the patch, if a file needs it
    needed = {r.split(":")[0] for v in vlines if v.startswith("W ") for r in v.split(" ")[2:]}

    data = [f"{tag}INSTALL 3"]
    for i, d in lst.discs.items():
        if i in used or i in aliases:
            data.append(f"D {i} {d.size} {d.sha} {d.name}")
            # its raw .bin: one 2352-byte sector for each 2048 bytes of the .iso
            data.append(f"R {i} {d.size // SECTOR * RAW_SECTOR}")
    for a, t in aliases.items():
        data.append(f"I {a} {t}")
    for p in lst.payloads:
        if p.disc in used and p.id in needed:
            data.append(f"M {p.id} {p.disc} {p.off} {p.size} {p.sha}")
    # The modern build: a set is the discs that the other games need; an
    # optional game installs if one of its discs is found too
    every_opt = set().union(*opt_discs.values()) if opt_discs else set()
    for name, ids in kept:
        data.append(f"S {name} {' '.join(i for i in ids if i not in every_opt)}")
    for d in sorted(optional):
        data.append(f"G {d} {' '.join(sorted(opt_discs[d]))}")
    for rel in accepted:
        if rel not in written or not any(x.startswith(f"X {rel} ") for x in xlines):
            sys.exit(f"mkinstall: INSTALL_ACCEPTED {rel}: not an archive that --prepare zeroes")
    data += vlines + records + preps + xlines

    os.makedirs(outdir, exist_ok=True)
    body = open(os.path.join(SCRIPTS, "linux-install.sh")).read()
    with open(os.path.join(outdir, "linux-install.sh"), "w", newline="\n") as f:
        f.write(body + marker + "\n" + "\n".join(data) + "\n")
    os.chmod(os.path.join(outdir, "linux-install.sh"), 0o755)

    perl = open(os.path.join(SCRIPTS, "mac-install.command")).read()
    if not perl.endswith("\n__END__\n"):
        sys.exit("mkinstall: mac-install.command must end with __END__ (the list follows it)")
    with open(os.path.join(outdir, "mac-install.command"), "w", newline="\n") as f:
        f.write(perl + marker + "\n" + "\n".join(data) + "\n")
    os.chmod(os.path.join(outdir, "mac-install.command"), 0o755)

    ps = open(os.path.join(SCRIPTS, "windows-install.ps1")).read()
    psm = f"#__{tag}_PS__"
    if not ps.isascii() or psm in ps or marker in ps:
        sys.exit("mkinstall: windows-install.ps1 must be ASCII, without the markers")
    if optional:
        discs_text = ("The images are the two discs of Aliens versus Predator 2 (both European\n"
                      "rem   or both USA) and, if you have it, the disc of Primal Hunt (of either;\n"
                      "rem   the Gold Edition's too): AvP2 installs without it.")
    else:
        discs_text = ("The images are the two discs of Aliens versus Predator 2 and the disc\n"
                      "rem   of Primal Hunt: all three European, or all three USA (the USA Primal\n"
                      "rem   Hunt disc or the Gold Edition's).")
    bat = bat_header.replace("@DISCS@", discs_text).splitlines() + [psm] + ps.splitlines() + [psm, marker] + data
    with open(os.path.join(outdir, "windows-install.bat"), "w", newline="\r\n") as f:
        f.write("\n".join(bat) + "\n")

    with open(os.path.join(outdir, "disc-files.txt"), "w") as f:
        for rel in sorted(written, key=str.lower):
            f.write(rel + "\n")
    for d, lines in sums.items():
        name = "RETAIL.sha256" if d is None else f"RETAIL-{d}.sha256"
        with open(os.path.join(outdir, name), "w", newline="\n") as f:
            f.write("".join(line + "\n" for line in sorted(lines, key=lambda l: l[66:].lower())))
    print(f"   install scripts: {len(written)} files from {len(sources)} retail files on the "
          f"discs ({', '.join(n for n, _ in kept)})"
          + (f"; {', '.join(sorted(optional))} only with its disc" if optional else "")
          + f"; RETAIL.sha256: {len(sums[None])} files"
          + "".join(f", RETAIL-{d}.sha256: {len(sums[d])}" for d in sorted(optional))
          + (f"; {crosschecked} archives zeroed by their directories match "
             "build/retail-ranges.txt" if crosschecked else ""))


if __name__ == "__main__":
    main()
