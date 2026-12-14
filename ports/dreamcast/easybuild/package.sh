#!/bin/bash
# Self-contained easy-builder zips (make easybuild-zips). usage: easybuild/package.sh [OUTDIR] | --list
#   OUTDIR/SonicUnleashedDC-Builder-Linux.zip    build-linux.sh (window: easybuild.py; else dialogs / CLI) + sonicdc-run.sh
#   OUTDIR/SonicUnleashedDC-Builder-Windows.zip  BUILD-WINDOWS.bat + SonicDCBuilder.ps1 (WinForms, WSL2 import)
# Both carry the same rootfs.tar.gz (easybuild/rootfs.py): an x86_64 Debian userland composed from THIS machine's files
# (dpkg file lists + ldd closure), /opt/toolchains (KOS, sh-elf, dc), ~/src tools, python + numpy/Pillow/rabbitizer, cdi4dc,
# and the port source snapshot (tracked working-tree files, so the zips follow the current code; no git or patches at
# build time). Never bundled: game data, extracted/converted assets, build outputs, tools/local (Metrowerks, wibo).
# --list: print the planned contents (host path TAB rootfs path) without copying (tests/easybuild).
set -euo pipefail
export PATH=$PATH:/usr/sbin:/sbin   # chroot
HERE=$(cd "$(dirname "$0")" && pwd)
DC=$(dirname "$HERE")
REPO=$(git -C "$DC" rev-parse --show-toplevel)
OUT=${1:-$DC/build-easy}
[ "$OUT" = --list ] || OUT=$(realpath -m "$OUT")
TMPL=$(mktemp)
trap 'rm -f "$TMPL"' EXIT
# source snapshot: tracked files as they are in the working tree (deleted ones skipped) + new not-yet-added files in the
# port's source directories
{
  git -C "$REPO" ls-files -z -c
  git -C "$REPO" ls-files -z -o --exclude-standard -- ports/dreamcast/easybuild ports/dreamcast/src ports/dreamcast/tools \
    ports/dreamcast/tests ports/dreamcast/assets/tools
} | (cd "$REPO" && while IFS= read -r -d '' f; do [ -f "$f" ] && printf '%s\0' "$f"; done) | sort -zu > "$TMPL"
if [ "$OUT" = --list ]; then
  EB_REPO=$REPO python3 "$HERE/rootfs.py" /nonexistent "$TMPL" --list
  exit 0
fi
ver="$(git -C "$REPO" rev-parse --short HEAD)$( [ -n "$(git -C "$REPO" status --porcelain -uno)" ] && echo -dirty)-$(date +%Y%m%d%H%M)"
ST=$OUT/stage
NICE=(ionice -c3 nice -n 10)
rm -rf "$ST"; mkdir -p "$ST"
echo "package: composing rootfs ($ver)"
EB_REPO=$REPO "${NICE[@]}" python3 "$HERE/rootfs.py" "$ST/rootfs" "$TMPL"
R=$ST/rootfs
install -m 755 "$HERE/sonicdc-build" "$R/usr/local/bin/sonicdc-build"
mkdir -p "$R/opt/sonicdc"; echo "$ver" > "$R/opt/sonicdc/VERSION"
# guard: nothing proprietary or generated may be in the image
bad=$(cd "$R" && find . \( -path ./proc -o -path ./sys -o -path ./dev \) -prune -o \( -ipath '*/tools/local/*' -o -iname 'mwccps2*' \
  -o -iname wibo -o -ipath '*/assets/extracted*' -o -ipath '*/assets/converted*' -o -ipath './opt/sonicdc/src/orig*' \
  -o -ipath './opt/sonicdc/src/ports/dreamcast/build*' -o -iname '*.iso' -o -iname '*.afs' -o -iname '*.sfd' -o -iname '*.adx' \
  -o -iname 'SLUS_*' -o -iname '*.irx' \) -print | head -5)
[ -z "$bad" ] || { echo "package: refusing, found: $bad" >&2; exit 1; }
# smoke test in the image itself (unprivileged namespace): every tool the build calls starts
if unshare -rm true 2>/dev/null; then
  unshare -rm sh -c "mount --rbind /dev '$R/dev' && mount --rbind /proc '$R/proc' && chroot '$R' /usr/bin/env -i HOME=/root \
    PATH=/usr/local/bin:/usr/bin:/bin LC_ALL=C.UTF-8 /bin/bash -c '. /opt/sonicdc/src/ports/dreamcast/env.sh && for t in make cc c++ g++ awk sed grep find xargs cmp tar gzip which cmake mkisofs \
    cdi4dc kos-cc kos-c++ kos-cmake sh-elf-gcc sh-elf-readelf flock ionice; do command -v \$t >/dev/null || { echo missing \$t; exit 1; }; done \
    && python3 -I -c \"import numpy, PIL\" && /root/src/venv/bin/python -c \"import rabbitizer; import clang.cindex as c; \
    c.Config.set_library_file(\\\"/usr/lib/llvm-19/lib/libclang-19.so\\\"); c.Index.create()\" && python3 -c \"import capstone, elftools\" \
    && /root/src/ffmpeg/inst/bin/ffmpeg -version >/dev/null && /root/src/pvrtex/pvrtex -h >/dev/null 2>&1; \
    /root/src/vgmstream/build/cli/vgmstream-cli -h >/dev/null 2>&1; echo smoke-ok'" 2>&1 | tee "$ST/smoke.txt"
  ! grep -q 'setlocale\|command not found' "$ST/smoke.txt" && grep -q smoke-ok "$ST/smoke.txt" || { echo "package: rootfs smoke test failed" >&2; exit 1; }
