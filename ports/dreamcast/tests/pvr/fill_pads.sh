#!/bin/sh
# Pads that capture PVR scenes for tools/prof/pvr_fill.c: fill_pads.sh OUTDIR -> fill_{tut,dr,n3c}.pad
# Every "png NAME" of an existing pad becomes "option dcport_tadump=NAME" (NAME.tad in the run directory; needs a core with
# tools/flycast/0007-ta-dump.patch: FLYCAST_DIR), at most two PNGs stay. Runs: python3 tools/input/run_script.py PAD GDI --out DIR
set -e
cd "$(dirname "$0")/../.."; O=${1:?OUTDIR}; mkdir -p "$O"; O=$(cd "$O" && pwd)
dump() { sed -E "s/^png ($1)\$/option dcport_tadump=\\1\npng \\1/; t; s/^png (.*)\$/option dcport_tadump=\\1/"; }
{ sed "s#^include #include $PWD/tests/input/game/#" tests/input/game/vis_chip_tut.pad | sed '/^png tut_run_b/q'; echo wait 60; echo release; echo end; } | dump 'chip_talk_b|tut_run_a' > "$O/fill_tut.pad"
python3 tests/stage/stage_pad.py 0x18 --run-fields 900 | dump 'run_05s|run_10s' > "$O/fill_dr.pad"
python3 tests/stage/stage_pad.py 0x3C --run-fields 900 | dump 'run_05s|run_10s' > "$O/fill_n3c.pad"
