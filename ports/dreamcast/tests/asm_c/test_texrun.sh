#!/bin/sh
# Host check of the short way for mesh sets that differ in the texture only (dc_meshcull.c mc_again, dc_nnmat.c dc_nm_alike / dc_nm_texture): the same DMA chain and draw state
# as with every set made in full (the same sources, mc_run never set).  Negative controls must differ (QUICK=1: none).  usage (from ports/dreamcast): sh tests/asm_c/test_texrun.sh [CASES]
set -e
cd "$(dirname "$0")/../.."
N=${1:-60000}; mkdir -p build; T=$(mktemp -d build/test_texrun.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
C="gcc -O1 -w -fno-pie -fno-strict-aliasing -ffp-contract=off -DDC_NOSTATS -Isrc -Isrc/platform"
{ sed -n '/^#include/p;/^#define S32/p;/^#define S16/p;/^typedef.*gf_u\(16\|32\)a;/p' src/platform/dc_gamefast.c; echo 'uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t); extern uint32_t dc_gp_at; extern void dc_gp_gs_off(void) __attribute__((weak)); extern void dc_gp_flush(void) __attribute__((weak));'
  sed -n '/^uint32_t __wrap_func_00537B60/,/^}/p' src/platform/dc_gamefast.c; } > $T/gf.c
for f in dc_nntex dc_gspacket; do $C -c -o $T/$f.o src/platform/$f.c; done
$C -c -o $T/gf.o $T/gf.c; $C -c -o $T/h.o tests/asm_c/test_texrun.c
build() {   # build OUT MESHCULL NNMAT
  $C -c -o $T/mc.o $2; $C -c -o $T/nm.o $3
  D=; for s in 00523060 0052CF60 00523300 0052BAA0 00523B80 005246B0 0052AF30 00536390 005363A0 005363C0 005363D0 00536410 00536420 00536940 00536A60 00537D40 00538210; do D="$D -Wl,--defsym=func_$s=__wrap_func_$s"; done   # (0x5242A0 / 0x52AAC0: nx_tex, dc_nntex.c)
  gcc -no-pie -Wl,-Ttext-segment=0x58000000 $D -o $1 $T/h.o $T/mc.o $T/nm.o $T/gf.o $T/dc_nntex.o $T/dc_gspacket.o -lm
}
M=src/platform/dc_meshcull.c; A=src/platform/dc_nnmat.c
sed 's/^\(    D_(0x70) = mi; D_(0x8C) = e;\)/    texrun_n++;\n\1/; s/^static struct { uint32_t m, fl, st, mx; } mc_run;/&\nuint32_t texrun_n;/' $M > $T/new.c
sed 's/^        mc_run\.m = MC_W(D_(0x8C) + 4);/        mc_run.m = 0;/' $T/new.c > $T/old.c
cmp -s $T/new.c $T/old.c && { echo "test_texrun: the full way did not apply"; exit 1; }
build $T/a $T/old.c $A; $T/a $N > $T/a.txt
build $T/b $T/new.c $A; $T/b $N > $T/b.txt
if cmp $T/a.txt $T/b.txt; then echo "test_texrun: OK, $N cases the same"; else diff $T/a.txt $T/b.txt | grep -c '^<' ; diff $T/a.txt $T/b.txt | head -6; echo "test_texrun: FAIL"; exit 1; fi
[ -z "$QUICK" ] || exit 0
neg() {   # neg NAME FILE SED
  sed "$3" $2 > $T/mut.c; cmp -s $2 $T/mut.c && { echo "test_texrun: control ($1) did not apply"; exit 1; }
  if [ $2 = $A ]; then build $T/m $T/new.c $T/mut.c; else build $T/m $T/mut.c $A; fi
  if $T/m $N 2>/dev/null | cmp -s - $T/a.txt; then echo "test_texrun: control passed: a wrong $1 is not seen"; exit 1; else echo "test_texrun: control ($1) differs as required"; fi
}
neg "colour" $A 's/if ((a\[0\] ^ b\[0\]) |/if (/'
neg "blend word" $A 's/ | (a\[20\] ^ b\[20\])//'
neg "offset in the mark" $A 's/^    return !((NM_W(0x0089C974u).*/    return 1;/'
neg "texture" $A 's/if (!(tex | turn)) return 1;/return 1;/'
neg "colour under a lit program" $T/new.c 's/(mc_run\.fl & 3u) == 2 \&\& //'
neg "colour under a program that reads it" $T/new.c 's/ \&\& !(D_(0x134) \& ~0x2700u)//'
neg "colour in the lit form" $A 's/prelit && (b\[16\] & 8)/prelit/'
neg "colour of the same material" $A 's/if (__builtin_expect(nm_lag != 0, 0)) nm_late(); //'
neg "side" $A 's/if (NM_W(0x0089C8F0u) != s)/if (0)/'
neg "side in the mark" $A 's/ | turn);$/);/'
neg "matrix" $T/new.c 's/ mc_consts(mtx + (mc_run.mx << 6), how);//'
neg "matrix in the mark" $T/new.c 's/ only <<= 1;//'
# (mc_again's own look at the vertex list's flags cannot be a control: gp_kick compares the program word itself and starts another program)
neg "program" $A 's/^        if (!n\[n940\]) NM_W(0x0089C934u) &= ~0x2000u;$//'
neg "node status" $T/new.c 's/ && mc_run.st == st//'
neg "0x89C940 after the texture" $A 's/^        nm_end(g, n);$//'
