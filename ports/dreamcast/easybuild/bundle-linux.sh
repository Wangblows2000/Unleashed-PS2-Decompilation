#!/usr/bin/env bash
# Sonic Unleashed for Dreamcast - easy builder (self-contained zip). Double-click (run in terminal), or from a terminal:
#   ./build-linux.sh                         window (needs python3 + tkinter; else simple dialogs / questions)
#   ./build-linux.sh --iso game.iso --gdi    command line (or --folder DIR, --cdi, --debug-tools, --out DIR, --jobs N)
# Everything the build uses is inside this folder (rootfs.tar.gz); you only supply your own PS2 game.
cd "$(dirname "$0")" || exit 1
pause() { [ -t 0 ] && read -r -p "$1"; }
if [ $# -gt 0 ]; then ./sonicdc-run.sh "$@"; rc=$?; [ $rc -ne 0 ] && pause "Failed. Press Enter"; exit $rc; fi
if [ -n "$DISPLAY$WAYLAND_DISPLAY" ] && command -v python3 >/dev/null && python3 -c 'import tkinter' 2>/dev/null; then
  exec python3 easybuild/easybuild.py
fi
src=; kind=
if [ -n "$DISPLAY$WAYLAND_DISPLAY" ] && command -v zenity >/dev/null; then
  src=$(zenity --file-selection --title='Pick YOUR Sonic Unleashed PS2 ISO file (Cancel: pick the game folder instead)' 2>/dev/null) ||
    src=$(zenity --file-selection --directory --title='Pick the Sonic Unleashed PS2 game folder' 2>/dev/null) || exit 1
  kind=$(zenity --list --radiolist --title='Disc type' --column=' ' --column=Disc --column=Use \
    TRUE GDI 'best for emulators / GDEMU' FALSE CDI 'burn a CD-R' --print-column=2 2>/dev/null) || exit 1
else
  echo "Sonic Unleashed for Dreamcast - easy builder"
  read -r -p "Path to YOUR Sonic Unleashed PS2 ISO file or game folder: " src
  read -r -p "Disc type: g = GDI (emulators / GDEMU), c = CDI (burn a CD-R) [g]: " k
  case "$k" in c|C|cdi|CDI) kind=CDI;; *) kind=GDI;; esac
fi
src=${src/#\~/$HOME}
[ -e "$src" ] || { echo "Not found: $src"; pause "Press Enter"; exit 1; }
opt=--iso; [ -d "$src" ] && opt=--folder
k=--gdi; [ "$kind" = CDI ] && k=--cdi
./sonicdc-run.sh $opt "$src" $k; rc=$?
[ $rc -eq 0 ] && echo "Done! Your disc is in: $HOME/UnleashedDC-disc"
pause "Press Enter"
exit $rc
