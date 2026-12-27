/* tools/maskwatch.py's stubs on sh4run: every argument, the result and r8-r14 pass through; hits only with IMASK, with BL or on the interrupt thread */
#include <stdint.h>
int printf(const char *, ...);
extern uint8_t dc_maskwatch_ran[]; extern const uint16_t dc_maskwatch_n;
void *thd_current = (void *)1, *dc_ps2k_intc_thr = (void *)2;
static uint32_t hits, fnseen, srseen, prseen;
void dc_maskwatch_hit(uint32_t fn, uint32_t pr, uint32_t sr) {      /* as a printf does: every scratch register gone */
    hits++; fnseen = fn; prseen = pr; srseen = sr;
    __asm__ volatile("mov #0,r1\n mov r1,r2\n mov r1,r3\n mov r1,r4\n mov r1,r5\n mov r1,r6\n mov r1,r7\n fldi0 fr4\n fldi0 fr5\n fldi0 fr6\n fldi0 fr7\n"
                     " fldi0 fr8\n fldi0 fr9\n fldi0 fr10\n fldi0 fr11" ::: "r1", "r2", "r3", "r4", "r5", "r6", "r7", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
}
typedef struct { uint32_t v[5]; } big;
extern big __wrap_f0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
extern uint32_t __wrap_f1(uint32_t, uint32_t), __wrap_f2(void);
big __real_f0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, float g, float h, float i, float j, float k, float l, float m, float n) {
    big r = { { a + 2 * b + 3 * c + 4 * d, e + 5 * f, (uint32_t)(int)(g + 2 * h + 3 * i + 4 * j), (uint32_t)(int)(k + 5 * l + 6 * m + 7 * n), 77 } }; return r;
}
uint32_t __real_f1(uint32_t a, uint32_t b) { return a * 3 + b; }
uint32_t __real_f2(void) { return 9; }
static void sr(uint32_t v) { register uint32_t r4 __asm__("r4") = v; __asm__ volatile("trapa #3" :: "r"(r4)); }
int main(void) {
    uint32_t bad = 0, want = 0;
    for (uint32_t t = 0; t < 40; t++) {
        const int m = t % 5;                        /* 1: masked, 2: interrupt thread, 3: other bits only, 4: BL */
        sr(0x40000000u | (m == 1 ? 0x10u << (t / 5 & 3) : m == 3 ? 0x20000101u : m == 4 ? 0x10000000u : 0)); thd_current = (void *)(m == 2 ? 2 : 1);
        const big r = __wrap_f0(t, 2, 3, 4, 5, 6, 1.f, 2.f, 3.f, 4.f, 5.f, 6.f, 7.f, 8.f);
        const uint32_t h0 = hits, f0 = fnseen; const uint32_t x = __wrap_f1(t, 7), h1 = hits;
        if (m == 1 || m == 2 || m == 4) { want += 2; bad += f0 != (uint32_t)__real_f0 || fnseen != (uint32_t)__real_f1 || prseen - (uint32_t)main > 0x400 || !(srseen >> 30); }
        bad += h0 + (h1 - h0) != want || r.v[0] != t + 4 + 9 + 16 || r.v[1] != 35 || r.v[2] != 30 || r.v[3] != 133 || r.v[4] != 77 || x != t * 3 + 7;
    }
    bad += dc_maskwatch_n != 3 || dc_maskwatch_ran[0] != 1 || dc_maskwatch_ran[1] != 1 || dc_maskwatch_ran[2] != 0;
    bad += __wrap_f2() != 9 || dc_maskwatch_ran[2] != 1;
    printf("maskwatch: %u hits, %u bad: %s\n", hits, bad, bad ? "FAIL" : "PASS"); return 0;
}
