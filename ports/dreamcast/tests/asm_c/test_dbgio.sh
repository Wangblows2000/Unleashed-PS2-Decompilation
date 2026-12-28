#!/bin/bash
# Host test of src/platform/dc_dbgio.c (interrupt-driven SCIF console, never waits): tests/asm_c/test_dbgio.sh [SRC] [STEPS] [SEEDS]
# Builds tests/asm_c/test_dbgio.c (SCIF/IRQ model, stub KOS headers in tests/asm_c/dbgio_stub) against SRC with the
# production ring (64 KiB from the heap), the game disc's (4 KiB, static), a 256-byte ring (wraps, full ring and drops on most writes) and no heap (the
# 8 KiB static ring + note), runs each seed, then builds mutants that must FAIL: no TEND clear when bytes are queued,
# no TIE (no background drain), interrupt-context writes synchronous (busy), waiting for room instead of dropping,
# drops not counted, drop report never queued. Binaries under build-sh4/ (removed on exit), no output files.
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
SRC=$(realpath "${1:-$PORT/src/platform/dc_dbgio.c}"); STEPS=${2:-20000}; SEEDS=${3:-"1 2 3 4 5 6"}
O=$PORT/build-sh4/test_dbgio.$$; mkdir -p $O; trap 'rm -rf $O' EXIT
cc_() { cc -O1 -Wall -Wno-unused-function -I$T/dbgio_stub -I$PORT/src -DDBGIO_SRC="\"$1\"" $3 $T/test_dbgio.c -o $2; }
cc_ "$SRC" $O/t64k ""; cc_ "$SRC" $O/t8k "-DDC_NOSTATS"; cc_ "$SRC" $O/t256 "-DDC_DBGIO_RING=256u"; cc_ "$SRC" $O/tnomem "-DTEST_NOMEM"
r=0
for s in $SEEDS; do
  for b in t64k t8k t256 tnomem; do
    if m=$($O/$b $STEPS $s 2>&1); then echo "$b $m"; else echo "$b seed $s: $m"; r=1; fi
  done
done
mut() {   # name, sed expression
  sed "$2" "$SRC" > $O/m.c
  if cmp -s $O/m.c "$SRC"; then echo "mutant $1: pattern not found"; r=1; return; fi
  cc_ $O/m.c $O/tm "-DDC_DBGIO_RING=256u"
  if m=$($O/tm $STEPS 1 2>&1); then echo "mutant $1 PASSES: test too weak"; r=1; else echo "mutant $1 fails as required: ${m#test: }"; fi
}
mut "no-TEND-clear" '/SR_SET(SR_GET() & (uint16_t)~TEND);/d'
mut "no-TIE" 's/^    if (rd != wr) SCR_SET(SCR_GET() | TIE);/    (void)0;/'
mut "sync-in-int" 's/if (sync_mode || !async_on) return write_sync/if (sync_mode || !async_on || irq_inside_int()) return write_sync/'
mut "wait-when-full" 's/} else { drop_b += need; drop_w++; }/} else { irq_restore(old); return write_sync(data, len, xlat); }/'
mut "drop-uncounted" 's/} else { drop_b += need; drop_w++; }/}/'
mut "no-report" 's/if (rsize - (w - rd) < l) return 0;/return 1;/'
[ $r = 0 ] && echo "test_dbgio: PASS" || echo "test_dbgio: FAIL"
exit $r
