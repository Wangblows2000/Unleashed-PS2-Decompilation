/* dc_skin_sh4.c's dc_skin_e13, dc_skin_e13p, dc_skin_e12p, dc_skin_uv and dc_skin_rng against the separate loops and the C text, on sh4run -a (skin_two.sh) */
#include <stdint.h>
int printf(const char *, ...); void *memcpy(void *, const void *, unsigned);
void dc_skin_e1(const void *, const uint32_t *, uint32_t *, uint32_t, const float *); void dc_skin_e3(const void *, const uint32_t *, uint32_t *, uint32_t, const float *);
void dc_skin_e13(const void *, const uint32_t *, uint32_t *, uint32_t *, uint32_t, const float *, const float *);
void dc_skin_e13p(const void *, const uint32_t *, uint32_t *, uint32_t *, uint32_t, const float *, const float *);
void dc_skin_e12(const void *, const uint32_t *, uint32_t *, uint32_t, uint32_t *, int32_t, const float *); void dc_skin_e12p(const void *, const uint32_t *, uint32_t *, uint32_t, uint32_t *, int32_t, const float *);
void dc_skin_uv(uint32_t *, uint32_t); uint32_t dc_skin_rng(const uint32_t *, uint32_t, uint32_t *);
#define A32 __attribute__((aligned(32)))
enum { N = 304 };
#ifndef CASES
#define CASES 3000u
#endif
static uint32_t U[6 * 132] A32, U2[6 * 132] A32, D[4][8 * (N + 4)] A32; static uint16_t e[3 * (N + 4)]; static uint32_t s = 1;
static uint32_t rnd(void) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static float rf(void) { return (float)(int32_t)rnd() * 0x1p-31f; }
/* keeps the callee-saved float registers honest: they hold values over the call */
static uint32_t rng(const uint32_t *q, uint32_t n, uint32_t *o) {
    int32_t a = (int32_t)q[2], b = a; uint32_t m = 0;
    for (; n--; q += 6) { const int32_t z = (int32_t)q[2]; m |= (0x45000000u - (q[0] & 0x7FFFFFFFu)) | (0x45000000u - (q[1] & 0x7FFFFFFFu)) | (uint32_t)(z - 1); if (z < a) a = z; if (z > b) b = z; }
    o[0] = (uint32_t)a; o[1] = (uint32_t)b; return m >> 31;
}
int main(void) {
    uint32_t b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, sv = 0, out = 0;
    for (int c = 0; c < CASES; c++) {
        const uint32_t n = c < 40 ? 1 + (uint32_t)c : 1 + rnd() % N, o1 = 8 * (rnd() % 3 + 1), nu = c < 128 ? 1 + (uint32_t)c : 1 + rnd() % 128;
        const float uv[4] = { rf(), rf(), rf(), rf() }, m[16] __attribute__((aligned(8))) = { rf(), rf(), 0, 0, rf(), rf(), 0, 0, rf(), rf(), 1.0f };
        for (uint32_t i = 0; i < 6 * 132; i++) U[i] = rnd(), U2[i] = rnd();
        for (uint32_t i = 0; i < 3 * (N + 4); i++) e[i] = i % 3 ? (uint16_t)rnd() : (uint16_t)(24 * (rnd() & 127));
        for (uint32_t i = 0; i < 8 * (N + 4); i++) { D[0][i] = D[1][i] = rnd(); D[2][i] = D[3][i] = rnd(); }
        register float k0 __asm__("fr12") = uv[0], k1 __asm__("fr15") = uv[1]; __asm__("" : "+f"(k0), "+f"(k1));
        dc_skin_e13(e, U, D[1] + o1, D[3] + 8, n, uv, m);
        __asm__("" : "+f"(k0), "+f"(k1)); sv += k0 != uv[0] || k1 != uv[1];
        dc_skin_e1(e, U, D[0] + o1, n, uv); dc_skin_e3(e, U, D[2] + 8, n, m);
        for (uint32_t i = 0; i < 8 * (N + 4); i++) b1 += D[0][i] != D[1][i] || D[2][i] != D[3][i];
        dc_skin_uv(D[1] + o1, n);
        uint32_t *d = D[0] + o1; for (uint32_t i = n; i; i--, d += 8) { const uint32_t u = d[4] + 0x8000u, w = d[5] + 0x8000u; d[4] = (u & 0xFFFF0000u) | w >> 16; }
        for (uint32_t i = 0; i < 8 * (N + 4); i++) b2 += D[0][i] != D[1][i];
        d = D[2] + 8; for (uint32_t i = n; i; i--, d += 8) { const uint32_t u = d[4] + 0x8000u, w = d[5] + 0x8000u; d[4] = (u & 0xFFFF0000u) | w >> 16; }
        for (uint32_t i = 0; i < 8 * (N + 4); i++) { D[1][i] = i < o1 || i >= o1 + 8 * n ? D[0][i] : 0xDEADBEEFu; D[3][i] = i < 8 || i >= 8 + 8 * n ? D[2][i] : 0xDEADBEEFu; }
        __asm__("" : "+f"(k0), "+f"(k1));
        dc_skin_e13p(e, U, D[1] + o1, D[3] + 8, n, uv, m);
        __asm__("" : "+f"(k0), "+f"(k1)); sv += k0 != uv[0] || k1 != uv[1];
        for (uint32_t i = 0; i < 8 * (N + 4); i++) b4 += D[0][i] != D[1][i] || D[2][i] != D[3][i];
        const int32_t w = (int32_t)((const char *)U2 - (const char *)U);
        for (uint32_t i = 0; i < 8 * (N + 4); i++) { D[0][i] = D[1][i] = rnd(); D[2][i] = D[3][i] = rnd(); }
        dc_skin_e12(e, U, D[0] + o1, n, D[2] + 8, w, uv); dc_skin_uv(D[0] + o1, n); dc_skin_uv(D[2] + 8, n);
        __asm__("" : "+f"(k0), "+f"(k1));
        dc_skin_e12p(e, U, D[1] + o1, n, D[3] + 8, w, uv);
        __asm__("" : "+f"(k0), "+f"(k1)); sv += k0 != uv[0] || k1 != uv[1];
        for (uint32_t i = 0; i < 8 * (N + 4); i++) b5 += D[0][i] != D[1][i] || D[2][i] != D[3][i];
        for (uint32_t i = 0; i < nu; i++) for (int j = 1; j < 4; j++) { float f = j < 3 ? rf() * 2048.0f : 0.01f + rf() * rf() * 0.009f; if (!(rnd() & 511)) f *= j < 3 ? 3.0f : -1.0f; if (!(rnd() & 2047)) f = j < 3 ? 2048.0f : 0.0f; memcpy(U + 6 * i + j, &f, 4); if (!(rnd() & 4095)) U[6 * i + j] = 0x7FBFFFFFu; }
        uint32_t x[2], y[2]; const uint32_t a = rng(U + 1, nu, x), b = dc_skin_rng(U + 1, nu, y); b3 += a != b || x[0] != y[0] || x[1] != y[1]; out += a;
    }
    printf("SKIN_TWO: %u cases: e13 %u, e13p %u, e12p %u, saved registers %u, uv %u, range %u differ (%u parts outside): %s\n", CASES, b1, b4, b5, sv, b2, b3, out, b1 | b2 | b3 | b4 | b5 | sv || !out || out == CASES ? "FAIL" : "PASS");
    return 0;
}
