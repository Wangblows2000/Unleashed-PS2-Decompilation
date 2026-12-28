/* dc_strip_sh4.c dc_near_k against the loop it replaces in dc_strip.c keep: sh tests/sh4/near_k.sh.  Refusals and "behind" the same but within the rows' slack, no batch
 * less among those that may be cut, the two ends within 2^-18 of their size */
#include <stdint.h>
#include <math.h>
#include "dc_nnmesh.h"
uint32_t dc_near_k(const float *c, const uint16_t *q, uint32_t n, float *o);
static void ch(int c) { register int r4 __asm__("r4") = c; __asm__ __volatile__("trapa #0" : : "r"(r4) : "memory"); }
static void str(const char *s) { while (*s) ch(*s++); }
static void dec(uint32_t v) { if (v > 9) dec(v / 10); ch('0' + v % 10); }
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float fr(float a, float b) { return a + (b - a) * (float)(rnd() >> 8) * 0x1p-24f; }
static dc_nnmesh_pk_t P[66] __attribute__((aligned(32)));
int main(void) {
    uint32_t bad = 0, cut = 0, more = 0, behind = 0, all = 0;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | 1u | 1u << 18);
    for (uint32_t k = 0; k < 2000; k++) {
        const uint32_t nb = 1 + rnd() % 60, nc = !(rnd() & 7); const float s = fr(0.001f, 0.1f), sp = fr(100.0f, 65535.0f), lo = rnd() & 1 ? 0.0f : fr(0.1f, 3.0f), gb = rnd() % 9 ? fr(0.5f, 3.0f) : 3.0e38f * s;
        const float w0 = fr(-1, 1) * s, w1 = fr(-1, 1) * s, w2 = fr(-1, 1) * s, wc = fr(-1.2f, 1.0f) * 65536.0f * s, n = sqrtf(w0 * w0 + w1 * w1 + w2 * w2) * 1.001f;
        const float e = (fabsf(wc) + 65536.0f * (fabsf(w0) + fabsf(w1) + fabsf(w2))) * 0x1p-15f;
        for (uint32_t i = 0; i < 66; i++) {
            dc_nnmesh_pk_t *const t = P + i;
            t->ns = (3 + rnd() % 24) << 26 | (rnd() & 0x3FFFFFF); t->r = (uint16_t)(rnd() % 3000); t->rs = rnd(); t->z = rnd();
            for (int j = 0; j < 3; j++) t->q[j] = (uint16_t)(65535.0f - fr(0, sp));
        }
        float bm = 3.0e38f, fm = -3.0e38f, B = 3.0e38f; uint32_t need = 0, least = 0, most = 0, seen = 0, near = 0;
        for (uint32_t i = 0; i < nb; i++) {
            const dc_nnmesh_pk_t *const t = P + i;
            const float r = (float)t->r, c = ((w0 * (float)t->q[0] + w1 * (float)t->q[1]) + w2 * (float)t->q[2]) + wc, d = r * n + e, b = c - d, f = c + d, sl = e * 0.25f;
            const uint32_t v = t->ns >> 26;
            if (f > fm) fm = f;
            if (b < B) B = b;
            if (f < lo - sl) { behind++; continue; }
            seen = 1; if (f < lo + sl) near = 1;
            if (!(b > lo)) bm = lo; else if (b < bm) bm = b;
            if (!(b > lo) || !(b > gb * r)) need += v;
            if (b < lo + sl || b < gb * r + sl) most += v;
            if (f > lo + sl && (b < lo - sl || b < gb * r - sl)) least += v;
        }
        const float i = 1.0f / n, c[7] = { w0 * i, w1 * i, w2 * i, (wc - e - lo) * i, gb * i, nc ? -3.0e38f : -2.0f * e * i, lo * i };
        float o[2] = { 3.0e38f, -3.0e38f };
        const uint32_t g = dc_near_k(c, P->q, nb, o);
        const float F = o[1] * n + 2.0f * e + lo, bn = o[0] > 0.0f ? o[0] * n + lo : lo, tol = e * 0.25f;
        all += nb; if (!nc) { cut += need; more += g - need; }
        uint32_t w = 0;
        if (!(fabsf(F - fm) <= tol)) w |= 1;
        if (nc) { if (!(B > lo + tol) && !(B < lo - tol)) continue; if ((B > lo) != (o[0] > 0.0f)) w |= 2; if (!(B > lo)) goto end; }
        if (!near && (o[1] < c[5]) != !seen) w |= 4;
        if (seen && !near && !(fabsf(bn - bm) <= tol)) w |= 8;
        if (g < least || g > most) w |= 16;
    end:
        if (w && bad++ < 5) { str("NEAR_K case "); dec(k); str(" wrong "); dec(w); str("\n"); }
    }
    str("NEAR_K "); str(bad ? "FAIL " : "PASS "); dec(all); str(" batches, "); dec(behind); str(" behind; vertices that may be cut "); dec(cut); str(", asked for besides "); dec(more); ch('\n');
    { register int r4 __asm__("r4") = bad != 0; __asm__ __volatile__("trapa #1" : : "r"(r4)); }
    return 0;
}
