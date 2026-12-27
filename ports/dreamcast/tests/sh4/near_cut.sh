#!/bin/bash
# tests/sh4/near_cut.sh [dc_strip.c]: cut() and what it calls (text out of dc_strip.c) on the interpreter against their C as it was at 7a78f32b9 (out of git): the strips of
# 2,000 batches across the near plane and the window, triangles left out too, every word of every entry; then three wrong copies, which must FAIL
set -e
cd "$(dirname "$0")/../.."; S=$(realpath ${1:-src/platform/dc_strip.c}); O=$(mktemp -d); trap 'rm -r "${O:?}"' EXIT; export PATH=$PATH:/opt/toolchains/sh-elf/bin
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
cat > $O/mc.c <<'C'
void *memcpy(void *d, const void *s, unsigned n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }
void *memset(void *d, int c, unsigned n) { char *a = d; while (n--) *a++ = c; return d; }
C
cut_of() { sed -n '/^typedef struct { float x, y, q, s, t; uint32_t c;/p; /^AI uint32_t beyond(/,/^}/p; /^AI uint32_t \*put(/p' $1; sed -n '/^NI uint32_t \*putp(/,/^\/\* w entries of/p' $1; }
git show 7a78f32b9:./src/platform/dc_strip.c > $O/old_all.c; cut_of $O/old_all.c | sed 's/\bpv_t\b/o_pv_t/g; s/\b\(beyond\|put\|putp\|mixc\|cut\)\b(/o_\1(/g; s/CUT_/O_CUT_/g' > $O/old.h
cat > $O/t.c <<'C'
#include <stdint.h>
#include <stddef.h>
int printf(const char *, ...); void *memcpy(void *, const void *, unsigned);
#define AI static inline __attribute__((always_inline))
#define NI static __attribute__((noinline))
#define EOL 0xF0000000u
#define A32 __attribute__((aligned(32)))
typedef float f32a __attribute__((may_alias)); typedef uint32_t u32a __attribute__((may_alias));
static inline void shz_memcpy32_1(void *d, const void *s) { for (int i = 0; i < 8; i++) ((u32a *)d)[i] = ((const u32a *)s)[i]; }
#define shz_dcache_alloc_line(d) ((void)(d))
static struct { float M[16], g[4], ln; struct { float fa, fb; uint32_t x80, fogmask, cm, co; } k; } S A32; static struct { float iln; } NQ; static uint32_t aside[8 * 40] A32;
#include "old.h"
#include "new.h"
static uint32_t s = 5; static uint32_t rnd(void) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static float rf(float a, float b) { return a + (b - a) * (float)(rnd() & 0xFFFFF) * 0x1p-20f; }
static uint32_t E[8 * 26] A32, R[6 * 26], D[2][8 * 48] A32, as[8 * 40];
static void xm(void) { __asm__ volatile("frchg" : : : "memory"); for (int i = 0; i < 1; i++) { const float *m = S.M; __asm__ volatile(
    "fmov.s @%0+,fr0\n fmov.s @%0+,fr1\n fmov.s @%0+,fr2\n fmov.s @%0+,fr3\n fmov.s @%0+,fr4\n fmov.s @%0+,fr5\n fmov.s @%0+,fr6\n fmov.s @%0+,fr7\n"
    "fmov.s @%0+,fr8\n fmov.s @%0+,fr9\n fmov.s @%0+,fr10\n fmov.s @%0+,fr11\n fmov.s @%0+,fr12\n fmov.s @%0+,fr13\n fmov.s @%0+,fr14\n fmov.s @%0+,fr15\n frchg" : "+r"(m)); } }
