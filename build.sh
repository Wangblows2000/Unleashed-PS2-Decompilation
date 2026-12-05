#!/usr/bin/env bash
# Easy build for the Sonic Unleashed (PS2, SLUS-21846) matching decompilation.
#
# Usage:   ./build.sh [OPTIONS] <game.iso | extracted-disc-folder>
#          (or drag the ISO / folder onto this script; with no argument it asks for a path)
#
# What it does:
#   1. Copies the game files the project needs from your disc image into orig/ (never modified, never committed).
#   2. Checks every file against the SHA-256 values in config/executables.json.
#   3. Downloads the toolchain (wibo + Metrowerks mwccps2) into tools/local/ if missing.
#   4. Compiles one known function and compares it with your disc's bytes (smoke test).
#      --verify-all recompiles and re-checks every recorded match instead (slow: hours).
#   5. Copies the source tree into ./SonicUnleashedPS2-src in the directory you ran the script from.
#
# Options: --verify-all   full re-verification of all matches
#          --skip-verify  no compiling at all (only extract, check and copy the source)
#          --out DIR      output directory (default: ./SonicUnleashedPS2-src)
#
# Needs: bash, python3 (3.7+), tar, xz, and curl or wget (only if tools/local/ is missing).
# ISO extraction uses the first tool found: 7z/7za/7zz, bsdtar, xorriso, isoinfo, then a loop mount
# (udisksctl without root, or sudo mount). Raw .bin/.cue images must be converted to .iso first (e.g. bchunk).
# Only x86-64 Linux is supported (wibo is an x86-64 binary).
set -eu
umask 022

REPO="$(cd "$(dirname "$0")" && pwd)"
RUN_DIR="$(pwd)"
OUT="$RUN_DIR/SonicUnleashedPS2-src"
MODE=smoke
SRC_PATH=""

say()  { printf '\n== %s\n' "$*"; }
die()  { printf '\nERROR: %s\n' "$*" >&2; pause_exit 1; }
pause_exit() {   # keep a double-clicked terminal window open long enough to read the result
    if [ -t 0 ] && [ -z "${BUILD_NO_PAUSE:-}" ]; then printf '\nPress Enter to close.'; read -r _ || true; fi
    exit "$1"
}
have() { command -v "$1" >/dev/null 2>&1; }

pkg_hint() {   # pkg_hint <debian-pkg> <fedora-pkg> <arch-pkg> <suse-pkg>
    if have apt-get; then echo "sudo apt-get install $1"
    elif have dnf; then echo "sudo dnf install $2"
    elif have yum; then echo "sudo yum install $2"
    elif have pacman; then echo "sudo pacman -S $3"
    elif have zypper; then echo "sudo zypper install $4"
    else echo "install: $1"; fi
}

while [ $# -gt 0 ]; do
    case "$1" in
        --verify-all) MODE=all ;;
        --skip-verify) MODE=none ;;
        --out) shift; [ $# -gt 0 ] || die "--out needs a directory"; OUT="$1" ;;
        --out=*) OUT="${1#--out=}" ;;
        -h|--help) sed -n '2,24p' "$0"; exit 0 ;;
        *) SRC_PATH="$1" ;;
    esac
    shift
