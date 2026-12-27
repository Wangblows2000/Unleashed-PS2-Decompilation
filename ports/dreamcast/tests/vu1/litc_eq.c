/* dc_lit_c (dc_skin_sh4.c) against the two loops it replaces, dc_lit_l and dc_skin_c as they were at 33f247f63 (tests/vu1/litc_eq.sh renames them): every byte of a colour within 1 (FIPR for FTRV), the
 * other words of the entries untouched, the callee's registers kept.  Runs on the SH-4 (emulator) */
#include <kos.h>
#include <stdint.h>
#include <string.h>
void dc_lit_c(const float *C, const uint32_t *nrm, uint32_t *d, uint32_t n, uint32_t or_); void dc_strip_xm(const float *m);
void ref_dc_lit_l(const uint32_t *nrm, float *l, uint32_t n); void ref_dc_skin_c(const float *C, const float *l, uint32_t *d, uint32_t n, uint32_t or_);
static uint32_t rnd(void) { static uint32_t x = 2463534242u; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return x; }
static float rf(float a, float b) { return a + (b - a) * (float)(rnd() >> 8) * (1.0f / 16777216.0f); }
static float N[16] __attribute__((aligned(32))), C[16] __attribute__((aligned(32))), l[3 * 70] __attribute__((aligned(32)));
static uint32_t R[6 * 70], A[8 * 68] __attribute__((aligned(32))), B[8 * 68] __attribute__((aligned(32)));
int main(void) {
    uint32_t bad = 0, one = 0, vs = 0, sat = 0, dark = 0, regs = 0; uint64_t ta = 0, tb = 0;
    for (int c = 0; c < 20000; c++) {
        const uint32_t n = c < 256 ? 1 + c % 64 : 1 + rnd() % 64, co = rnd() & 0xFF000000u; const float s = c & 1 ? 1.0f / 32767 : 1.0f / 4096;
        for (int i = 0; i < 16; i++) { N[i] = i % 4 == 3 ? (float)(i == 15) : i < 12 ? rf(-1, 1) * s : rf(-0.2f, 0.2f); C[i] = i % 4 == 3 ? 0.0f : rf(0, rnd() & 7 ? 100 : 400) * 0x1p23f; }
        if (c & 2) N[12] = N[13] = N[14] = 0.0f;
        if (!(c & 15)) memset(C + 4 * (rnd() & 3), 0, 12);
        for (int i = 0; i < 6 * 70; i++) R[i] = rnd();
        for (int i = 0; i < 8 * 68; i++) A[i] = B[i] = rnd();
        const uint32_t o = rnd() & 1;                             /* (a record need not start a line) */
        dc_strip_xm(N); uint64_t t0 = timer_ns_gettime64(); ref_dc_lit_l(R + 4 + 6 * o, l, n); ref_dc_skin_c(C, l, A + 8, n, co); uint64_t t1 = timer_ns_gettime64(); ta += t1 - t0;
        dc_strip_xm(N);
        register float k12 __asm__("fr12") = 12.5f, k15 __asm__("fr15") = 15.5f; __asm__ volatile("" : "+f"(k12), "+f"(k15));
        t0 = timer_ns_gettime64(); dc_lit_c(C, R + 4 + 6 * o, B + 8, n, co); tb += timer_ns_gettime64() - t0;
        __asm__ volatile("" : "+f"(k12), "+f"(k15)); regs += k12 != 12.5f || k15 != 15.5f;
        for (uint32_t i = 0; i < 8 * 68; i++) {
            if (A[i] == B[i]) continue;
            int m = 0; for (int k = 0; k < 32; k += 8) { int d = (int)(A[i] >> k & 255) - (int)(B[i] >> k & 255); if (d < 0) d = -d; if (d > m) m = d; }
            if ((i & 7) == 6 && i >= 8 && i < 8 + 8 * n && m <= 1 && A[i] >> 24 == B[i] >> 24) one++; else if (bad++ < 8) printf("LITC_EQ case %d n %lu word %lu: %08lx, before %08lx\n", c, (unsigned long)n, (unsigned long)i, (unsigned long)B[i], (unsigned long)A[i]);
        }
        for (uint32_t i = 0; i < n; i++) { const uint32_t w = A[14 + 8 * i]; sat += (w & 255) == 255; dark += !(w & 0xFFFFFF); }
        vs += n;
    }
    printf("LITC_EQ: 20000 runs, %lu vertices (%lu with a full byte, %lu black): %lu wrong, %lu one step off, registers %lu; ns a vertex %lu -> %lu: %s\n", (unsigned long)vs, (unsigned long)sat, (unsigned long)dark,
           (unsigned long)bad, (unsigned long)one, (unsigned long)regs, (unsigned long)(ta / vs), (unsigned long)(tb / vs), bad || regs ? "FAIL" : "PASS");
    printf("LITC_EQ DONE\n");
    for (;;) thd_sleep(1000);
}
