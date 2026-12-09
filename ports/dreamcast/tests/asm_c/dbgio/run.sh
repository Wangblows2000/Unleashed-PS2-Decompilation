#!/bin/sh
# Console-wedge test of src/platform/dc_dbgio.c in flycast (FIFO harness): tests/asm_c/dbgio/run.sh [OUT_DIR]
# Builds tests/asm_c/dbgio/dbgio_stress.c twice (light: one small KOS ELF each) and runs both through
# tools/input/run_script.py, one at a time. dc_scif must PASS tests/asm_c/dbgio/check.py, including the abort tail
# (text queued just before abort() is on the line: -Wl,--wrap=arch_abort as in the Makefile); controls that must FAIL:
# dc_scif linked without the wrap (the tail is cut: the console really is asynchronous) and KOS's scif (wedges).
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../../.." && pwd); cd "$PORT"
. ./env.sh >/dev/null 2>&1
O=${1:-build-sh4/dbgio}; mkdir -p $O
CF="$KOS_CFLAGS -Isrc -Wall -O2"
kos-cc $CF -DUSE_DC_DBGIO -o $O/stress_dc.elf $T/dbgio_stress.c src/platform/dc_dbgio.c -Wl,--wrap=arch_abort -Wl,--wrap=arch_reboot
kos-cc $CF -DUSE_DC_DBGIO -o $O/stress_dcnowrap.elf $T/dbgio_stress.c src/platform/dc_dbgio.c
kos-cc $CF -o $O/stress_kos.elf $T/dbgio_stress.c
NL=$(sed -n 's/^#define NLINES \([0-9]*\).*/\1/p' $T/dbgio_stress.c); NT=$(sed -n 's/^#define NTAIL \([0-9]*\).*/\1/p' $T/dbgio_stress.c)
r=0
for v in dc dcnowrap kos; do
  python3 tools/input/run_script.py $T/stress.pad $O/stress_$v.elf --out $O/run_$v --wall 240 > $O/run_$v.log 2>&1 || true
  grep -E '^RESULT' $O/run_$v.log | sed "s/^/$v harness: /"
  case $v in dc*) X=$NT;; *) X=;; esac
  if python3 $T/check.py $O/run_$v/serial.txt $NL $X > $O/check_$v.txt; then res=PASS; else res=FAIL; fi
  sed "s/^/$v /" $O/check_$v.txt
  case $v:$res in dc:PASS|dcnowrap:FAIL|kos:FAIL) ;; *) r=1;; esac
done
[ $r = 0 ] && echo "dbgio test: dc_scif survives with its abort tail; without the wrap the tail is cut, KOS scif wedges: PASS" || echo "dbgio test: FAIL"
exit $r
