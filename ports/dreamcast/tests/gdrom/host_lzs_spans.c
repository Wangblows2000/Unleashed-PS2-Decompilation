/* Host test: dc_lzs_decode input-span and head handling on every LZ stream of a real ONEPS2.AFS ('DCZ3' entries,
 * 'DCZ4' rows). Reference = the one-span decode (afs_equiv proves it equal to the DEFLATE AFS); then each stream is
 * decoded again with the input cut into random spans of 1..16, 1..300 and 1..9000 bytes, and as a head of random
 * length, and must match with a guard after the output untouched.
 * usage: host_lzs_spans LZ.AFS */
#include "dc_lzs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t rd32(const uint8_t *b) { return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24); }
static unsigned seed = 99;
static unsigned rnd(unsigned n) { seed = seed * 1103515245u + 12345u; return (seed >> 8) % n; }
typedef struct { const uint8_t *p; uint32_t left, maxspan; } SRC;
static int refill(void *user, const uint8_t **p, size_t *n) {
    SRC *s = user;
    uint32_t k = 1 + rnd(s->maxspan);
    if (!s->left) return 1;
    if (k > s->left) k = s->left;
    *p = s->p; *n = k; s->p += k; s->left -= k;
    return 0;
}
static uint8_t ref[65536 + 64], got[65536 + 64];
static int check(const uint8_t *z, uint32_t zl, uint32_t rl) {
    static const uint32_t spans[3] = { 16, 300, 9000 };
    memset(ref, 0xA5, sizeof ref);
    if (dc_lzs_decode(ref, rl, z, zl, 0, 0) != (long)rl) return -1;
    for (int v = 0; v < 4; v++) {
        uint32_t cap = v < 3 ? rl : 1 + rnd(rl);
        SRC s = { z, zl, v < 3 ? spans[v] : 64 };
        memset(got, 0x5A, sizeof got);
        if (dc_lzs_decode(got, cap, 0, 0, refill, &s) != (long)cap || memcmp(got, ref, cap)) return -2 - v;
        for (uint32_t g = cap; g < cap + 64; g++) if (got[g] != 0x5A) return -10 - v;
    }
    return 0;
}
int main(int argc, char **argv) {
    FILE *f;
    uint8_t *img;
    long sz;
    uint32_t n, i, ns = 0, fail = 0;
    unsigned long long out = 0;
    if (argc < 2 || !(f = fopen(argv[1], "rb"))) return 2;
    fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
    img = malloc((size_t)sz);
    if (fread(img, 1, (size_t)sz, f) != (size_t)sz) return 2;
    fclose(f);
    n = rd32(img + 4);
    for (i = 0; i < n; i++) {
        uint32_t off = rd32(img + 8 + 8 * i), size = rd32(img + 12 + 8 * i), k, j;
        const uint8_t *e = img + off;
        int dup = 0;
        if (!size) continue;
        for (j = 0; j < i && !dup; j++) dup = rd32(img + 8 + 8 * j) == off;   /* aliased ids: checked once */
        if (dup) continue;
        if (!memcmp(e, "DCZ3", 4)) {
            int r = check(e + 16, rd32(e + 8), rd32(e + 4));
            if (r && fail++ < 10) printf("FAIL id %u (DCZ3) %d\n", (unsigned)i, r);
            ns++; out += rd32(e + 4);
        } else if (!memcmp(e, "DCZ4", 4)) {
            for (k = 0; k < rd32(e + 8); k++) {
                const uint8_t *row = e + 16 + 16 * k;
                uint32_t rl = rd32(row + 4), src = rd32(row + 8), zl = rd32(row + 12);
                int r;
                if (src == 0xFFFFFFFFu || src < off || src + zl > off + size) continue;   /* SKIP / another entry's */
                r = check(img + src, zl, rl);
                if (r && fail++ < 10) printf("FAIL id %u row %u %d\n", (unsigned)i, (unsigned)k, r);
                ns++; out += rl;
            }
        }
    }
    printf("host_lzs_spans: %u streams, %.1f MB, 4 span/head variants each, %u failures\n", (unsigned)ns, out / 1e6, (unsigned)fail);
    return fail != 0;
}
