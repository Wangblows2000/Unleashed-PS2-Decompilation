#!/bin/sh
# Host check of src/game/asm_c/bit_test_u64_{002003A0,001F75C0}.cpp against the decomp template
# (src/templates/w19_bit_test_u64.cpp): every bit index 0..4095 of random 64-bit words, plus indices past 2^26.
# usage (from ports/dreamcast): sh tests/asm_c/test_bit_test_u64.sh
set -e
T=$(mktemp -d)
cat > $T/t.cpp <<'EOF'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
typedef uint64_t u64; typedef uint32_t u32; typedef int32_t s32;
static s32 ref(u64 *self, u32 i) { return (self[i >> 6] & ((u64)1 << (i & 0x3F))) != 0; }   /* the template */
extern "C" int32_t func_002003A0(const uint32_t *self, uint32_t i);
extern "C" int32_t func_001F75C0(const uint32_t *self, uint32_t i);
int main() {
    static u64 w[1 << 13]; u64 x = 0x9E3779B97F4A7C15ull; long bad = 0, n = 0;
    for (int k = 0; k < (1 << 13); k++) { x ^= x << 13; x ^= x >> 7; x ^= x << 17; w[k] = x; }
    for (u32 i = 0; i < (1u << 19); i++, n += 2) {
        u32 j = i < 4096 ? i : (i * 2654435761u) & ((1u << 19) - 1);
        s32 r = ref(w, j);
        bad += func_002003A0((const u32 *)w, j) != r; bad += func_001F75C0((const u32 *)w, j) != r;
    }
    printf("bit_test_u64: %ld checks, %ld mismatches\n", n, bad);
    return bad != 0;
}
EOF
g++ -O1 -m32 -o $T/t $T/t.cpp src/game/asm_c/bit_test_u64_002003A0.cpp src/game/asm_c/bit_test_u64_001F75C0.cpp 2>/dev/null \
  || g++ -O1 -o $T/t $T/t.cpp src/game/asm_c/bit_test_u64_002003A0.cpp src/game/asm_c/bit_test_u64_001F75C0.cpp
$T/t; rc=$?; rm -rf $T; exit $rc
