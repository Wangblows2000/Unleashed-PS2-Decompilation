#!/bin/sh
# Host check of the register records (src/platform/dc_gspacket.c gp_rec): the same random builder calls with records and with all packets in full
# (-DGP_NO_REC) must make chains that do the same, in the same order (TEXFLUSH, which does nothing here, left out).  Then gs_pvr.c gs_pvr_regs against the A+D
# writes of the packet, on the register block.  Broken copies must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/gp_rec.sh   (NEG=0: no controls)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/gp_rec.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
{ sed -n '/^#include/p;/^#define S32/p;/^#define S16/p;/^typedef.*gf_u\(16\|32\)a;/p' src/platform/dc_gamefast.c; echo 'uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t); extern uint32_t dc_gp_at; void dc_gp_gs_off(void), dc_gp_flush(void);'
  sed -n '/^uint32_t __wrap_func_00537B60/,/^}/p' src/platform/dc_gamefast.c; } > $T/gf.c
X=$(for a in 00537D40 005381A0 00538210 00536390 005363A0 005363C0 005363D0 00536410 00536420 00536940 0052AAC0 005242A0; do printf -- ' -Dfunc_%s=__wrap_func_%s' $a $a; done)
mats() {   # NAME FLAGS [NNMAT NNTEX]: the material set-ups and their texture part (the names they call: the port's)
  gcc -O1 -w -Isrc/platform $2 -fno-pie -fno-strict-aliasing $X -c -o $T/nm_$1.o ${3:-src/platform/dc_nnmat.c}
  gcc -O1 -w -Isrc/platform $2 -fno-pie -fno-strict-aliasing $X -c -o $T/nx_$1.o ${4:-src/platform/dc_nntex.c}
}
mats a -DGP_NO_REC; mats b ""; mats d "-DGP_NO_REC -DDC_NOSTATS"; mats c -DDC_NOSTATS
CC="gcc -O1 -w -Isrc/platform -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$CC -DGP_NO_REC -o $T/a tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c $T/nm_a.o $T/nx_a.o; $T/a > $T/a.out
$CC -o $T/b tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c $T/nm_b.o $T/nx_b.o; $T/b > $T/b.out
cmp $T/a.out $T/b.out
$CC -DGP_NO_REC -DDC_NOSTATS -o $T/d tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c $T/nm_d.o $T/nx_d.o; $T/d > $T/d.out   # (it leaves out VU1 constants, with or without records)
$CC -DDC_NOSTATS -o $T/c tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c $T/nm_c.o $T/nx_c.o; $T/c > $T/c.out   # the console's build: no comparison tags
cmp $T/d.out $T/c.out; echo "gp_rec: chains equal"
[ "$NEG" = 0 ] && exit 0
neg() {   # NAME SED-EXPR [FILE]   (NEG=word: only the controls with it in their name)
  case "$1" in *"$NEG"*) ;; *) return 0;; esac
  F=${3:-src/platform/dc_gspacket.c}; sed "$2" $F > $T/mut.c
  if cmp -s $F $T/mut.c; then echo "gp_rec: negative control ($1) did not apply"; exit 1; fi
  if [ -n "$3" ]; then S="src/platform/dc_gspacket.c $T/mut.c"; else S="$T/mut.c $T/gf.c"; fi
  R=$T/a.out; [ -z "$4" ] || R=$T/d.out
  O="$T/nm_b.o $T/nx_b.o"; [ -z "$4" ] || O="$T/nm_c.o $T/nx_c.o"
  $CC $4 -o $T/m tests/asm_c/gp_rec.c $S $O
  if $T/m > $T/m.out 2>/dev/null && cmp -s $R $T/m.out; then echo "gp_rec: negative control passed: $1"; exit 1; fi; echo "gp_rec: control ($1) differs, as it must"
}
negm() {   # NAME SED-EXPR FILE: a broken set-up (dc_nnmat, dc_nntex)
  case "$1" in *"$NEG"*) ;; *) return 0;; esac
  sed "$2" src/platform/$3.c > $T/mm.c; if cmp -s src/platform/$3.c $T/mm.c; then echo "gp_rec: negative control ($1) did not apply"; exit 1; fi
  if [ $3 = dc_nnmat ]; then mats m "" $T/mm.c; else mats m "" "" $T/mm.c; fi
  $CC -o $T/m tests/asm_c/gp_rec.c src/platform/dc_gspacket.c $T/gf.c $T/nm_m.o $T/nx_m.o
  if $T/m > $T/m.out 2>/dev/null && cmp -s $T/a.out $T/m.out; then echo "gp_rec: negative control passed: $1"; exit 1; fi; echo "gp_rec: control ($1) differs, as it must"
}
negm "a material's TEST at ZBUF's place" 's/GP_K_TEST, 0x47/GP_K_ZBUF, 0x47/' dc_nnmat
negm "TEST for one context only" 's/^    dc_gp_put(k + (GP_K_TEST2.*$//' dc_nnmat
negm "the second context in place of the first" 's/dc_gp_put(k + (GP_K_TEST2 - GP_K_TEST), r + 1/dc_gp_put(k, r/' dc_nnmat
negm "a lit material sent as it is" 's/if (__builtin_expect(s5, 0)) dc_gp_lit(0, s2);/if (s5) func_00536390(s2);/' dc_nnmat
neg "a value given that is not kept" 's/^    w\[0\] = lo; w\[1\] = hi; gp_gs.ok |= b;$/    gp_gs.ok |= b;/'
negm "a material's registers kept over tags of the upload callback" 's/^            dc_gp_begin();.*$//' dc_nntex
negm "a material's texture: TEX1" 's/NX_PUT(GP_K_TEX1, 0x14, x0l, x0h)/NX_PUT(GP_K_TEX1, 0x14, x0l, 0)/' dc_nntex
neg "the old value back, by its lower half" 's/ && o\[0\] == lo && o\[1\] == hi)/ \&\& o[0] == lo)/'
neg "the old value back, never sent" 's/} else if ((gp_l.sent \& b) \&\& /} else if (/'
neg "a new chain, tags of others" 's/gp_vu.ok = 0; gp_gs_off(); }/gp_vu.ok = 0; }/'
neg "a pair of two values" 's/ \& (gp_gs.v\[k2\]\[0\] == lo)//'
neg "a pair's second register" 's/ \& (more == 1u << k2)//'
neg "a value of more than 40 bits" 's/if (hi <= 0xFF) {/if (1) {/'
neg "registers together: the second value" 's/GP_W(d + 4) = w\[1\];/GP_W(d + 4) = 0;/'
neg "registers together: the last one" 's/if (!(q >>= 1)) break;/if (!(q >>= 1) || !(q \& (q - 1))) break;/'
neg "registers together: places left out" 's/!(q \& 1); q >>= 1) w += 2;/!(q \& 1); q >>= 1) ;/'
neg "its top byte" 's/| r << 8 | hi >> 24;/| r << 8;/'
neg "registers with effects" 's/^            all = 1;$//'
neg "TEX2, which writes a part of TEX0" 's/if (r - 0x16 < 2) gp_gs_off();//'
neg "what waits before a packet with effects" 's/if (!all) gp_late();  .*$//'
neg "PRMODE, which VU1 sends too" 's/^    gp_gs.ok &= ~(1u << GP_REGS); .*$//'
neg "PRE" 's/GP_W(s + 4) == 0x10000000u && (GP_W(s + 8)/(GP_W(s + 8)/'
neg "a packet nobody has read" 's/if (!(fl & 1)) gp_gs_off();//'
neg "what waits at a mesh" '/uint32_t fl, uint32_t call) {/,/gp_late/s/^    gp_late();$//'
neg "what waits at a program start" 's/^    if (!what) gp_late();$//'
neg "what waits before a packet nobody has read" 's/gp_known(GP_W(c + 0x24)); gp_late(); gp_gs_off();/gp_known(GP_W(c + 0x24)); gp_gs_off();/'
neg "what waits at a packet of the game" 's/if (dc_gp_flush) dc_gp_flush();//' $T/gf.c
neg "what waits at a change of channel" 's/if (gp_l.c != c) { gp_late(); gp_l.c = c; }/gp_l.c = c;/'
neg "values of the other channel's chain, at a change of channel" 's/^    if (__builtin_expect(c != gp_chan(GP_CTX), 0)) gp_gs_off();.*$//'
neg "the records as known tags (constants sent already)" 's/^    gp_seen(t0, t - t0);//'
neg "a waiting code with nothing to send" 's/if (__builtin_expect(v != 0 \&\& v != 0x11000000u, 0)) {/if (0) {/'
neg "a waiting code at the textures' end packet" 's/only \&\& (!v || v == 0x11000000u)/only/'
neg "the marks of a shadow set" 's/ GP_W(s + 12) = 0;$/ ;/; s/GP_W(s + 8) = 0; //'
neg "a program start taken for a mask" 's/return gp_call(g, 9, 0);/return gp_call(g, 9, 1);/'
neg "a mesh without its program start" 's/gp_ref(c, p, q, 1, GP_CALL_CODE << 24 | next);/gp_ref(c, p, q, 1, 0);/'
neg "a run of meshes over tags between them" 's/^    if (gp_run.at != t0) {$/    if (!gp_run.at) {/'
neg "a run of meshes over a chain's end" 's/ gp_run.at = 0; }$/ }/; s/^    if (gp_run.at != t0) {$/    if (gp_run.n > 3 || gp_run.at != t0) {/'
neg "a run of meshes: the last value left out" 's/p; p >>= 1, w += 2) if (p \& 1) {/p; p >>= 1, w += 2) if ((p \& 1) \&\& (p > 1 || w == gp_gs.v[0])) {/'
neg "a run of meshes: what waits is known" 's/^    gp_gs.ok = (gp_gs.ok | p) .*$//'
neg "a run of meshes: a waiting code" 's/GP_W(t0 + 8) = GP_W(c + 0x48);/GP_W(t0 + 8) = 0x13000000u;/'
neg "a waiting code sent once for start and mesh" 's/if (__builtin_expect(!v || v == 0x11000000u, 1)) {/{/'
neg "a waiting code at a texture list" 's/GP_W(t + 8) = v; GP_W(t + 0xC) = GP_TEX_CODE/GP_W(t + 8) = 0; GP_W(t + 0xC) = GP_TEX_CODE/'
neg "a texture list in another order" 's/GP_W(t + 4 \* i) = pic\[i\] + 0x20/GP_W(t + 4 * i) = pic[n - 1 - i] + 0x20/'
neg "another end packet" 's/ \&\& GP_W(e + 24) == 0x3F//'
neg "the registers in a packet of the game" 's/if (dc_gp_gs_off) dc_gp_gs_off();//' $T/gf.c
neg "constants: qwords" 's/uint32_t gp_const(\(.*\)) {/uint32_t gp_const(\1) { code += 1 << 16;/'
neg "constants: address" 's/| n << 16 | adr | (same/| n << 16 | (adr ^ 4) | (same/'
neg "constants: a product at the camera's place" 's/4 << 16 | 0x1FC |/4 << 16 | 0x1F8 |/'
neg "constants that do not fit the tag" 's/(n > 255) | (adr + n > 0x400)/0/'
neg "a tag behind the first one" 's/} while (left);/} while (0);/' $T/gf.c
python3 - $T <<'EOF'
import sys, re
s = open('src/pvr/gs_pvr.c').read()
def cut(a, b): i = s.index(a); return s[i:s.index(b, i)]
g = cut('/* ---------------- GS state ---------------- */', '/* ---------------- frame clock')
w = cut('#define GW_NOP 0xFF', '/* ---------------- GIF parser')
r = cut('static __attribute__((noinline)) void regs_new(', "/* p: a tag, none open.  A quad's (quad_run)")
setr = '#define D_ALL 1u\n' + cut('#define SETR(', 'static void gs_trxdir')
open(sys.argv[1] + '/r.c', 'w').write('''#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_gspacket.h"
static uint32_t dirty, gif_left; static int pt_lock, closed; static struct { uint8_t ri; } gif;
#define DC_TP_SYNC() ((void)0)
#define VU_SCLOSE1() (closed = 1)
''' + g + setr + '''static void gs_write(unsigned r, uint64_t v) { switch (r) { case 0x1A: SETR(gs.prmodecont, v & 1); break; case 0x1B: SETR(gs.prmode, v & 0x7FF); break; case 0x3D: gs.fogcol = v; break; default: abort(); } }
static void gs_prim(uint32_t v) { abort(); }
''' + w + '''static void dc_gs_gif_stream(const uint64_t *p, uint32_t q) { if ((p[0] & 0x7FFF) + 1 != q || p[0] >> 60 != 1) abort(); for (uint32_t i = 1; i < q; i++) gs_write_ad(p[2 * i + 1] & 0xFF, p[2 * i]); }
''' + r + '''int main(void) { static const uint8_t R[] = { 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x3B, 0x3D, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x47, 0x48, 0x4C, 0x4D, 0x4E, 0x4F }; int bad = 0;
 for (int i = 0; i < 2000000; i++) { const uint32_t r = R[rand() % sizeof R], p = (r == 0x40 || r == 0x42 || r == 0x47 || r == 0x4C || r == 0x4E || r == 0x3F) && rand() % 2, hi = rand() % 3 ? 0 : rand() % 3, lo = rand() % 3;
  __typeof__(gs) g0, g1; uint32_t d0; int l0; static uint64_t w0[32]; memcpy(w0, gw_was, sizeof w0); dirty = rand() % 4; pt_lock = rand() % 2; gif_left = rand() % 8 == 0; const uint32_t d = dirty; const int l = pt_lock; g0 = gs;
  gs_write_ad(r, (uint64_t)hi << 32 | lo); if (p) gs_write_ad(r + 1, (uint64_t)hi << 32 | lo); g1 = gs; d0 = dirty; l0 = pt_lock; gs = g0; dirty = d; pt_lock = l; memcpy(gw_was, w0, sizeof w0); closed = 0;
  if (!p && rand() % 2) gs_pvr_reg(lo, hi, r); else gs_pvr_regs(lo, 8u << 24 | hi << 16 | p << 8 | r); const int ch = memcmp(&g0, &g1, sizeof g0) != 0;
  bad += memcmp(&g1, &gs, sizeof g1) || d0 != dirty || l0 != pt_lock || (ch && !closed && !gif_left); }
 printf("gs_pvr_regs: %d of 2000000 differ\\n", bad);
 /* gs_pvr_regset against the single writes, in the same order */
 static const uint8_t at[0x50] = GP_REG_AT; uint8_t reg[GP_REGS + 1]; reg[GP_REGS] = 0x1B; for (int r = 0; r < 0x50; r++) if (at[r]) reg[at[r] - 1] = r; int bs = 0, nc = 0;
 for (int i = 0; i < 1000000; i++) { uint32_t p = 0, w[44], n = 0; for (int m = 1 + rand() % 6; m; m--) p |= 1u << rand() % (GP_REGS + 1);
  __typeof__(gs) g0 = gs, g1; static uint64_t w0[32], w1[32]; memcpy(w0, gw_was, sizeof w0); if (rand() % 4 == 0) dirty = rand() % 2; pt_lock = rand() % 8 == 0; gif_left = rand() % 16 == 0; const uint32_t d = dirty; const int l = pt_lock;
  for (int k = 0; k <= GP_REGS; k++) if (p >> k & 1) { const uint32_t lo = rand() % 3 & (reg[k] == 0x1A ? 1 : 3), hi = reg[k] == 0x1A || reg[k] == 0x1B || rand() % 3 ? 0 : 1 + rand() % 2; w[n++] = lo; w[n++] = hi; gs_write_ad(reg[k], (uint64_t)hi << 32 | lo); }
  g1 = gs; memcpy(w1, gw_was, sizeof w1); const uint32_t d0 = dirty; const int l0 = pt_lock; gs = g0; dirty = d; pt_lock = l; memcpy(gw_was, w0, sizeof w0); closed = 0; gs_pvr_regset(p, w);
  const int ch = memcmp(&g0, &g1, sizeof g0) != 0; nc += ch; bs += memcmp(&g1, &gs, sizeof g1) || memcmp(w1, gw_was, sizeof w1) || d0 != dirty || l0 != pt_lock || (!gif_left && ch != closed); }
 printf("gs_pvr_regset: %d of 1000000 differ (%d changed something)\\n", bs, nc); bad += bs;
 /* gw_set: a word's bit is set exactly while it differs from its value at the last build; a lock that ends, or anything else, asks for a build whatever comes */
 static const uint8_t D[] = { 0x06, 0x14, 0x42, 0x47, 0x4E, 0x4F, 0x1A, 0x1B, 0x18, 0x40 }; int wrong = 0, back = 0; uint64_t bl[32]; uint32_t all = 0; dirty = 0; pt_lock = 0; gif_left = 0; memcpy(bl, &gs, sizeof bl);
 for (int i = 0; i < 2000000; i++) { if (rand() % 6 == 0) { dirty = 0; all = 0; pt_lock = rand() % 5 == 0; memcpy(bl, &gs, sizeof bl); } if (rand() % 40 == 0) { dirty = 1; all = 1; }
  const uint32_t r = D[rand() % sizeof D]; const uint64_t v = r == 0x1A || r == 0x1B ? rand() % 2 : (uint64_t)(rand() % 2) << 32 | rand() % 2; const int same = ((uint64_t *)&gs)[(gw_reg[r] & (GW_CALL - 1)) - 1] == v; const uint32_t was = dirty;
  if (pt_lock && !same) all = 1; gs_write_ad(r, v); if (!same && pt_lock) wrong++;
  uint32_t x = all; for (int j = 0; j < 22; j++) if (bl[j] != ((uint64_t *)&gs)[j]) x |= 2u << j; wrong += all ? !(dirty & 1) : x != dirty; back += was && !dirty; }
 printf("gw_set: %d of 2000000 wrong, %d times back to the built state\\n", wrong, back); return bad || wrong; }
''')
EOF
gcc -O1 -w -Isrc/platform -o $T/r $T/r.c && $T/r
