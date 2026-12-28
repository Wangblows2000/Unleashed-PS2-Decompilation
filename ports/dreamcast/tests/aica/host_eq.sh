#!/bin/bash
# Audio data-path identity on the host: tests/aica/host_eq.sh OLD_DIR NEW_DIR [SEEDS]
#   OLD_DIR / NEW_DIR: two ports/dreamcast trees (e.g. a `git archive` of the base and the working tree).
#   1. host_upload_eq.c: the AICA sound-RAM write stream of sceSdVoiceTrans (src/aica/aica_sd.c) -- every G2 write and
#      spu_memload in order, sound RAM, wave records, stats.
#   2. host_sifcopy_eq.c: the EE mirror after every SNDFI status-block SIF copy (src/aica/iop_env.c sif_copy).
#   3. host_dtx_eq.c: the DTX work area after every DTX packet (src/platform/dc_rna.c; its movca.l line store as a
#      plain store on the host).
#   4. host_iop_tick.c: IOP timer ticks and threads (src/aica/iop_env.c) on POSIX threads: timing and ordering checks
#      that the base and the new tree must both pass (scheduling differs run to run, so no output comparison).
#   5. host_param_eq.c: every G2 register write that changes something of the SPU2 parameter path (volumes, pitch, ADSR, KON / KOFF, stream
#      level / rate) for a seeded stream of calls.
#   Each built from both trees; outputs must be identical per seed. Mutants of the new tree must differ.
set -e
T=$(cd "$(dirname "$0")" && pwd); A=$(realpath "$1"); B=$(realpath "$2"); SEEDS=${3:-"1 2 3"}
O=$(mktemp -d); trap 'rm -rf $O' EXIT
up() { cc -O1 -w -I$T/hoststub -I$2/src/aica -DAICA_SD_SRC="\"$1\"" $T/host_upload_eq.c -lm -o $3; }
sx() { awk '/^#define SH_MIN/{p=1} /^IMP\(sifman_7\)/{p=0} p' "$1" > $2.c
       grep -q 'static void sif_copy(' $2.c || { echo "sif_copy not found in $1"; exit 1; }
       cc -O1 -w -DSIFCOPY_SRC="\"$2.c\"" $T/host_sifcopy_eq.c -o $2; }
dx() { sed 's/register uint32_t z __asm__("r0") = 0;/uint32_t z = 0;/; s/__asm__ __volatile__("movca.l r0,@%1" : : "z"(z), "r"(d) : "memory");/d[0] = z;/' "$1" > $3.c
       grep -q __asm__ $3.c && { echo "movca.l line not replaced in $1"; exit 1; }
       cc -O1 -w -I$T/hoststub -I$2/src -I$2/src/platform -DRNA_SRC="\"$3.c\"" $T/host_dtx_eq.c -o $3; }
