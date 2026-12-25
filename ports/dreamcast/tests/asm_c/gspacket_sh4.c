/* On the SH-4 (Flycast): the assembly copy of src/platform/dc_gspacket.c (gp_fill) against words copied one by one, for 0..70 qwords, every
 * 16-byte source alignment; the lines behind the packet stay as they were. Then the time of a 5- and a 12-qword copy, both ways.
 * The packets around it are checked against the translation on the host (test_gspacket.sh). sh tests/asm_c/gspacket_sh4.sh */
#include <kos.h>
#include <stdio.h>
#include "../../src/platform/dc_gspacket.c"
uint32_t func_00222AB0(uint32_t a) { return a; }
uint32_t func_00537AE0(uint32_t a, uint32_t b, uint32_t c) { return a + b + c; }
uint32_t __real_func_004E4930(uint32_t a, uint32_t b, uint32_t c) { return a + b + c; }
uint32_t __real_func_004E5E40(uint32_t a) { return a; }
uint32_t __real_func_0052CF60(uint32_t a) { return a; }
uint32_t __wrap_func_00537B60(uint32_t a, uint32_t b) { return a + b; }
static uint32_t src[4 * 80] __attribute__((aligned(32))), dst[4 * 96] __attribute__((aligned(64)));
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static __attribute__((noinline)) void fill_(uint32_t d, uint32_t s, uint32_t n) { gp_fill(d, s, n); }
static __attribute__((noinline)) void copy_(uint32_t d, uint32_t s, uint32_t n) { gp_copy(d, s, n); }
int main(void) {
    int bad = 0, seen = 0;
    for (int it = 0; it < 6000; it++) {
        const uint32_t n = it % 71, o = (rnd() & 7) * 4, line = (n + 1) & ~1u;
        for (int k = 0; k < 4 * 80; k++) src[k] = rnd();
        for (int k = 0; k < 4 * 96; k++) dst[k] = 0xA5000000u + k;
        fill_((uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)(src + o) + (rnd() & 15), n);   /* the low address bits do not count */
        for (uint32_t k = 0; k < 4 * 96; k++)
            if (k < 4 * n ? dst[k] != src[o + k] : k >= 4 * line && dst[k] != 0xA5000000u + k) { if (bad++ < 5) printf("GSPACKET_SH4 n %d word %d: %08x\n", (int)n, (int)k, (unsigned)dst[k]); }
        if (n && dst[4 * n - 1] != 0xA5000000u + 4 * n - 1) seen++;
        unsigned fpscr; __asm__("sts fpscr,%0" : "=r"(fpscr)); if (fpscr & 0x180000) bad++;   /* SZ and PR as before */
    }
    for (int n = 5; n <= 12; n += 7) for (int m = 0; m < 2; m++) {
        const uint64_t t = timer_ns_gettime64();
        for (int k = 0; k < 100000; k++) (m ? copy_ : fill_)((uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)src, n);
        printf("GSPACKET_SH4 %s of %d qwords: %d ns\n", m ? "words" : "pairs", n, (int)((timer_ns_gettime64() - t) / 100000));
    }
    printf("GSPACKET_SH4 %s: 6000 copies, %d written, %d wrong\nGSPACKET_SH4 DONE\n", bad || seen < 5900 ? "FAIL" : "PASS", seen, bad);
    return 0;
}
