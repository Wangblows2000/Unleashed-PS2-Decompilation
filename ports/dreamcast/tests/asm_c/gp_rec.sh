#!/bin/sh
# Host check of the register records (src/platform/dc_gspacket.c gp_rec): the same random builder calls with records and with all packets in full
# (-DGP_NO_REC) must make chains that do the same, in the same order (TEXFLUSH, which does nothing here, left out).  Then gs_pvr.c gs_pvr_regs against the A+D
# writes of the packet, on the register block.  Broken copies must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/gp_rec.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/gp_rec.XXXXXX); trap 'rm -rf $T' EXIT
{ sed -n '/^#include/p;/^#define S32/p;/^#define S16/p;/^typedef.*gf_u\(16\|32\)a;/p' src/platform/dc_gamefast.c; echo 'uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t); extern uint32_t dc_gp_at;'
  sed -n '/^uint32_t __wrap_func_00537B60/,/^}/p' src/platform/dc_gamefast.c; } > $T/gf.c
CC="gcc -O1 -w -Isrc/platform -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$CC -DGP_NO_REC -o $T/a tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c; $T/a > $T/a.out
$CC -o $T/b tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c; $T/b > $T/b.out
cmp $T/a.out $T/b.out; echo "gp_rec: chains equal"
neg() {
  sed "$2" src/platform/dc_gspacket.c > $T/mut.c
  if cmp -s src/platform/dc_gspacket.c $T/mut.c; then echo "gp_rec: negative control ($1) did not apply"; exit 1; fi
  $CC -o $T/m tests/asm_c/gp_rec.c $T/mut.c $T/gf.c
  if $T/m > $T/m.out 2>/dev/null && cmp -s $T/a.out $T/m.out; then echo "gp_rec: negative control passed: $1"; exit 1; fi; echo "gp_rec: control ($1) differs, as it must"
}
neg "the pair's second value" 's/ || GP_W(s + 32) != v//'
neg "a value of more than 40 bits" 's/ || hi > 0xFF//'
neg "a pair's second register" 's/(GP_W(s + 40) & 0xFF) != r + 1/0/'
neg "registers with effects" 's/ || !gp_rec_ok(r)) return 0;/) return 0;/'
neg "PRE" 's/if (GP_W(s + 4) != 0x10000000u ||/if (/'
neg "the record's tag as a known one (constants sent already)" '/^static.*gp_rec(/,/^}/s/^    gp_seen(.*//'
neg "another end packet" 's/q == 2 \&\& GP_W(e + 24) == 0x3F/q == 2/'
python3 - $T <<'EOF'
import sys, re
s = open('src/pvr/gs_pvr.c').read()
def cut(a, b): i = s.index(a); return s[i:s.index(b, i)]
g = cut('/* ---------------- GS state ---------------- */', '/* ---------------- frame clock')
w = cut('#define GW_NOP 0xFF', '/* ---------------- GIF parser')
r = cut('static __attribute__((noinline)) void regs_new(', "/* p: a tag, none open.  A quad's (quad_run)")
setr = re.search(r'^#define SETR.*\n', s, re.M)[0]
open(sys.argv[1] + '/r.c', 'w').write('''#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t dirty; static int pt_lock, closed; static struct { uint32_t left; uint8_t ri; } gif;
#define DC_TP_SYNC() ((void)0)
#define VU_SCLOSE1() (closed = 1)
''' + g + setr + '''static void gs_write(unsigned r, uint64_t v) { switch (r) { case 0x1A: SETR(gs.prmodecont, v & 1); break; case 0x1B: SETR(gs.prmode, v & 0x7FF); break; case 0x3D: gs.fogcol = v; break; default: abort(); } }
static void gs_prim(uint32_t v) { abort(); }
''' + w + '''static void dc_gs_gif_stream(const uint64_t *p, uint32_t q) { if ((p[0] & 0x7FFF) + 1 != q || p[0] >> 60 != 1) abort(); for (uint32_t i = 1; i < q; i++) gs_write_ad(p[2 * i + 1] & 0xFF, p[2 * i]); }
''' + r + '''int main(void) { static const uint8_t R[] = { 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x3B, 0x3D, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x47, 0x48, 0x4C, 0x4D, 0x4E, 0x4F }; int bad = 0;
 for (int i = 0; i < 2000000; i++) { const uint32_t r = R[rand() % sizeof R], p = (r == 0x40 || r == 0x42 || r == 0x47 || r == 0x4C || r == 0x4E || r == 0x3F) && rand() % 2, hi = rand() % 3 ? 0 : rand() % 3, lo = rand() % 3;
  __typeof__(gs) g0, g1; uint32_t d0; int l0; dirty = rand() % 4; pt_lock = rand() % 2; gif.left = rand() % 8 == 0; const uint32_t d = dirty; const int l = pt_lock; g0 = gs;
  gs_write_ad(r, (uint64_t)hi << 32 | lo); if (p) gs_write_ad(r + 1, (uint64_t)hi << 32 | lo); g1 = gs; d0 = dirty; l0 = pt_lock; gs = g0; dirty = d; pt_lock = l; closed = 0;
  gs_pvr_regs(lo, 8u << 24 | hi << 16 | p << 8 | r); const int ch = memcmp(&g0, &g1, sizeof g0) != 0;
  bad += memcmp(&g1, &gs, sizeof g1) || d0 != dirty || l0 != pt_lock || (ch && !closed && !gif.left); }
 printf("gs_pvr_regs: %d of 2000000 differ\\n", bad); return bad != 0; }
''')
EOF
gcc -O1 -w -o $T/r $T/r.c && $T/r
