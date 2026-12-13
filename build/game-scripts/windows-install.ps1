# windows-install.ps1 -- the PowerShell inside windows-install.bat
# (build/mkinstall.py puts it there; the .bat runs it with -File, passing its
# own path and the files dropped on it). Windows PowerShell 5.1; ASCII
# only, as it reads a .ps1 without a byte-order mark as the ANSI code page.
#
# What linux-install.sh does: find the disc images (the arguments, or the
# files in the game folder or the one above it; a redump .bin, .cue or .zip
# converted to a temporary .iso first), check their sizes and SHA-256 (a
# disc of an I line is found as the other: the Gold Edition's Primal Hunt
# disc), then write each file
# of the list at the end of the .bat from the retail file it names -- read
# from byte ranges of the images, as they are or as InstallShield 6
# cabinet data (16-bit length, raw deflate stream; .NET's DeflateStream
# inflates them) -- by its records: C <length> its bytes, Z <length> zeros,
# L <base64> ours; check its size and SHA-256, and move it into place. An
# `alt` file has more than one variant (one F record each): the first whose
# retail file the images have is written; any of them in place stays. The
# files of an optional game (G <directory> <disc>...: the modern build's
# Primal Hunt) are written only if one of its discs is found.
param(
    [Parameter(Mandatory = $true)][string]$Self,
    [Parameter(ValueFromRemainingArguments = $true)][string[]]$Images
)
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $Self

# Converted images (.disc-<n>.iso.part), removed however the script ends.
$script:temps = @()
function Remove-Temps {
    foreach ($t in $script:temps) { Remove-Item -LiteralPath $t -Force -ErrorAction SilentlyContinue }
}

# Any other error: say it, and still remove the converted images.
trap {
    Write-Host ''
    Write-Host "windows-install: $_" -ForegroundColor Red
    if ($out) { $out.Close() }
    if ($streams) { foreach ($s in $streams.Values) { $s.Close() } }
    Remove-Temps
    exit 1
}

function Fail($msg) {
    Write-Host ''
    Write-Host "windows-install: $msg" -ForegroundColor Red
    Remove-Temps
    exit 1
}

