#!/bin/sh
# Host check of gs_pvr.c quad_run (2D quads under repeated tags) against packed_fast, quad by quad with the tag's work between
# them, both taken from the source: same TA entries, GS registers, strip history, depth fit, counters and pool position.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/pvr/quad_run.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/quad_run.XXXXXX); trap 'rm -rf $T' EXIT
python3 - $T <<'EOF'
import sys
s = open('src/pvr/gs_pvr.c').read()
def cut(a, b):
    i = s.index(a); return s[i:s.index(b, i)]
o = [cut('static void zfit_solve(void) {', '/* ---------------- state build'),
     cut('static uint8_t c8lut[256];\n/* 1/q', '/* Fast path entry:'),
     cut('#define PF_REG(R, W)', 'static void fk_build(void) {').replace('((gs.c[cur.ctx].tex0 >> 34) & 1)', '0'),
     cut('#define PFU __attribute__', '/* 2D quads (HUD,'),
     cut('/* 2D quads (HUD,', '/* ---------------- VU1 direct TA path')]
open(sys.argv[1] + '/cut.h', 'w').write('\n'.join(o))
EOF
CC="gcc -O1 -w -ffp-contract=off -I$T -Isrc/pvr"
$CC -o $T/t tests/pvr/quad_run_host.c -lm && $T/t
neg() {
  mkdir -p $T/n; sed "$2" $T/cut.h > $T/n/cut.h
  if cmp -s $T/cut.h $T/n/cut.h; then echo "quad_run: negative control ($1) did not apply"; exit 1; fi
  if gcc -O1 -w -ffp-contract=off -I$T/n -Isrc/pvr -o $T/m tests/pvr/quad_run_host.c -lm && ! $T/m > $T/mut.out; then echo "quad_run: negative control ($1) FAILs as required"
  else echo "quad_run: negative control passed: the test cannot see $1"; exit 1; fi
}
neg "a missing strip end" 's/^        d\[-8\] = PVR_CMD_VERTEX_EOL;.*/ /'
neg "ADC" 's/!((w\[11\] | w\[23\]/!((w[11] | w[11]/'
neg "a sample that moves the depth fit" 's/if (fk.mode == 2 \&\& !(zc.n \&\& zc.qlo <= 1.0f \&\& zc.qhi >= 1.0f)) break;/ /'
neg "a depth that is Q's" 's/^                z = rs_z;/                z = zq * rs_z;/'
neg "another NLOOP or PRIM" 's/(w\[1\] ^ t1)/0/'
neg "the room rule" 's/(ta_room(l) - 4) \/ 4 : 0/ta_room(l) \/ 4 : 0/'
neg "two depths" 's/| (w\[10\] ^ w\[46\])/ /'
neg "the last vertex's registers" 's/const uint32_t \*v = w - 16;/const uint32_t *v = w - 28;/'