done
case "$OUT" in /*) ;; *) OUT="$RUN_DIR/$OUT" ;; esac

if [ -z "$SRC_PATH" ]; then
    if [ -f "$REPO/orig/SLUS_218.46" ]; then
        echo "No disc given; using the files already in orig/."
    else
        printf 'Drag the game ISO or extracted disc folder here and press Enter:\n> '
        read -r SRC_PATH || die "no input"
        # file managers paste quoted or file:// paths
        SRC_PATH="${SRC_PATH#file://}"; SRC_PATH="${SRC_PATH%\"}"; SRC_PATH="${SRC_PATH#\"}"
        SRC_PATH="${SRC_PATH%\'}"; SRC_PATH="${SRC_PATH#\'}"; SRC_PATH="${SRC_PATH%"${SRC_PATH##*[![:space:]]}"}"
        SRC_PATH="$(printf '%b' "${SRC_PATH//%/\\x}")"   # decode %20 etc.
    fi
fi

# ---------- 0. basic tools ----------
[ "$(uname -m)" = x86_64 ] || die "x86-64 Linux is required (found $(uname -m))."
PY=""
for p in python3 python3.12 python3.11 python3.10 python3.9 python3.8 python3.7 python; do
    if have "$p" && "$p" -c 'import sys; sys.exit(0 if sys.version_info >= (3, 7) else 1)' 2>/dev/null; then PY="$p"; break; fi
done
[ -n "$PY" ] || die "Python 3.7 or newer not found. $(pkg_hint python3 python3 python python3)"

# ---------- 1. copy game files into orig/ ----------
WORK=""
cleanup() {
    if [ -n "${MNT_DEV:-}" ]; then udisksctl unmount -b "$MNT_DEV" >/dev/null 2>&1 || true; udisksctl loop-delete -b "$MNT_DEV" >/dev/null 2>&1 || true; fi
    if [ -n "${SUDO_MNT:-}" ]; then sudo umount "$SUDO_MNT" >/dev/null 2>&1 || true; fi
    [ -z "$WORK" ] || rm -rf "$WORK"
}
trap cleanup EXIT

extract_iso() {   # extract_iso <iso> <dir>: only the paths the project needs
    iso="$1"; d="$2"
    if have 7z || have 7za || have 7zz; then
        z=7z; have 7z || { have 7za && z=7za; } || z=7zz
        "$z" x -y -o"$d" "$iso" SLUS_218.46 SYSTEM.CNF 'PS2ROOT/BIN/*' 'PS2ROOT/MODULES/*' >/dev/null && return 0
        "$z" x -y -o"$d" "$iso" >/dev/null && return 0                       # case/version-suffix fallback
    fi
    if have bsdtar; then
        bsdtar -xf "$iso" -C "$d" && return 0
    fi
    if have xorriso; then
        xorriso -osirrox on -indev "$iso" -extract / "$d" >/dev/null 2>&1 && { chmod -R u+w "$d"; return 0; }
    fi
    if have isoinfo; then
        isoinfo -i "$iso" -f | while IFS= read -r f; do
            case "$(printf '%s' "$f" | tr a-z A-Z)" in
                /SLUS_218.46*|/SYSTEM.CNF*|/PS2ROOT/BIN/*.BIN*|/PS2ROOT/MODULES/*.*)
                    o="$d/${f%;*}"; mkdir -p "$(dirname "$o")"; isoinfo -i "$iso" -x "$f" > "$o" ;;
            esac
        done
        [ -n "$(ls -A "$d" 2>/dev/null)" ] && return 0
    fi
    if have udisksctl; then   # mount without root on most desktops
        MNT_DEV="$(udisksctl loop-setup -r -f "$iso" 2>/dev/null | sed -n 's/.* as \(\/dev\/[^ .]*\).*/\1/p')"
        if [ -n "$MNT_DEV" ]; then
            sleep 1
            m="$(udisksctl mount -b "$MNT_DEV" 2>/dev/null | sed -n 's/.* at \(.*\)$/\1/p')"
            [ -z "$m" ] || { cp -r "$m"/. "$d"/ && return 0; }
        fi
    fi
    if have sudo && have mount; then
        SUDO_MNT="$WORK/mnt"; mkdir -p "$SUDO_MNT"
        echo "Mounting the ISO needs root (no extractor found):"
        sudo mount -o loop,ro "$iso" "$SUDO_MNT" && { cp -r "$SUDO_MNT"/. "$d"/; return 0; }
    fi
    return 1
}

find_one() {   # find_one <root> <relative path>: case-insensitive, ignores ISO ';1' suffixes
    root="$1"; rel="$2"
    find "$root" -type f 2>/dev/null | while IFS= read -r f; do
        r="${f#"$root"/}"; r="${r%;*}"
        if [ "$(printf '%s' "$r" | tr a-z A-Z)" = "$(printf '%s' "$rel" | tr a-z A-Z)" ]; then printf '%s\n' "$f"; break; fi
    done
}

if [ -n "$SRC_PATH" ]; then
    [ -e "$SRC_PATH" ] || die "not found: $SRC_PATH"
    WORK="$(mktemp -d "${TMPDIR:-/tmp}/su-build.XXXXXX")"
    if [ -d "$SRC_PATH" ]; then
        DISC="$(cd "$SRC_PATH" && pwd)"
        # accept the disc root, or a folder one level above it
        if [ -z "$(find_one "$DISC" SLUS_218.46)" ]; then
            sub="$(find "$DISC" -maxdepth 2 -iname 'SLUS_218.46*' -type f 2>/dev/null | head -n 1)"
            [ -z "$sub" ] || DISC="$(dirname "$sub")"
        fi
    else
        case "$(printf '%s' "$SRC_PATH" | tr A-Z a-z)" in
            *.bin|*.cue|*.img|*.mdf|*.nrg) echo "Note: $SRC_PATH may not be a plain ISO 9660 image; trying anyway." ;;
        esac
        say "Extracting the disc image"
        mkdir -p "$WORK/disc"
        extract_iso "$SRC_PATH" "$WORK/disc" || die "could not extract the ISO. Install one of: $(pkg_hint p7zip-full p7zip-plugins p7zip p7zip-full)  or  $(pkg_hint libarchive-tools bsdtar libarchive bsdtar)"
        DISC="$WORK/disc"
    fi

    say "Copying game files into orig/"
    mkdir -p "$REPO/orig"
    LIST="$("$PY" - "$REPO/config/executables.json" <<'EOF'