function Get-Sha256($path) {
    return (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLowerInvariant()
}

# The list: every line after the marker line.
$text = [IO.File]::ReadAllText($Self)
$marker = '__AVP2_INSTALL' + '_DATA__'
$at = $text.IndexOf("`n" + $marker)
if ($at -lt 0) { Fail 'the file list is missing from the .bat' }
$lines = $text.Substring($at + 1 + $marker.Length) -split "`r?`n" | Where-Object { $_ -ne '' }

# The images (D: a disc's .iso), their redump .bin sizes (R), a disc found
# as another (I <id> <as id>), the sets the games install from (S <name>
# <id>...) and the optional games (G <directory> <id>...).
$imgs = @{}
$sets = @()
$opts = @()
$as = @{}
foreach ($l in $lines) {
    $p = $l.Split(' ')
    if ($p[0] -eq 'D') {
        $imgs[$p[1]] = @{ Size = [int64]$p[2]; Sha = $p[3]; Name = $l.Split(' ', 5)[4]; Raw = [int64]-1; Path = $null }
    } elseif ($p[0] -eq 'R') {
        $imgs[$p[1]].Raw = [int64]$p[2]
    } elseif ($p[0] -eq 'I') {
        $as[$p[1]] = $p[2]
    } elseif ($p[0] -eq 'S') {
        $sets += , @($p[1..($p.Count - 1)])
    } elseif ($p[0] -eq 'G') {
        $opts += , @($p[1..($p.Count - 1)])
    }
}
# Is the disc found (or one found as it)?
function Test-Found($id) {
    if ($imgs[$id].Path) { return $true }
    foreach ($a in $as.Keys) {
        if ($as[$a] -eq $id -and $imgs[$a].Path) { $imgs[$id].Path = $imgs[$a].Path; return $true }
    }
    return $false
}
function Test-Complete {
    foreach ($s in $sets) {
        $ok = $true
        foreach ($id in $s[1..($s.Count - 1)]) { if (-not (Test-Found $id)) { $ok = $false } }
        if ($ok) { return $true }
    }
    return $false
}
# Has the optional game a disc found?
function Test-Optional($o) {
    foreach ($id in $o[1..($o.Count - 1)]) { if (Test-Found $id) { return $true } }
    return $false
}
function Test-AllFound {
    if (-not (Test-Complete)) { return $false }
    foreach ($o in $opts) { if (-not (Test-Optional $o)) { return $false } }
    return $true
}

# A redump image: a .bin, or the one .bin of a .zip, of 2352-byte MODE1 or
# MODE2 sectors. Open-Raw gives @(size, stream) (stream $null with -SizeOnly);
# a .zip without exactly one .bin has size 0, so it matches no disc.
Add-Type -AssemblyName System.IO.Compression.FileSystem
function Open-Raw($path, [switch]$SizeOnly) {
    if ($path.ToLowerInvariant().EndsWith('.zip')) {
        try { $zip = [IO.Compression.ZipFile]::OpenRead($path) } catch { return @([int64]0, $null) }
        $bins = @($zip.Entries | Where-Object { $_.FullName.ToLowerInvariant().EndsWith('.bin') })
        if ($bins.Count -ne 1) { $zip.Dispose(); return @([int64]0, $null) }
        if ($SizeOnly) { $size = $bins[0].Length; $zip.Dispose(); return @($size, $null) }
        return @($bins[0].Length, $bins[0].Open())
    }
    $size = ([IO.FileInfo]$path).Length
    if ($SizeOnly) { return @($size, $null) }
    return @($size, [IO.File]::OpenRead($path))
}

# The .iso of a redump image: the 2048 bytes of user data of each sector,
# after its 16-byte sync and header -- and, on a MODE2 track (the USA
# discs; the European ones are MODE1), its 8-byte subheader.
function Convert-Raw($path, $out) {
    $r = Open-Raw $path
    $src = $r[1]
    $dst = [IO.File]::Create($out)
    try {
        $S = 2352
        $buf = New-Object byte[] ($S * 512)
        $k = 0
        while ($true) {
            $have = 0
            while ($have -lt $buf.Length) {       # a zip stream can read short
                $n = $src.Read($buf, $have, $buf.Length - $have)
                if ($n -le 0) { break }
                $have += $n
            }
            if ($have -eq 0) { break }
            if ($have % $S) { Fail "$(Split-Path -Leaf $path): not whole 2352-byte sectors" }
            # the track's mode, as its first sector's header gives it
            if ($k -eq 0) { if ($buf[15] -eq 2) { $k = 24 } else { $k = 16 } }
            for ($i = 0; $i -lt $have; $i += $S) { $dst.Write($buf, $i + $k, 2048) }
            if ($have -lt $buf.Length) { break }
        }
    } finally {
        $dst.Close()
        $src.Close()
    }
}

# Which image a file is, if any: by size, then SHA-256 (computed once).
function Use-Image($path, $label) {
    $size = ([IO.FileInfo]$path).Length
    $sum = $null
    foreach ($id in @($imgs.Keys)) {
        $d = $imgs[$id]
        if ($d.Path -or $size -ne $d.Size) { continue }
        if (-not $sum) {
            Write-Host "checking $label ..."
            $sum = Get-Sha256 $path
        }
        if ($sum -eq $d.Sha) {
            $d.Path = $path
            Write-Host "  $($d.Name)"
            return $true
        }
    }
    if ($sum) { Write-Host '  the size of an image, but not its contents (a bad copy?)' }
    return $false
}

if (-not $Images -or $Images.Count -eq 0) {
    # .iso first: one is used as it is, the others need converting.
    $Images = @()
    $up = Split-Path -Parent $here
    foreach ($pat in '*.iso', '*.bin', '*.zip') {
        foreach ($dir in @($here, $up)) {
            if ($dir) { $Images += @(Get-ChildItem -LiteralPath $dir -Filter $pat -File | ForEach-Object { $_.FullName }) }
        }
    }
}
foreach ($img in $Images) {
    if (Test-AllFound) { break }
    if (-not (Test-Path -LiteralPath $img -PathType Leaf)) { Fail "$img`: no such file" }
    $label = Split-Path -Leaf $img
    $lower = $img.ToLowerInvariant()
    if ($lower.EndsWith('.cue')) {
        $cue = [IO.File]::ReadAllText($img)
        $m = [regex]::Match($cue, '(?m)^\s*FILE\s+"([^"]+)"')
        if (-not $m.Success -or $cue -notmatch '(?i)TRACK\s+01\s+MODE[12]/2352') {
            Write-Host "  $label`: not a one-track MODE1/2352 or MODE2/2352 cue sheet; skipped"
            continue
        }
        $img = Join-Path (Split-Path -Parent $img) $m.Groups[1].Value
        if (-not (Test-Path -LiteralPath $img -PathType Leaf)) { Fail "$label names $($m.Groups[1].Value), which is not beside it" }
        $lower = '.bin'
    }
    if ($lower.EndsWith('.bin') -or $lower.EndsWith('.zip')) {
        $size = (Open-Raw $img -SizeOnly)[0]
        foreach ($id in @($imgs.Keys)) {
            $d = $imgs[$id]
            if ($d.Path -or $size -ne $d.Raw) { continue }
            $tmp = Join-Path $here ".disc-$($script:temps.Count).iso.part"
            $script:temps += $tmp
            Write-Host "converting $label to an .iso ..."
            Convert-Raw $img $tmp
            if (-not (Use-Image $tmp "$label (converted)")) { Remove-Item -LiteralPath $tmp -Force }
            break
        }
    } else {
        [void](Use-Image $img $label)
    }
}
if (-not (Test-Complete)) {
    Write-Host 'These are needed, and not all were found:' -ForegroundColor Red
    foreach ($s in $sets) {
        Write-Host "  $($s[0]):"
        foreach ($id in $s[1..($s.Count - 1)]) {
            $d = $imgs[$id]
            if (Test-Found $id) { Write-Host "    found:   $($d.Name)" }
            else {
                Write-Host "    missing: $($d.Name) ($($d.Size) bytes, SHA-256 $($d.Sha))"
                foreach ($a in $as.Keys) {
                    if ($as[$a] -eq $id) { Write-Host "         or: $($imgs[$a].Name) ($($imgs[$a].Size) bytes, SHA-256 $($imgs[$a].Sha))" }
                }
            }
        }
    }
    foreach ($o in $opts) {
        Write-Host "  and, if you have it, for $($o[0])\ (optional), one of:"
        foreach ($id in $o[1..($o.Count - 1)]) { Write-Host "    $($imgs[$id].Name)" }
    }
    Write-Host '  (a disc as an .iso, or redump''s .bin/.cue or .zip of it)'
    Fail 'drop the disc images on windows-install.bat, or put them in this folder'
}
# The optional games without a disc: their files are not written
$skipped = @()
foreach ($o in $opts) {
    if (-not (Test-Optional $o)) {
        $skipped += $o[0] + '/'
        Write-Host "no disc for $($o[0])\ (optional): it is not installed. Run this again with its disc to install it."
    }
}
function Test-Skipped($name) {
    foreach ($d in $skipped) { if ($name.StartsWith($d)) { return $true } }
    return $false
}

# Raw deflate data, inflated: $pre (a stored block holding a dictionary,
# or $null) and then $count bytes of $buf from $off, into $dst from $at.
# Returns how many bytes it wrote.
function Expand-Deflate($pre, $buf, $off, $count, $dst, $at) {
    $ms = New-Object IO.MemoryStream
    if ($pre) { $ms.Write($pre, 0, $pre.Length) }
    $ms.Write($buf, $off, $count)
    $ms.Position = 0
    $z = New-Object IO.Compression.DeflateStream($ms, [IO.Compression.CompressionMode]::Decompress)
    $total = 0
    while ($true) {
        $n = $z.Read($dst, $at + $total, $dst.Length - $at - $total)
        if ($n -le 0) { break }
        $total += $n
    }
    $z.Close()
    return $total
}

$memory = @{}

# Each retail file (V <n> ...): the first way (W copy|is <id>:<offset>:<length>...)
# whose images are all here.
$ways = @{}
$vid = $null
foreach ($l in $lines) {
    $p = $l.Split(' ')
    if ($p[0] -eq 'V') { $vid = $p[1]; continue }
    if ($p[0] -ne 'W' -or $ways.ContainsKey($vid)) { continue }
    $ranges = @()
    $ok = $true
    foreach ($r in $p[2..($p.Count - 1)]) {
        $q = $r.Split(':')
        if (-not ($memory.ContainsKey($q[0]) -or ($imgs.ContainsKey($q[0]) -and $imgs[$q[0]].Path))) { $ok = $false }
        $ranges += , @($q[0], [int64]$q[1], [int64]$q[2])
    }
    if ($ok) { $ways[$vid] = @{ Kind = $p[1]; Ranges = $ranges } }
}

$streams = @{}
foreach ($id in $imgs.Keys) { if ($imgs[$id].Path) { $streams[$id] = [IO.File]::OpenRead($imgs[$id].Path) } }
foreach ($id in $memory.Keys) { $streams[$id] = $memory[$id] }

# A retail file being read, in order: its ranges, and (is) the chunk
# inflated last and how much of it is left.
function New-Reader($way) {
    return @{ Kind = $way.Kind; Ranges = $way.Ranges; Next = 0; Left = [int64]0; Src = $null
              Chunk = (New-Object byte[] 65536); At = 0; Have = 0 }
}
$raw = New-Object byte[] (65536)
# $count bytes of the ranges, joined, into $buf from $at.
function Read-Ranges($r, $buf, $at, $count) {
    while ($count -gt 0) {
        if ($r.Left -eq 0) {
            if ($r.Next -ge $r.Ranges.Count) { Fail 'a retail file ends early' }
            $q = $r.Ranges[$r.Next]
            $r.Next = $r.Next + 1
            $r.Src = $streams[$q[0]]
            $r.Src.Position = $q[1]
            $r.Left = $q[2]
        }
        $n = $r.Src.Read($buf, $at, [int][Math]::Min([int64]$count, [int64]$r.Left))
        if ($n -le 0) { Fail 'an image ended early' }
        $at += $n
        $count -= $n
        $r.Left -= $n
    }
}
# The next $count bytes of the retail file: to $dst (or dropped, $null).
function Read-File($r, $count, $dst) {
    while ($count -gt 0) {
        if ($r.Kind -eq 'copy') {
            $n = [int][Math]::Min([int64]$count, [int64]$raw.Length)
            Read-Ranges $r $raw 0 $n
            if ($dst) { $dst.Write($raw, 0, $n) }
            $count -= $n
            continue
        }
        if ($r.At -ge $r.Have) {
            Read-Ranges $r $raw 0 2
            $n = [int][BitConverter]::ToUInt16($raw, 0)
            Read-Ranges $r $raw 0 $n
            $r.Have = Expand-Deflate $null $raw 0 $n $r.Chunk 0
            $r.At = 0
        }
        $n = [int][Math]::Min([int64]$count, [int64]($r.Have - $r.At))
        if ($dst) { $dst.Write($r.Chunk, $r.At, $n) }
        $r.At += $n
        $count -= $n
    }
}

function Test-Done($path, $size, $sha) {
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { return $false }
    if (([IO.FileInfo]$path).Length -ne $size) { return $false }
    return (Get-Sha256 $path) -eq $sha
}

$zero = New-Object byte[] (1MB)
$out = $null
$written = 0
$kept = 0
$alts = @{}
$done = @{}
try {
    foreach ($l in $lines) {
        $p = $l.Split(' ')
        switch ($p[0]) {
            'F' {
                $name = $p[1]
                if (Test-Skipped $name) { $skip = $true; continue }
                $dest = Join-Path $here ($name.Replace('/', [IO.Path]::DirectorySeparatorChar))
                $size = [int64]$p[2]
                $sha = $p[3]
                $part = "$dest.part"
                if ($p[4] -eq 'alt') {
                    $alts[$name] = $true
                    $skip = $done.ContainsKey($name) -or ((-not $ways.ContainsKey($p[5])) -and -not (Test-Done $dest $size $sha))
                    if ($skip) { continue }
                    $done[$name] = $true
                }
                $skip = (($p[4] -eq 'once') -and (Test-Path -LiteralPath $dest)) -or (Test-Done $dest $size $sha)
                if ($skip) { $kept++ } else {
                    Write-Host $name
                    if (-not $ways.ContainsKey($p[5])) { Fail "$name`: none of the images found has it" }
                    $dir = Split-Path -Parent $dest
                    if (-not (Test-Path -LiteralPath $dir)) { New-Item -ItemType Directory -Path $dir | Out-Null }
                    $out = [IO.File]::Create($part)
                    $src = New-Reader $ways[$p[5]]
                }
            }
            'C' {
                if ($skip) { continue }
                Read-File $src ([int64]$p[1]) $out
            }
            'Z' {
                if ($skip) { continue }
                Read-File $src ([int64]$p[1]) $null
                $left = [int64]$p[1]
                while ($left -gt 0) {
                    $n = [int][Math]::Min($left, [int64]$zero.Length)
                    $out.Write($zero, 0, $n)
                    $left -= $n
                }
            }
            'L' {
                if ($skip) { continue }
                $b = [Convert]::FromBase64String($p[1])
                Read-File $src $b.Length $null
                $out.Write($b, 0, $b.Length)
            }
            'E' {
                if ($skip) { continue }
                $out.Close()
                $out = $null
                if (-not (Test-Done $part $size $sha)) {
                    Remove-Item -LiteralPath $part -Force
                    Fail "$name came out wrong (a disk error?); the files before it are in place"
                }
                Move-Item -LiteralPath $part -Destination $dest -Force
                $written++
            }
        }
    }
    foreach ($name in $alts.Keys) {
        if (-not $done.ContainsKey($name) -and -not (Test-Skipped $name)) { Fail "$name`: none of the images found has it" }
    }
} finally {
    if ($out) { $out.Close() }
    foreach ($s in $streams.Values) { $s.Close() }
    Remove-Temps                    # once nothing has them open
}
foreach ($g in 'AVP2', 'PrimalHunt') {
    $save = Join-Path (Join-Path $here $g) 'Save'
    if (-not (Test-Path -LiteralPath $save)) { New-Item -ItemType Directory -Path $save | Out-Null }
}

# The registry, as the retail setups left it (linux-run-*.sh write the same
# values in their Wine prefix): AvP2's launcher, AVP2\AVP2.exe, reads its key's
# InstallDir and the 1.0.9.6 patch's "Update Command Line" (here the
# archive of its data, avp2src.rez, last in the rez stack); Primal Hunt's, PrimalHunt\PrimalHunt.exe,
# refuses to start without AvP2's InstallDir (the archives it plays on) and
# reads its own key's. Both are 32-bit programs, so they read HKLM\SOFTWARE
# through the 32-bit view (SOFTWARE\WOW6432Node on 64-bit Windows). Writing
# HKLM needs an administrator; run without one, that is skipped. Neither has
# a manifest, so UAC runs them with registry virtualization: their reads see
# HKCU\Software\Classes\VirtualStore\MACHINE\SOFTWARE\[WOW6432Node\]... first,
# and that per-user copy needs no administrator. Both get the same values.
# The legacy build only: the modern build's programs need none of these
# values (they find AvP2, the patch's data and each other beside them, M-8,
# and keep their options in launcher.ini, M-35), and nothing of the modern
# build writes to the registry (M-38): there, this writes nothing.
$modern = Test-Path -LiteralPath (Join-Path (Join-Path $here 'AVP2') 'AVP2Launcher.exe')
$keys = @(
    @('Monolith Productions\Aliens vs. Predator 2\1.0', (Join-Path $here 'AVP2'), '-rez avp2src.rez'),
    @('Third Law Interactive\Aliens versus Predator 2: Primal Hunt\1.0', (Join-Path $here 'PrimalHunt'), $null)
)
function Set-GameKeys($base, $prefix) {
    foreach ($e in $keys) {
        $k = $base.CreateSubKey($prefix + $e[0])
        if (-not $k) { throw "cannot create $($e[0])" }
        try {
            $k.SetValue('InstallDir', $e[1], [Microsoft.Win32.RegistryValueKind]::String)
            if ($e[2]) { $k.SetValue('Update Command Line', $e[2], [Microsoft.Win32.RegistryValueKind]::String) }
        } finally {
            $k.Close()
        }
    }
}
$machine = $false
$user = $false
if (-not $modern) {
try {
    $hklm = [Microsoft.Win32.RegistryKey]::OpenBaseKey([Microsoft.Win32.RegistryHive]::LocalMachine,
                                                       [Microsoft.Win32.RegistryView]::Registry32)
    try { Set-GameKeys $hklm 'SOFTWARE\'; $machine = $true } finally { $hklm.Close() }
} catch {
    $machine = $false            # not an administrator: the per-user copy only
}
$virtual = 'Software\Classes\VirtualStore\MACHINE\SOFTWARE\'
$view = [Microsoft.Win32.RegistryView]::Default
if ([Environment]::Is64BitOperatingSystem) {
    $virtual += 'WOW6432Node\'
    $view = [Microsoft.Win32.RegistryView]::Registry64   # as it is, from a 32-bit PowerShell too
}
try {
    $hkcu = [Microsoft.Win32.RegistryKey]::OpenBaseKey([Microsoft.Win32.RegistryHive]::CurrentUser, $view)
    try { Set-GameKeys $hkcu $virtual; $user = $true } finally { $hkcu.Close() }
} catch {
    $user = $false
}
}

Write-Host ''
Write-Host "done: $written files written, $kept already in place." -ForegroundColor Green
if ($skipped -contains 'PrimalHunt/') {
    Write-Host 'Start AvP2 with AVP2\AVP2.exe, or straight from its command file with windows-run.bat avp2.'
    Write-Host 'Primal Hunt is not installed: run windows-install.bat again with the image of its disc.'
} else {
    Write-Host 'Start AvP2 with AVP2\AVP2.exe and Primal Hunt with PrimalHunt\PrimalHunt.exe,'
    Write-Host 'or either straight from its command file with windows-run.bat avp2 / windows-run.bat ph.'
}
if ($modern) {
    # the modern build (docs/MODERN.md M-8): those two start the game directly
    Write-Host 'Their launchers are AVP2\AVP2Launcher.exe and PrimalHunt\PrimalHuntLauncher.exe.'
    Write-Host 'Nothing was written to the registry: the games need nothing there.'
} elseif ($machine) {
    Write-Host 'The games are registered for all users of this PC.'
} elseif ($user) {
    Write-Host 'The games are registered for this Windows user (to register them for all users,'
    Write-Host 'run windows-install.bat again as an administrator).'
} else {
    Write-Host 'Could not write the games into the registry: the launchers may not start.' -ForegroundColor Yellow
}
exit 0
