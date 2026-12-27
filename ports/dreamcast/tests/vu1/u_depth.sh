#!/bin/bash
# tests/vu1/u_depth.sh [dc_strip.c]: host test of dc_strip.c's u_depth and u_range (text cut out of the source) against a plain minimum and maximum, 1 to 128 vertices.  BREAK=1 must FAIL.
set -e
cd "$(dirname "$0")/../.."
S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define AI static inline
#define UW 6u
typedef uint32_t u32a;
static uint32_t U[UW * 130]; static float ur2[2]; static struct { uint32_t nu; } part_, *part = &part_;
C
sed -n '/^AI uint32_t u_range(/,/^}/p; /^AI void u_depth(/,/^}/p' $S
cat <<'C'
int main(void) {
    uint32_t bad = 0; srand(1);
    for (int t = 0; t < 200000; t++) {
        const uint32_t n = part->nu = 1 + (uint32_t)rand() % 128, out = rand() % 4 == 0; float lo = 1e30f, hi = 0; uint32_t o = 0;
        for (uint32_t i = 0; i < 130; i++) {
            float v[3] = { (float)(rand() % 4000 - 2000), (float)(rand() % 4000 - 2000), (float)(1 + rand() % 100000) * (rand() % 9 ? 1e-6f : 1e-3f) };
            if (out && !(rand() % n)) v[rand() % 3] = rand() & 1 ? -1e6f : 1e6f;
            memcpy(U + UW * i + 1, v, 12);
            if (i < n) { lo = v[2] < lo ? v[2] : lo; hi = v[2] > hi ? v[2] : hi; o |= !(v[2] > 0) || v[0] > 2048 || v[0] < -2048 || v[1] > 2048 || v[1] < -2048; }
        }
        if (!o) { ur2[0] = ur2[1] = -1; u_depth(); bad += (ur2[0] != lo) | (ur2[1] != hi); }
        ur2[0] = ur2[1] = -1; const uint32_t r = u_range(); bad += r != o || (!o && ((ur2[0] != lo) | (ur2[1] != hi)));
    }
    printf("U_DEPTH: 200000 parts, %u differ: %s\n", bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
C
} > $T/t.c
[ -z "$BREAK" ] || sed -i 's/w -= j; a = y;/a = y;/' $T/t.c
${CC:-gcc} -O2 -fno-strict-aliasing -Wall -o $T/t $T/t.c && $T/t
