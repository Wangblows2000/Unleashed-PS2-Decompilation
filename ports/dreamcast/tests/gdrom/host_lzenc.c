/* Host test: the AFS LZ encoder (assets/tools/dclz.c) against the COLD.BIN packer's parsers it must equal
 * (src/mem/tools/coldlz.c compress / compress_opt), on the raw bytes of every stream of a real LZ ONEPS2.AFS
 * ('DCZ3' entries, own 'DCZ4' rows; every STRIDE-th one, starting at PHASE). Output bytes must be identical (the
 * afs_cache entries stay valid); prints the time of each parser.
 * usage: host_lzenc LZ.AFS [STRIDE [PHASE]] */
#include "../../assets/tools/dclz.c"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static uint32_t rd(const uint8_t *b) { return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24); }
static double t_ref[2], t_new[2];
static unsigned long long nraw;
static uint32_t nfail;
static void one(const uint8_t *z, uint32_t zl, uint32_t rl) {
    static uint8_t raw[PAGE], a[PAGE * 2], b[PAGE * 2];
    uint32_t ca, cb;
    double t0;
    if (dc_lzs_decode(raw, rl, z, zl, 0, 0) != (long)rl) { nfail++; return; }
    nraw += rl;
    t0 = now(); ca = compress(raw, rl, a); t_ref[0] += now() - t0;
    t0 = now(); cb = dclz_lazy(raw, rl, b); t_new[0] += now() - t0;
    if (ca != cb || memcmp(a, b, ca)) { if (nfail++ < 5) printf("FAIL lazy parse differs (%u vs %u bytes)\n", ca, cb); }
    t0 = now(); ca = compress_opt(raw, rl, a); t_ref[1] += now() - t0;
    t0 = now(); cb = dclz_opt(raw, rl, b); t_new[1] += now() - t0;
    if (ca != cb || memcmp(a, b, ca)) { if (nfail++ < 5) printf("FAIL optimal parse differs (%u vs %u bytes)\n", ca, cb); }
}
int main(int argc, char **argv) {
    FILE *f;
    uint8_t *img;
    long sz;
    uint32_t n, i, k, ns = 0, stride = argc > 2 ? (uint32_t)atoi(argv[2]) : 1, phase = argc > 3 ? (uint32_t)atoi(argv[3]) : 0, seen = 0;
    if (argc < 2 || !(f = fopen(argv[1], "rb"))) return 2;
    fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
    img = malloc((size_t)sz);
    if (fread(img, 1, (size_t)sz, f) != (size_t)sz) return 2;
    fclose(f);
    n = rd(img + 4);
    for (i = 0; i < n; i++) {
        uint32_t off = rd(img + 8 + 8 * i), size = rd(img + 12 + 8 * i), j;
        const uint8_t *e = img + off;
        int dup = 0;
        if (!size) continue;
        for (j = 0; j < i && !dup; j++) dup = rd(img + 8 + 8 * j) == off;
        if (dup) continue;
        if (!memcmp(e, "DCZ3", 4)) { if (seen++ % stride == phase) { one(e + 16, rd(e + 8), rd(e + 4)); ns++; } }
        else if (!memcmp(e, "DCZ4", 4))
            for (k = 0; k < rd(e + 8); k++) {
                const uint8_t *row = e + 16 + 16 * k;
                uint32_t src = rd(row + 8), zl = rd(row + 12);
                if (src == 0xFFFFFFFFu || src < off || src + zl > off + size) continue;
                if (seen++ % stride == phase) { one(img + src, zl, rd(row + 4)); ns++; }
            }
    }
    printf("host_lzenc: %u streams, %.1f MB; lazy %.2f s -> %.2f s, optimal %.2f s -> %.2f s (%.2f MB/s -> %.2f MB/s both); %u failures\n",
           ns, nraw / 1e6, t_ref[0], t_new[0], t_ref[1], t_new[1], nraw / 1e6 / (t_ref[0] + t_ref[1]),
           nraw / 1e6 / (t_new[0] + t_new[1]), nfail);
    return nfail != 0;
}
