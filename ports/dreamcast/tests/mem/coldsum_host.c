/* host: src/mem/dc_coldsum.h sum64k == tools/coldsum.py (the COLDSUM.BIN writer) on random, sparse and constant pages.
 * usage: coldsum_host IMAGE SUMS  (writes both; the Makefile runs coldsum.py on IMAGE and compares) */
#include <stdio.h>
#include <stdlib.h>
#include "mem/dc_coldsum.h"
#define NP 96
int main(int argc, char **argv) {
    static uint32_t pg[DC_COLDSUM_PAGE / 4];
    if (argc != 3) return 2;
    FILE *fi = fopen(argv[1], "wb"), *fs = fopen(argv[2], "wb");
    if (!fi || !fs) return 2;
    uint32_t x = 0x9E3779B9u;
    for (int p = 0; p < NP; p++) {
        for (uint32_t i = 0; i < DC_COLDSUM_PAGE / 4; i++) {
            x ^= x << 13; x ^= x >> 17; x ^= x << 5;
            pg[i] = p % 4 == 0 ? x : p % 4 == 1 ? (x & 0xFF ? 0 : x) : p % 4 == 2 ? 0xFFFFFFFFu * (uint32_t)(p & 4 ? 1 : i & 1) : x & 0x00FF00FFu;
        }
        if (p == NP - 1) { pg[0] ^= 1u; }
        uint32_t s = sum64k(pg);
        if (fwrite(pg, 1, sizeof pg, fi) != sizeof pg || fwrite(&s, 4, 1, fs) != 1) return 2;   /* little-endian hosts */
    }
    fclose(fi); fclose(fs);
    return 0;
}
