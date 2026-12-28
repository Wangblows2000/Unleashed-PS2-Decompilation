#!/bin/sh
# Host equality run of the strip's vertices 0x005265A0 (src/game/asm_c/strip_put_005265A0.cpp) against the translated original.
# usage (from ports/dreamcast): sh tests/asm_c/test_stripput.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_stripput: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_stripput.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"; S=src/game/asm_c/strip_put_005265A0.cpp
printf '%s\n' 'func_005265A0 3 0 0 -' 'func_005371F0 0 0 0 -' 'func_005371A0 1 0 0 -' 'func_00537240 4 0 0 -' 'func_00537260 1 0 0 -' > $T/masks.txt
$PY tools/bin2asm.py 005265A0 > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i -e 's/func_005265A0/orig_005265A0/g' -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m.cpp; $CXX -c -o $T/m.o $T/m.cpp
cat > $T/h.cpp <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define GP 0x00877F70u
#define H 0x30000000u
static u32 rec[512], nr; static void put(u32 a, u32 b, u32 c, u32 d) { u32 v[4] = {a, b, c, d}; for (u32 x : v) if (nr < 512) rec[nr++] = x; }
extern "C" { u32 dc_mips_argsp; void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
u32 func_005371F0(void) { put(1, 0, 0, 0); return 0; } u32 func_005371A0(u32 a) { put(2, a, 0, 0); return H + 0x8000; }
u32 func_00537240(u32 p, u32 n, u32 a, u32 k) { put(p, n, a, k); return p + 16; } u32 func_00537260(u32 e) { put(3, e, 0, 0); return e + 16; }
u32 orig_005265A0(u32, u32, u32), func_005265A0(u32, u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
int main(int, char **v) {
    if (mmap((void *)(uintptr_t)H, 0x20000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap((void *)0x873000, 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    const long N = atol(v[1]); static uint8_t m[0x18000]; static u32 r1[512], g[8];
    for (u32 a = H; a < H + 0x8000; a += 4) W(a) = rnd();
    for (long i = 0; i < N; i++) {
        const u32 n = rnd() % 200, k = rnd() % 2, first = rnd() % 2, lay = rnd() % 6, words = 3 + rnd() % 6, half = rnd() % 2, from = H + 4 * (rnd() % 64); u32 n1 = 0;
        for (int s = 0; s < 2; s++) {
            memset((void *)(uintptr_t)(H + 0x8000), 0xEE, 0x18000); nr = 0; W(GP - 0x41A8) = first; W(GP - 0x41A4) = H + 0x8040; W(GP - 0x41B0) = lay; W(GP - 0x4198) = words; W(GP - 0x4194) = half;
            s ? func_005265A0(k, from, n) : orig_005265A0(k, from, n);
            if (!s) { memcpy(m, (void *)(uintptr_t)(H + 0x8000), 0x18000); memcpy(r1, rec, sizeof rec); n1 = nr; g[0] = W(GP - 0x41A4); g[1] = W(GP - 0x41A8); }
        }
        if (n1 != nr || memcmp(rec, r1, 4 * nr) || memcmp(m, (void *)(uintptr_t)(H + 0x8000), 0x18000) || g[0] != W(GP - 0x41A4) || g[1] != W(GP - 0x41A8)) { printf("test_stripput: FAIL case %ld n %u layout %u words %u\n", i, n, lay, words); return 1; }
    }
    printf("test_stripput: %ld cases, 0 wrong\n", N); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
run() { $CXX -o $T/x $T/h.o $T/m.o $1 && timeout 100 $T/x $N; }
run $S
neg() { sed "$2" $S > $T/n.cpp; cmp -s $T/n.cpp $S && { echo "test_stripput: negative control ($1) did not apply"; exit 1; }
  if run $T/n.cpp > $T/out 2>&1; then echo "test_stripput: negative control ($1) passed"; exit 1; fi; echo "test_stripput: negative control ($1) FAILs as required"; }
neg "piece" 's/left < 27 ? left : 26/left < 27 ? left : 25/'
neg "last colour byte" 's/((c \& 0xFF) + 1) >> 1/((c \& 0xFF) + add) >> add/'
neg "two again" 's/- 8 \* words/- 4 * words/'
echo "test_stripput: PASS"
