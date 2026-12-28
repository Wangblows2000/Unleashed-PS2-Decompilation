#!/bin/bash
# tests/vu1/kept_light.sh [dc_strip.c]: host test of dc_strip.c's kept_light: parts drawn in changing numbers over 20,000 pictures.  Colours taken must be one picture old, of the same part
# with the same key and a light matrix close by; no part may take them twice running; nothing outside the store is written (ASan).  Controls: KL=-DBAD1 (age not asked), -DBAD2 (matrix not asked), -DBAD3 (the part's size not asked) must FAIL.
set -e
cd "$(dirname "$0")/../.."
S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define NI static __attribute__((noinline))
#define AI static inline
#define ST(x) ((void)0)
#define UW 6u
typedef float f32a; typedef struct { uint16_t nb, nu, nr, words; } dc_nm1_part_t; typedef struct { uint8_t a, b; uint16_t n; } dc_nm1_run_t;
AI uint32_t fu(const float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static struct { float M[16]; } S; static struct { float L[16], C[16]; } SL;
static uint32_t U[UW * 130]; static const dc_nm1_part_t *part; static dc_nm1_run_t run0; static uint32_t pic = 1;
static const dc_nm1_run_t *dc_nm1_runs(const dc_nm1_part_t *p) { (void)p; return &run0; }
static uint32_t bones(const float *m, const float *b, float *o, uint32_t set, int unit) { (void)m; (void)set; (void)unit; memcpy(o, b, 64); return 1; }
C
echo 'extern uint32_t gs_pvr_frame_no(void) __attribute__((weak));'
sed -n '/^enum { KEEP_N/,/^} KP;/p; /^NI uint32_t kept_light(/,/^}/p' $S
cat <<'C'
uint32_t gs_pvr_frame_no(void) { return pic; }
int main(void) {
    static dc_nm1_part_t pt[20]; uint32_t taken = 0, all = 0, bad = 0;
    static float ang[20][8]; static struct { uint32_t pic; float a; } was[1 << 16]; uint32_t tag = 0;
    for (int i = 0; i < 20; i++) pt[i].nu = (uint16_t)(20 + 5 * i);
    S.M[0] = 1.0f; srand(3);
    for (; pic < 20000; pic++) {
        if (pic % 900 == 0) for (int i = 0; i < 20; i++) pt[i].nu = (uint16_t)(3 + rand() % 126);   /* a load: other meshes at the same addresses */
        const int from = pic / 500 % 12, np = 1 + pic / 700 % 8;
        for (int i = from; i < from + np; i++) for (int k = 0; k < 1 + (int)(pic / 300 % 5); k++) {
            float B[16] = { 0 }; const float a = ang[i][k] += (rand() % 100) * 0.003f;
            B[0] = B[5] = cosf(a); B[1] = sinf(a); B[4] = -B[1]; B[10] = 1;
            part = &pt[i]; uint32_t *to; const uint32_t co = 0xFF000000u + (uint32_t)i;
            for (uint32_t j = 0; j < part->nu; j++) { float f[3] = { 5, 6, 1 }; memcpy(U + UW * j + 1, f, 12); U[UW * j + 4] = 0; }
            all++;
            if (kept_light(B, co, 1, &to)) {
                taken++;
                const uint32_t c = U[4], w = c & 0xFFFF;
                for (uint32_t j = 0; j < part->nu; j++) bad += U[UW * j + 4] != c;
                bad += c >> 16 != (uint32_t)i + 1 || was[w].pic != pic - 1 || 2.0f - 2.0f * cosf(was[w].a - a) > 0.05f;
            } else if (to) {
                tag = (tag + 1) & 0xFFFF; was[tag].pic = pic; was[tag].a = a;
                for (uint32_t j = 0; j < part->nu; j++) to[j] = (uint32_t)(i + 1) << 16 | tag;
            }
        }
    }
    printf("kept_light: %u of %u taken, %u wrong: %s\n", taken, all, bad, bad || taken < all / 5 ? "FAIL" : "PASS");
    return bad || taken < all / 5;
}
C
} > $T/t.c
[ -z "$KL" ] || sed -i -e "$( [ "$KL" = -DBAD1 ] && echo 's/KP.e\[i\].made == now - 1/1/' || { [ "$KL" = -DBAD2 ] && echo 's/d < 0.03f \* s/1/' || echo 's/KP.e\[i\].nu != nu/0/'; } )" $T/t.c
gcc -std=gnu11 -O1 -g -Wall -fsanitize=address,undefined $T/t.c -o $T/t -lm && $T/t
