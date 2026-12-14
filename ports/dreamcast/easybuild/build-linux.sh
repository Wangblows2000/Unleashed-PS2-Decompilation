#!/usr/bin/env bash
# Double-click (run in terminal) or: ./build-linux.sh [easybuild.py options]
cd "$(dirname "$0")" || exit 1
if ! command -v python3 >/dev/null; then
  echo "Python 3 is missing. Install it (e.g. sudo apt install python3 python3-tk) and run this again."; read -r -p "Press Enter"; exit 1
fi
if [ $# -eq 0 ] && ! python3 -c 'import tkinter' 2>/dev/null; then
  echo "The window needs tkinter: sudo apt install python3-tk  (or use the command line: ./build-linux.sh --iso game.iso --gdi)"; read -r -p "Press Enter"; exit 1
fi
python3 easybuild.py "$@"; rc=$?
[ $rc -ne 0 ] && [ -t 0 ] && read -r -p "Failed. Press Enter"
exit $rc
