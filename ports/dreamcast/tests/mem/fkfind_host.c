/* fk_find / fk_name of src/mem/dc_cold.c (cut out by fkfind_host.sh) against a search of all keys: names given, moved and asked for at random. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define FK_N 96u
static struct { uint32_t sa, eo; } fkey[FK_N];
#include "fk.h"
static uint32_t all(uint32_t sa, uint32_t eo) { uint32_t k = 0; while (k < FK_N && !(fkey[k].sa == sa && fkey[k].eo == eo)) k++; return k; }
int main(void) {
    unsigned bad = 0, hit = 0; unsigned long steps = 0, asks = 0;
    for (int i = 0; i < 2000000; i++) {
        const uint32_t sa = 45000u + (uint32_t)(rand() % 6) * 1237u, eo = ((uint32_t)(rand() % 40) << 16) + (rand() % 3 ? 0 : 0x800u * (uint32_t)(rand() % 3)) + (uint32_t)(rand() % 4 == 0);
        const uint32_t k = all(sa, eo);
        bad += fk_find(sa, eo) != k; hit += k < FK_N; asks++;
        for (uint32_t j = *fk_chain(sa, eo); j; j = fk_next[j - 1]) if (++steps > 100000000u) { puts("FKFIND FAIL: endless chain"); return 1; }
        if (k == FK_N && !(rand() % 8)) fk_name((uint32_t)rand() % FK_N, sa, eo);
    }
    printf("FKFIND %s: %lu asks, %u held, chain length %lu.%02lu, %u wrong\n", bad || !hit ? "FAIL" : "PASS", asks, hit, steps / asks, steps * 100 / asks % 100, bad);
    return bad || !hit;
}
