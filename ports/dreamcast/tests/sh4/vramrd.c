/* dc_vram_eq_lines (src/mem/dc_vramrd.h), the SH-4 assembly, on sh4run: every single wrong bit of every word is found, in its line, for 1 to 8
 * lines; the same bit wrong in two words too; words past the range do not count. No cache there: that the words come from VRAM is zv_selftest's (boot, stats builds). */
#include <stdio.h>
#include "bare.c"
#ifndef VR_FILE
#define VR_FILE "mem/dc_vramrd.h"
#endif
#include VR_FILE
static uint32_t v[80] __attribute__((aligned(32))), m[82] __attribute__((aligned(32))), rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
int main(int c, char **p) {
    unsigned bad = 0, n = 0;
    (void)c; (void)p;
    for (unsigned off = 0; off <= 2; off += 2) for (unsigned l = 1; l <= 8; l++) {
        for (unsigned i = 0; i < 64; i++) v[i] = m[i + off] = rnd();
        for (unsigned i = 8 * l; i < 72; i++) v[i] = ~m[i + off];      /* behind the range: all wrong */
        bad += dc_vram_eq_lines(v, m + off, l) != l; n++;
        for (unsigned w = 0; w < 8 * l; w++) for (unsigned b = 0; b < 32; b++) {
            v[w] ^= 1u << b;
            bad += dc_vram_eq_lines(v, m + off, l) != w / 8; n++;
            const unsigned w2 = rnd() % (8 * l);
            if (w2 != w) { v[w2] ^= 1u << b; bad += dc_vram_eq_lines(v, m + off, l) != (w < w2 ? w : w2) / 8; n++; v[w2] ^= 1u << b; }
            v[w] ^= 1u << b;
        }
    }
    bad += dc_vram_eq_lines(v, m, 0) != 0;
    printf("VRAMRD %s: %d cases, %d wrong\n", bad ? "FAIL" : "PASS", n, bad);
    return 0;
}
