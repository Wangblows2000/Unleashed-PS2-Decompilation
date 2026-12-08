/* Host micro-benchmark: dc_inflate output MB/s over the first N MB of DCZ1 entries (relative comparison only). */
#include "dc_inflate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); uint8_t h[8], *tab; uint32_t n, i; double tsum = 0; uint64_t out = 0;
    if (!f || fread(h, 1, 8, f) != 8) return 1;
    n = h[4] | h[5] << 8 | h[6] << 16 | (uint32_t)h[7] << 24; tab = malloc(n * 8); if (fread(tab, 8, n, f) != n) return 1;
    for (i = 0; i < n && out < 200u << 20; i += 7) {
        uint32_t off, sz, rn, zn; uint8_t *e, *o; struct timespec a, b;
        memcpy(&off, tab + i * 8, 4); memcpy(&sz, tab + i * 8 + 4, 4);
        if (sz < 16) continue;
        e = malloc(sz); fseek(f, off, SEEK_SET); if (fread(e, 1, sz, f) != sz) return 1;
        memcpy(&rn, e + 4, 4); memcpy(&zn, e + 8, 4); o = malloc(rn);
        clock_gettime(CLOCK_MONOTONIC, &a);
        if (dc_inflate(o, rn, e + 16, zn) != (long)rn) { printf("FAIL %u\n", i); return 1; }
        clock_gettime(CLOCK_MONOTONIC, &b);
        tsum += (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) * 1e-9; out += rn; free(e); free(o);
    }
    printf("host inflate: %.1f MB out in %.2f s = %.1f MB/s\n", out / 1e6, tsum, out / 1e6 / tsum);
    return 0;
}
