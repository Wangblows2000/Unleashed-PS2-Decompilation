/* stk.c: misses of the SH-4's operand cache (16 KiB, direct mapped) if the main thread's stack lay k * STEP bytes further down, from the cache simulator's data traces (docs/SH4_PERF.md).
 * usage: gcc -O2 -o stk stk.c; [N=positions] [FIX=_end] ./stk 8cff0000 8d000000 STEP WINDOW.dtr...
 * FIX: leave out everything below the program's _end (variables, constants), which tools/prof/order_text.py can place round the stack itself; prefetches are not in the traces */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int c, char **v) {
    uint32_t lo = strtoul(v[1], 0, 16), hi = strtoul(v[2], 0, 16), step = atoi(v[3]); int n = getenv("N") ? atoi(getenv("N")) : 16384 / step; static uint32_t tot[2048];
    for (int f = 4; f < c; f++) {
        FILE *p = fopen(v[f], "rb"); fseek(p, 0, 2); long z = ftell(p) / 4; rewind(p); uint32_t *d = malloc(4 * z); z = fread(d, 4, z, p); fclose(p);
        { long q = 0; const uint32_t fx = getenv("FIX") ? strtoul(getenv("FIX"), 0, 16) : 0; for (long i = 0; i < z; i++) if (d[i] < 0xA0000000u && !(d[i] >= 0x8c000000u && d[i] < fx)) d[q++] = d[i]; z = q; }
        long m = 0; uint32_t last = ~0u; for (long i = 0; i < z; i++) { uint32_t l = d[i] >> 5; if (l != last) d[m++] = last = l; }
        printf("%s %ld accesses, %ld after squeezing:", v[f], z, m);
        uint32_t best = ~0u, bk = 0;
        for (int k = 0; k < n; k++) {
            uint32_t tag[512], s = k * step / 32, a = lo >> 5, b = (hi >> 5) - a, x = 0; for (int i = 0; i < 512; i++) tag[i] = ~0u;
            for (long i = 0; i < m; i++) { uint32_t l = d[i]; if (l - a < b) l -= s; uint32_t *t = &tag[l & 511]; x += *t != l; *t = l; }
            tot[k] += x; if (k == 0) printf(" base %u", x); if (x < best) best = x, bk = k;
        }
        printf(" best %u at -%u\n", best, bk * step); free(d);
    }
    int best = 0; for (int k = 0; k < n; k++) if (tot[k] < tot[best]) best = k;
    printf("base %u best %u at -%d bytes\n", tot[0], tot[best], best * step);
    for (int k = 0; k < n; k++) printf("%d:%u%c", k * step, tot[k], k % 8 == 7 ? '\n' : ' ');
    return 0;
}