import json, sys
d = json.load(open(sys.argv[1]))
print(d['main']['filename'] or 'SLUS_218.46')
print('SYSTEM.CNF')
for k in ('overlays', 'iop_modules'):
    for e in d[k]:
        print(e['filename'])
EOF
)"
    printf '%s\n' "$LIST" | while IFS= read -r rel; do
        [ -n "$rel" ] || continue
        f="$(find_one "$DISC" "$rel")"
        if [ -z "$f" ]; then echo "  missing on disc: $rel"; continue; fi
        mkdir -p "$REPO/orig/$(dirname "$rel")"
        cp "$f" "$REPO/orig/$rel"; chmod u+w "$REPO/orig/$rel"
    done
fi

# ---------- 2. verify hashes ----------
say "Checking files against config/executables.json"
"$PY" - "$REPO" <<'EOF' || die "your disc files do not match the expected NTSC-U release (SLUS-21846). See above."
import hashlib, json, os, sys
repo = sys.argv[1]
d = json.load(open(os.path.join(repo, 'config/executables.json')))
items = [(d['main']['filename'] or 'SLUS_218.46', d['main']['sha256'], True)]
items += [(e['filename'], e['sha256'], k == 'overlays') for k in ('overlays', 'iop_modules') for e in d[k]]
bad = 0
for rel, want, needed in items:
    p = os.path.join(repo, 'orig', rel)
    if not os.path.isfile(p):
        print('  MISSING  %s' % rel); bad += needed; continue
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    ok = h.hexdigest() == want
    print('  %-8s %s' % ('ok' if ok else 'WRONG', rel)); bad += (not ok) and needed
sys.exit(1 if bad else 0)
EOF

# ---------- 3. toolchain ----------
if [ "$MODE" != none ]; then
    if [ -x "$REPO/tools/local/wibo" ] && { ls -d "$REPO"/tools/local/mwcps2/mwcps2-3.0.1b210* >/dev/null 2>&1 \
       || ls -d "$REPO"/tools/local/mwcps2/ps2_compilers/mwcps2-3.0.1b210* >/dev/null 2>&1; }; then
        echo "Toolchain already present in tools/local/."
    else
        say "Downloading the toolchain (wibo + Metrowerks mwccps2)"
        have tar || die "tar not found. $(pkg_hint tar tar tar tar)"
        have xz || die "xz not found. $(pkg_hint xz-utils xz xz xz)"
        SHIM=""
        if ! have curl; then   # older systems: map the curl calls of fetch_mw_compilers.sh onto wget
            have wget || die "neither curl nor wget found. $(pkg_hint curl curl curl curl)"
            SHIM="$(mktemp -d "${TMPDIR:-/tmp}/su-shim.XXXXXX")"
            cat > "$SHIM/curl" <<'EOF'
#!/bin/sh
out=""; url=""
while [ $# -gt 0 ]; do case "$1" in -o) shift; out="$1" ;; -*) ;; *) url="$1" ;; esac; shift; done
if [ -n "$out" ]; then exec wget -q -O "$out" "$url"; else exec wget -q -O - "$url"; fi
EOF
            chmod +x "$SHIM/curl"
        fi
        PATH="${SHIM:+$SHIM:}$PATH" bash "$REPO/tools/scripts/fetch_mw_compilers.sh" >/dev/null \
            || die "toolchain download failed (network or GitHub unreachable)."
        [ -z "$SHIM" ] || rm -rf "$SHIM"
    fi
fi

# ---------- 4. verify ----------
cd "$REPO"
case "$MODE" in
    smoke)
        say "Smoke test: compiling one function and comparing it with your disc"
        "$PY" tools/scripts/match_function.py src/gameplay/s12x_func_000E4BD0.cpp 0x000E4BD0 48 \
            | tail -n 1 | grep -E 'EXACT|NORMALIZED' \
            || die "the compiler did not reproduce the test function (check tools/local/ and python3)."
        ;;
    all)
        say "Re-verifying every recorded match (this takes hours)"
        "$PY" -m unittest discover -s tests || die "some matches failed to verify; see the output above."
        ;;
    none) echo "Verification skipped." ;;
esac

# ---------- 5. export the source ----------
say "Writing the source to $OUT"
mkdir -p "$OUT"
for d in src include config docs; do
    [ -d "$REPO/$d" ] && cp -r "$REPO/$d" "$OUT/"
done
cp "$REPO/README.md" "$OUT/" 2>/dev/null || true
n="$(find "$OUT/src" -type f \( -name '*.c' -o -name '*.cpp' \) | wc -l)"
echo "Done: $n source files in $OUT"
echo "Game files are in $REPO/orig/ (local only; do not share or commit them)."
pause_exit 0
