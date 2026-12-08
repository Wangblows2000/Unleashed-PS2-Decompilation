#!/bin/sh
# Float results read in a later delay slot (tools/mips2c.py f0_read_after; docs/COMPATIBILITY.md).
# MIPS runs a branch's / call's delay slot before it takes effect, so `jalr t9; nop; jal func_001EC4E0; mov.s $f12, $f0`
# hands the first call's f0 to the second. mips2c stopped its f0 scan at the next branch without looking at the slot:
# the call was emitted with a u32 return and f0 kept a stale value. MAutoSave func_004FAB60 thus subtracted 0.0 (the
# `mtc1 zero, $f0` before the call) from the card-access message timer every frame: the 0.5 s message never closed
# and AUTO_LOAD (mode 18) never ended (emulator: SM 0x0139c140 timer 0.5 constant from field 900; poking it to 0
# advanced the state machine in one field).
# usage, from ports/dreamcast:   sh tests/vmu/f0ds/run.sh [MIPS2C.py]   (default tools/mips2c.py)
#  1 unit: f0_read_after() on 7 asm snippets (slot of jal / beqz / b, read after the next call, slot writes f0)
#  2 corpus: every call site of the translated asm (decomp asm fallbacks + build/game/bin2asm) whose f0 result is read
#    in a later delay slot is typed f32 (b13 tree: 558 sites, 535 in translated units, 263 functions)
#  3 generator (when build/game/mips2c exists): the FAB60 dt call is emitted with an f32 return
# Exit status 0 = all checks pass.
set -u
cd "$(dirname "$0")/../../.."
M=${1:-tools/mips2c.py}; T=tests/vmu/f0ds; fail=0
python3 $T/unit.py $M > /dev/null && echo "PASS unit: f0_read_after sees reads in the next delay slot" || { python3 $T/unit.py $M; echo "FAIL unit"; fail=1; }
if tools/memguard.sh 1500 python3 $T/scan.py $M > /tmp/f0ds_scan.$$ 2>&1; then echo "PASS corpus: $(head -1 /tmp/f0ds_scan.$$)"
else echo "FAIL corpus: $(head -1 /tmp/f0ds_scan.$$)"; fail=1; fi
rm -f /tmp/f0ds_scan.$$
G=build/game/mips2c/t125_func_004FAB60.cpp
if [ -f $G ]; then
  if awk '/f0 = \(\(MIPS_FN_F\)\(mips_resolve/ { f = NR } /func_001EC4E0/ { if (f && NR - f <= 6) ok = 1 } END { exit !ok }' $G
  then echo "PASS generator: $G dt call returns f32"
  else echo "FAIL generator: $G dt call still u32 (rebuild with the patched mips2c?)"; fail=1; fi
fi
exit $fail