int main(void) {
    uint32_t bad = 0, tr = 0, en = 0, kept = 0, asd = 0, none = 0;
    for (int b = 0; b < CASES; b++) {
        const uint32_t n = 3 + rnd() % 24, sw = 5 + (rnd() & 1), flat = rnd() % 3; uint32_t fr = 0;
        for (int i = 0; i < 16; i++) S.M[i] = rf(-1, 1);
        S.M[3] = S.M[7] = 0; S.M[11] = 1; S.M[15] = rf(-.1f, .1f); S.ln = rf(.05f, 1.5f); NQ.iln = 1.0f / S.ln;
        const float sz = rnd() & 1 ? 4.0f : 0.7f; S.g[0] = rf(-2, -.1f) * sz; S.g[1] = rf(.1f, 2) * sz; S.g[2] = rf(-2, -.1f) * sz; S.g[3] = rf(.1f, 2) * sz;
        S.k.fa = rf(-3e8f, 3e8f); S.k.fb = rf(-3e8f, 3e8f); S.k.x80 = rnd() & 1 ? 0x80000000u : 0x7FFFFFFFu; S.k.fogmask = rnd() & 1 ? 0xFF000000u : 0; S.k.cm = rnd() & 1 ? ~0u : 0xFFFFFFu; S.k.co = ~S.k.cm & rnd();
        xm(); const uint32_t c0 = rnd();
        for (uint32_t i = 0; i < n; i++) {
            float *r = (float *)R + sw * i, *e = (float *)E + 8 * i; r[1] = rf(-5, 5); r[2] = rf(-5, 5); r[3] = rf(-3, 5);
            const float w = r[3] + S.M[15], x = S.M[0] * r[1] + S.M[4] * r[2] + S.M[8] * r[3] + S.M[12], y = S.M[1] * r[1] + S.M[5] * r[2] + S.M[9] * r[3] + S.M[13];
            fr |= (uint32_t)(w > S.ln) << i; const float q = w > S.ln ? 1.0f / w : rf(-9, 9);
            E[8 * i] = 0xE0000000u | (rnd() & 7 ? 0 : 0x10000000u); e[1] = x * q; e[2] = y * q; e[3] = q; e[4] = rf(-9, 9); e[5] = rf(-9, 9); E[8 * i + 6] = flat ? rnd() : c0; E[8 * i + 7] = rnd();
        }
        CK.e = NULL;
        for (uint32_t i = 0; i + 2 < n; i++) {
            const uint32_t f = fr >> i & 7; if (!f || !(rnd() & 7)) continue;
            const uint32_t left = rnd() & 7 ? 288 : rnd() % 12, rev = rnd() & 1, room = rnd() & 3 ? 48 : rnd() % 20; uint32_t c[2];
            /* (each writes over the other's leavings: a word not written shows, 8 words behind the end too) */
            uint32_t *x = o_cut(D[0], D[0] + 8 * room, left, E + 8 * i, R + sw * i, sw, f, rev); const uint32_t in = x >= aside && x <= aside + 320; const uint32_t *o = D[0];
            c[0] = (uint32_t)(x - (in ? aside : D[0])); asd += in;
            if (in) { for (uint32_t j = 0; j < c[0] + 8; j++) { as[j] = aside[j]; aside[j] = 0x66u; } o = as; }
            kept += CK.e == E + 8 * i && (f ^ f >> 1) & 1;
            x = cut(D[1], D[1] + 8 * room, left, E + 8 * i, R + sw * i, sw, f, rev); const uint32_t in1 = x >= aside && x <= aside + 320; const uint32_t *const q = in1 ? aside : D[1];
            c[1] = (uint32_t)(x - q); uint32_t k = c[0] != c[1] || in != in1;
            if (!k) { for (uint32_t j = 0; j < c[0]; j++) k |= o[j] != q[j]; for (uint32_t j = 0; j < 8; j++) k |= D[1][c[1] + j] != (in1 ? 0 : D[0][c[0] + j]) && !in1; }
            for (uint32_t j = 0; j < c[0] + 8 && j < 8 * 48; j++) D[0][j] = D[1][j] = 0;
            bad += k; tr++; none += !c[0]; if (c[0] < 400) en += c[0] / 8;
        }
    }
    printf("NEAR_CUT: %u triangles (%u none, %u aside), %u entries, %u points kept, %u differ: %s\n", tr, none, asd, en, kept, bad, bad || !kept ? "FAIL" : "PASS");
    return 0;
}
C
run() { cut_of $1 > $O/new.h; grep -q near_pt $O/new.h || { sed -n '/^AI float near_pt/,/^}/p; /^static struct { pv_t p\[2\]/p' $1 > $O/x.h; }
      sh-elf-gcc -ml -m4-single -O2 -w -fno-builtin -fno-strict-aliasing -DCASES=$2 -I$O -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf $O/t.c tests/sh4/bare.c $O/mc.c -lgcc && timeout 100 $O/sh4run -a $O/t.elf; }
run $S ${N:-2000}
x() { sed "$1" $S > $O/b.c; ! cmp -s $S $O/b.c || { echo "nothing to break"; exit 1; }; run $O/b.c 200; }
x 's/if (i == 0 && CK.e == e)/if (i == 0 \&\& CK.e)/'        # another edge's point
x 's/CK.i ^= 1/CK.i/'                                        # the point kept written over while it is still the polygon's
x 's/fmul %\[il\],fr8/fmul %[il],fr1/'