up $A/src/aica/aica_sd.c $A $O/ua; up $B/src/aica/aica_sd.c $B $O/ub
pm() { cc -O1 -w -I$T/hoststub -I$2/src/aica -DAICA_SD_SRC="\"$1\"" $T/host_param_eq.c -lm -o $3; }   # parameter path: G2 register writes
pm $A/src/aica/aica_sd.c $A $O/pa; pm $B/src/aica/aica_sd.c $B $O/pb
dx $A/src/platform/dc_rna.c $A $O/da; dx $B/src/platform/dc_rna.c $B $O/db
sx $A/src/aica/iop_env.c $O/sa; sx $B/src/aica/iop_env.c $O/sb
ti() { cc -O1 -w -pthread -I$T/hoststub_iop -DIOP_SRC="\"$1\"" $T/host_iop_tick.c -o $2; }
mu() { python3 -c 'import sys; s = open(sys.argv[1]).read(); a = sys.argv[2].replace("\\n", "\n"); b = sys.argv[3].replace("\\n", "\n")
if s.count(a) != 1: sys.exit("mutant anchor not found: " + a[:60])
open(sys.argv[4], "w").write(s.replace(a, b))' "$@"; }
r=0
for x in A:$A B:$B; do
  ti ${x#*:}/src/aica/iop_env.c $O/ti
  if timeout 120 $O/ti > /dev/null 2> $O/e; then echo "iop_tick ${x%%:*}: $(tail -1 $O/e | sed 's/^host_iop_tick: //')"; else echo "iop_tick ${x%%:*}: $(cat $O/e)"; r=1; fi
done
sed -n '/^static uint64_t us_to_clock/,/^}/p; /^static void clock_to_us/,/^}/p' $B/src/aica/iop_env.c > $O/clk.inc
cc -O2 -w -DCLK_SRC="\"$O/clk.inc\"" $T/host_iop_clock.c -o $O/clk; $O/clk || r=1
for s in $SEEDS; do
  if d=$(cmp <($O/pa 200000 $s 2>/dev/null | grep changes) <($O/pb 200000 $s 2> $O/e | grep changes) 2>&1); then echo "params seed $s: identical ($(cat $O/e | sed 's/^host_param_eq: //'))"
  else echo "params seed $s: DIFFER: $d"; r=1; fi
  if d=$(cmp <($O/ua 3000 $s 2>/dev/null) <($O/ub 3000 $s 2> $O/e) 2>&1); then echo "voice_trans seed $s: identical ($(cat $O/e | sed 's/^host_upload_eq: //'))"
  else echo "voice_trans seed $s: DIFFER: $d"; r=1; fi
  if d=$(cmp <($O/sa 20000 $s 2>/dev/null) <($O/sb 20000 $s 2> $O/e) 2>&1); then echo "sif_copy seed $s: identical ($(cat $O/e | sed 's/^host_sifcopy_eq: //'))"
  else echo "sif_copy seed $s: DIFFER: $d"; r=1; fi
  if d=$(cmp <($O/da 20000 $s 2>/dev/null) <($O/db 20000 $s 2> $O/e) 2>&1); then echo "dtx seed $s: identical ($(cat $O/e | sed 's/^host_dtx_eq: //'))"
  else echo "dtx seed $s: DIFFER: $d"; r=1; fi
done
# mutants of B: the block copy shifted by one byte; one marked group never copied
mkdir -p $O/m/src/aica $O/m/src/platform; cp $B/src/platform/dc_hwwatch.h $O/m/src/platform/
sed 's/memcpy(o + j \* 14, blk + 2, 14)/memcpy(o + j * 14, blk + 1, 14)/; s/u16a \*)(blk + 2)/u16a *)(blk + 1)/' $B/src/aica/aica_sd.c > $O/m/src/aica/aica_sd.c
cp $B/src/aica/*.h $O/m/src/aica/
cmp -s $O/m/src/aica/aica_sd.c $B/src/aica/aica_sd.c && { echo "mutant 1 anchor not found"; exit 1; }
up $O/m/src/aica/aica_sd.c $O/m $O/um
if cmp -s <($O/ua 3000 1 2>/dev/null) <($O/um 3000 1 2>/dev/null); then echo "mutant 1 IDENTICAL: test too weak"; r=1; else echo "mutant 1 differs as required"; fi
sed 's/if (!dm\[j\]) continue;/if (!dm[j] || j == 5) continue;/' $B/src/aica/iop_env.c > $O/m/iop_env.c
cmp -s $O/m/iop_env.c $B/src/aica/iop_env.c && { echo "mutant 2 anchor not found"; exit 1; }
sx $O/m/iop_env.c $O/sm
if cmp -s <($O/sa 20000 1 2>/dev/null) <($O/sm 20000 1 2>/dev/null); then echo "mutant 2 IDENTICAL: test too weak"; r=1; else echo "mutant 2 differs as required"; fi
# mutants of the DTX reply clear: the last reply's entries not counted in its extent; the EE packet's extent not cleared
for m in 3 4; do
  if [ $m = 3 ]; then sed 's/        D->ext = 0x10 + rcount \* 16;/        D->ext = 0x10;/' $B/src/platform/dc_rna.c > $O/m/dc_rna.c
  else sed 's/uint32_t z = n > nmax ? dl : 0x10 + n \* 16;/uint32_t z = 0;/' $B/src/platform/dc_rna.c > $O/m/dc_rna.c; fi
  cmp -s $O/m/dc_rna.c $B/src/platform/dc_rna.c && { echo "mutant $m anchor not found"; exit 1; }
  dx $O/m/dc_rna.c $B $O/dm
  if cmp -s <($O/da 20000 1 2>/dev/null) <($O/dm 20000 1 2>/dev/null); then echo "mutant $m IDENTICAL: test too weak"; r=1; else echo "mutant $m differs as required"; fi
done
# mutants of the tick duty: SleepThread not running the due ticks; DelayThread not running them; the duty kept by a
# returned thread; the duty holder waiting at its own priority
cp $B/src/aica/*.h $O/m/src/aica/ 2>/dev/null; mkdir -p $O/m/src/mem; cp $B/src/mem/dc_vmem.h $O/m/src/mem/
for m in 5 6 7 8; do
  case $m in
  5) mu $B/src/aica/iop_env.c '        cur_tid = me;\n        ticks_due();\n        if (sem_trywait' '        cur_tid = me;\n        if (sem_trywait' $O/m/src/aica/iop_env.c ;;
  6) mu $B/src/aica/iop_env.c 'if ((tick = duty_mine(me))) ticks_due();' 'tick = duty_mine(me);' $O/m/src/aica/iop_env.c ;;
  7) mu $B/src/aica/iop_env.c '    duty_drop(tid);\n    iop_unlock();' '    iop_unlock();' $O/m/src/aica/iop_env.c ;;
  8) mu $B/src/aica/iop_env.c 'if (!up) { thd_set_prio(thd_get_current(), TM_PRIO); up = 1; }' 'if (!up) { up = 1; }' $O/m/src/aica/iop_env.c ;;
  esac || exit 1
  ti $O/m/src/aica/iop_env.c $O/tm
  if timeout 120 $O/tm > /dev/null 2> $O/e; then echo "mutant $m PASSES the tick checks: test too weak"; r=1
  else echo "mutant $m fails as required: $(grep -m1 FAIL $O/e)"; fi
done
[ $r = 0 ] && echo "host_eq: PASS" || echo "host_eq: FAIL"
exit $r
