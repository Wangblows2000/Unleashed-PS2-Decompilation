/* dc_strip.c: colours without lights, the second layer's colours copied (skin_cu2.sh) */
#include <stdint.h>
int printf(const char *, ...); void *memcpy(void *, const void *, unsigned);
void dc_skin_c(const float *, const float *, uint32_t *, uint32_t, uint32_t); void dc_strip_xm(const float *);
typedef struct { int16_t n[3]; } dc_nm1_sk_t; typedef struct { uint8_t a, b; uint16_t n; } dc_nm1_run_t;
void dc_skin_lc(const float *, const int16_t *, uint32_t *, const dc_nm1_run_t *, uint32_t, const float *, uint32_t), dc_skin_lf(const float *, const float *, uint32_t *, uint32_t, uint32_t);
#define dc_nm1_runs(p) ((const dc_nm1_run_t *)0)
void dc_lit_c(const float *, const uint32_t *, uint32_t *, uint32_t, uint32_t);
#define A32 __attribute__((aligned(32)))
#define AI static inline
#define NI static __attribute__((noinline))
#define UW 6
typedef uint32_t __attribute__((may_alias)) u32a;
enum { N = 130 };
static uint32_t U_[8 + UW * N] A32, U2[UW * N] A32, V[8 + UW * N] A32, V2[UW * N] A32, D[2][8 * N] A32, rec[6 * (N + 4)];
#define U (U_ + 8)
static struct { float C[16]; } SL A32; static float C2[16] A32, LN[16] A32, nl[3 * (N + 4)]; static struct { uint32_t nu, nr; } P = { 0, 1 }, *const part = &P; static struct { uint32_t k, n; } ln;   /* (one run of two bones) */
static float li[3 * (N + 4)], I4[16] A32; static uint32_t T[8 * (N + 2)] A32;
static uint32_t s = 1;
static uint32_t rnd(void) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static float rf(void) { return (float)(rnd() >> 8) * 0x1p-24f; }
static uint32_t fu(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
#include "cut.inc"
static void xm(const float *m) { __asm__ volatile("fschg\n\tfmov @%0+,xd0\n\tfmov @%0+,xd2\n\tfmov @%0+,xd4\n\tfmov @%0+,xd6\n\tfmov @%0+,xd8\n\tfmov @%0+,xd10\n\tfmov @%0+,xd12\n\tfmov @%0+,xd14\n\tfschg" : "+r"(m) : : "memory"); }
static void ref(const float *C, uint32_t *u, uint32_t n, uint32_t o) { dc_skin_c(C, li, T, n, o); for (uint32_t i = 0; i < n; i++) u[UW * i + 4] = T[8 * i + 6]; }
/* kind 0: lights; 1: none (0 or -0); 2: one factor alone.  Constants from 0 to twice a byte's 256, now and then exactly 2^31, as the game's white */
static void mat(float *C, uint32_t kind) {
    for (int i = 0; i < 16; i++) {
        C[i] = (i & 3) == 3 && i < 12 ? 0.0f : i < 12 ? (kind ? (rnd() & 1 ? 0.0f : -0.0f) : rf() * 0x1p30f) : rnd() & 3 ? rf() * 0x1p32f : 0x1p31f;
    }
    if (kind == 2) { static const uint8_t k[9] = { 0, 1, 2, 4, 5, 6, 8, 9, 10 }; C[k[rnd() % 9]] = 0x1p29f; }
}
int main(void) {
    uint32_t bad = 0, lit = 0, eq = 0, fl = 0;
    for (int i = 0; i < 16; i++) LN[i] = i % 5 ? 0.0f : i < 12 ? 1.0f / 32767.0f : 1.0f;
    for (int i = 0; i < 16; i += 5) I4[i] = 1.0f;
    for (int c = 0; c < 400; c++) {
        P.nu = 3 + rnd() % 126;
        mat(SL.C, rnd() % 3); mat(C2, rnd() % 3);
        if (rnd() & 1) { for (int i = 0; i < 16; i++) C2[i] = SL.C[i]; if (rnd() & 1) { const int i = (int)(rnd() & 14); C2[i] = C2[i] * 0.5f + 0x1p24f; } }
        for (int i = 0; i < 3 * (N + 4); i++) li[i] = 2.0f * (nl[i] = rf());
        const uint32_t env = rnd() & 1, rgb = rnd() & 1 ? 0 : rnd() & 0x00FFFFFFu, c1 = rgb | rnd() << 24, c2 = (rnd() & 3 ? rgb : rnd() & 0x00FFFFFFu) | rnd() << 24; const int s1 = rnd() % 5 ? 1 : -1;
        for (int i = 0; i < 8 + UW * N; i++) U_[i] = V[i] = rnd();
        for (int i = 0; i < UW * N; i++) U2[i] = V2[i] = rnd();
        cu_two(C2, env ? U2 : U - 4, s1, c1, c2, 0, 0, I4); eq += s1 > 0 && same_c(C2, c1 ^ c2); fl += flat(C2);
        ref(C2, env ? V2 : V + 4, P.nu, c2); if (s1 > 0) ref(SL.C, V + 8, P.nu, c1);
        for (int i = 0; i < 8 + UW * N; i++) bad += U_[i] != V[i];
        for (int i = 0; i < UW * N; i++) bad += U2[i] != V2[i];
        if (flat(SL.C)) {
            for (int i = 0; i < 6 * (N + 4); i++) rec[i] = rnd();
            for (int i = 0; i < 8 * N; i++) D[0][i] = D[1][i] = rnd();
            fill(D[0] + 6, P.nu, 8, flat_word(SL.C, c1)); xm(LN); dc_lit_c(SL.C, rec, D[1], P.nu, c1);
            for (int i = 0; i < 8 * N; i++) lit += D[0][i] != D[1][i];
        }
    }
    printf("SKIN_CU2: 400 parts, %u copied, %u without lights, %u words differ, dc_lit_c %u: %s\n", eq, fl, bad, lit, bad || lit || !eq || !fl ? "FAIL" : "PASS");
    return 0;
}
