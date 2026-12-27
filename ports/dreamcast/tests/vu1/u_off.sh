#!/bin/bash
# tests/vu1/u_off.sh [dc_strip.c]: host test of u_off (text cut out of the source): random parts round the edges of the drawn area against doubles: 1 only if every vertex lies beyond one
# edge and the depths are inside the range.  Controls: BREAK=edge (left and right as one), BREAK=depth must FAIL
set -e
cd "$(dirname "$0")/../.."; S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d); trap 'rm -rf $T' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define AI static inline
#define UW 6
typedef float f32a;
typedef struct { float kx, ky, ofx, ofy; } dc_vu1_ta_t;
static struct { uint16_t nu; } pt, *const part = &pt;
static struct { float zi; } S;
static float UF[6 * 130]; static uint32_t ubad, uout; static float ur2[2];
#define U UF
C
sed -n '/^AI uint32_t u_off(/,/^}/p' $S
cat <<'C'
static float rf(float a, float b) { return a + (b - a) * (float)rand() / (float)RAND_MAX; }
int main(void) {
    uint32_t bad = 0, yes = 0, miss = 0, no = 0;
    for (int c = 0; c < 400000; c++) {
        dc_vu1_ta_t k = { rf(0.5f, 1.5f) / 16, rf(0.5f, 1.5f) / 16, (float)(rand() % 32768), (float)(rand() % 32768) };
        const float pw = 640 * k.kx * 16, ph = 448 * k.ky * 16, w[6] = { k.ofx / 16 - 2, k.ofx / 16 + 642, k.ofy / 16 - 2, k.ofy / 16 + 450, 0, 0 };
        pt.nu = (uint16_t)(1 + rand() % (rand() & 1 ? 4 : 128)); S.zi = rand() & 1 ? 1 : 1.0f + rf(0, 1e-3f);
        const float cx = rf(-300, pw + 300), cy = rf(-300, ph + 300), r = rand() % 4 ? rf(1, 200) : rf(200, 4000), ql = 0.01f, qh = rf(0.02f, 0.9f);
        float a = 9, b = 0; int l = 1, R = 1, t = 1, o = 1; const double m = 2 * 16 * (double)k.kx + 0.6 * 16 * k.kx, n = 2 * 16 * (double)k.ky + 0.6 * 16 * k.ky;
        int l1 = 1, R1 = 1, t1 = 1, o1 = 1;
        for (int i = 0; i < pt.nu; i++) {
            float *u = UF + 6 * i; u[1] = cx + rf(-r, r); u[2] = cy + rf(-r, r); u[3] = rf(0.005f, 1);
            if (rand() % 64) u[3] = rf(0.011f, qh * 0.98f);
            a = u[3] < a ? u[3] : a; b = u[3] > b ? u[3] : b;
            l &= u[1] < 0; R &= u[1] > pw; t &= u[2] < 0; o &= u[2] > ph;                 /* must: beyond the drawn area */
            l1 &= u[1] < -m; R1 &= u[1] > pw + m; t1 &= u[2] < -n; o1 &= u[2] > ph + n;    /* beyond the margin too: has to be found */
        }
        ur2[0] = a; ur2[1] = b; const int in = a * S.zi > ql && b * S.zi < qh; uout = rand() % 8 == 0;
        ubad = in && !uout && (rand() & 1) ? 0 : 1; if (ubad == 0) ur2[0] = -1;            /* (not worked out then) */
        const uint32_t g = u_off(w, &k, ql, qh), can = l | R | t | o, ok = in && !uout;
        if (g && !(can && ok)) bad++;
        if (!g && ok && (l1 | R1 | t1 | o1)) miss++;
        yes += g; no += !g;
    }
    printf("U_OFF: %u left out, %u kept, wrongly left out %u, missed %u: %s\n", yes, no, bad, miss, bad || miss || yes < 1000 ? "FAIL" : "PASS");
    return bad || miss;
}
C
} > $T/t.c
case "$BREAK" in edge) sed -i 's/(uint32_t)(x > x1) << 1/(uint32_t)(x > x1)/' $T/t.c ;; depth) sed -i 's/ && ur2\[1\] \* S.zi < qh)/)/' $T/t.c ;; esac
gcc -O2 -Wall -Wno-strict-aliasing -fsanitize=address,undefined -o $T/t $T/t.c -lm; $T/t