fi
echo "package: rootfs.tar.gz"
GZ=gzip; command -v pigz >/dev/null && GZ=pigz
(cd "$R" && "${NICE[@]}" tar --owner=0 --group=0 --numeric-owner --exclude=./proc/* --exclude=./sys/* --exclude=./dev/* -cf - .) \
  | "${NICE[@]}" $GZ -6 > "$ST/rootfs.tar.gz"
L=$ST/SonicUnleashedDC-Builder-Linux; W=$ST/SonicUnleashedDC-Builder-Windows
mkdir -p "$L/easybuild" "$W"
ln "$ST/rootfs.tar.gz" "$L/rootfs.tar.gz"; ln "$ST/rootfs.tar.gz" "$W/rootfs.tar.gz"
install -m 755 "$HERE/bundle-linux.sh" "$L/build-linux.sh"; install -m 755 "$HERE/sonicdc-run.sh" "$L/sonicdc-run.sh"
install -m 644 "$HERE/easybuild.py" "$HERE/isoread.py" "$L/easybuild/"
install -m 644 "$HERE/bundle-windows.bat" "$W/BUILD-WINDOWS.bat"; install -m 644 "$HERE/SonicDCBuilder.ps1" "$W/SonicDCBuilder.ps1"
echo "$ver" > "$L/VERSION.txt"; printf '%s\r\n' "$ver" > "$W/VERSION.txt"
cat > "$L/README.txt" <<'EOF'
Sonic Unleashed for Dreamcast - make your own disc (Linux, x86_64)

You need: your own Sonic Unleashed PS2 disc as an ISO file or a folder, about 45 GB free space, and many hours.
Everything else (compilers, Dreamcast toolchain, converters) is inside this folder. Nothing is downloaded.

1. Double-click build-linux.sh (or run it in a terminal).
2. Pick your ISO file or game folder, then "Make GDI" (emulators / GDEMU) or "Make CDI" (burn a CD-R).
   Leave "Include developer debug tools (slower)" unchecked for the normal disc.
3. Wait for "Done!", then "Open folder". The disc is in UnleashedDC-disc in your home folder.

Command line: ./build-linux.sh --iso game.iso --gdi   (or --folder DIR, --cdi; --out DIR, --work DIR, --jobs N)
The window needs python3 with tkinter (e.g. sudo apt install python3-tk); without it you get simple questions instead.
The build runs in an isolated copy of its tools (user namespaces). If your system blocks them, the script tells you what
to do (install bubblewrap, or run with sudo).
EOF
cat > "$W/README.txt" <<'EOF'
Sonic Unleashed for Dreamcast - make your own disc (Windows 10 2004+ / Windows 11, 64-bit)

You need: your own Sonic Unleashed PS2 disc as an ISO file or a folder, about 45 GB free space on C:, and many hours.
Everything else is inside this folder. Nothing is downloaded (except WSL itself, from Microsoft, if Windows lacks it).

1. Unzip the whole zip (right click, Extract All). Double-click BUILD-WINDOWS.bat.
2. If the window asks for WSL: click "Install WSL", allow it, restart the PC, and double-click BUILD-WINDOWS.bat again.
3. Pick your ISO file or game folder, then "Make GDI" (emulators / GDEMU) or "Make CDI" (burn a CD-R).
   Leave "Include developer debug tools (slower)" unchecked for the normal disc.
   The first start installs the build tools into WSL as "SonicDCBuilder" (a few minutes).
4. Wait for "Done!", then "Open folder". The disc is in UnleashedDC-disc in your user folder.

Remove the build tools afterwards (frees the disk space): open PowerShell and type  wsl --unregister SonicDCBuilder
EOF
sed -i 's/$/\r/' "$W/README.txt"
rm -f "$OUT/SonicUnleashedDC-Builder-Linux.zip" "$OUT/SonicUnleashedDC-Builder-Windows.zip"
echo "package: zips"
(cd "$ST" && "${NICE[@]}" zip -q -r -X -n .gz "$OUT/SonicUnleashedDC-Builder-Linux.zip" SonicUnleashedDC-Builder-Linux \
  && "${NICE[@]}" zip -q -r -X -n .gz "$OUT/SonicUnleashedDC-Builder-Windows.zip" SonicUnleashedDC-Builder-Windows)
rm -rf "$R"
ls -l "$OUT"/SonicUnleashedDC-Builder-*.zip
