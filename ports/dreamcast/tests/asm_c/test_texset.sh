#!/bin/sh
# Host equality run of the texture set (src/game/asm_c/texset_000D9530.cpp) against the translations of 0xD9530, 0xDAB50 and 0x51EDE0.
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_texset: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_texset.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
printf 'func_000D9530 1 0 0 -\nfunc_000DAB50 1 0 0 -\nfunc_0051EDE0 1 0 0 -\nfunc_00509500 3 0 0 -\n' > $T/masks.txt
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for f in 000D9530 000DAB50 0051EDE0; do
  $PY tools/bin2asm.py $f > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp
  sed -i 's/func_000D9530/orig_000D9530/g' $T/m$f.cpp; $CXX -c -o $T/m$f.o $T/m$f.cpp
done
cat > $T/h.cpp <<'E2'
#include <initializer_list>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
static u32 tr[8], nt, x = 88172645;
static u32 rnd(void) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return x; }
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4]; void mips_trap_insn(const char *, const char *) {} void mips_bad_jump(const char *, u32) {}
void *mips_resolve(u32) { return 0; } void *mips_resolve_w(u32, u32, u32, u32) { return 0; }
u32 CTextureSwap_Construct(u32 a) { tr[nt++] = a; return a; } u32 func_00539F80(u32 a, u32 b, u32 c) { tr[nt++] = b ^ c; return a; } u32 __register_global_object(u32 a, u32 b, u32 c) { return func_00539F80(a, b, c); }
u32 func_00509500(u32 a, u32 b, u32 c) { tr[nt++] = a + 3 * b + c + M(0x872CB4); return 0; }
u32 func_00509170(u32) { return 0; }   /* only its address is taken */
u32 orig_000D9530(u32), func_000D9530(u32); }
int main(void) {
    static const u32 g[] = { 0x872CB4, 0x815CA0, 0x89C964, 0x873CC8, 0x89C968, 0x873D90, 0x873C08, 0x872C60 }; enum { S = 0x30000000 };
    for (u32 a : { 0x815000u, 0x872000u, 0x873000u, 0x89C000u, (u32)S }) if (mmap(PT(a), 4096, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    long bad = 0, plain = 0, swap = 0;
    for (int i = 0; i < 1000000; i++) {
        u32 in[8], out[2][8], t[2][8] = {}, n[2], r[2]; for (u32 &v : in) v = rnd(); in[6] = rnd() % 2 ? in[6] : 0; in[7] = rnd() % 2;
        for (int k = 0; k < 8; k++) M(S + 4 * k) = rnd(); M(S + 4) = rnd() % 4; if (rnd() % 4) M(S + 16) = in[1]; const u32 s = rnd() % 9 ? S : 0;
        for (int v = 0; v < 2; v++) { for (int k = 0; k < 8; k++) M(g[k]) = in[k]; nt = 0; r[v] = (v ? func_000D9530 : orig_000D9530)(s); n[v] = nt; memcpy(t[v], tr, 4 * nt); for (int k = 0; k < 8; k++) out[v][k] = M(g[k]); }
        plain += out[0][5] == 1; swap += n[0] != 0; bad += r[0] != r[1] || n[0] != n[1] || memcmp(t[0], t[1], 32) || memcmp(out[0], out[1], 32);
    }
    printf("texture set D9530: %ld mismatches of 1000000 (plain %ld, swap group %ld)\n", bad, plain, swap); return bad != 0;
}
E2
N=src/game/asm_c/texset_000D9530.cpp; $CXX -o $T/x $T/h.cpp $T/m*.o $N; timeout 60 $T/x
[ -z "$NEG" ] || for s in 's/s \&\& W(s + 4)/s/' 's/W(0x0089C968) = ~0u; //' 's/return was/return s/'; do
  sed "$s" $N > $T/n.cpp; cmp -s $N $T/n.cpp && { echo "control does not apply: $s"; exit 1; }
  $CXX -o $T/n $T/h.cpp $T/m*.o $T/n.cpp; if timeout 60 $T/n > $T/n.out 2>&1; then echo "control passed: $s"; exit 1; else echo "control fails as required: $s"; fi
done
