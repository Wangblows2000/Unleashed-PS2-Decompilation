/* Host check: every file id of a Dreamcast ONEPS2.AFS decodes, with the runtime decoder (src/platform/dc_inflate.c),
 * to exactly the bytes the same id gives in a reference AFS (e.g. the verified zlib build). Proves that a re-encoded
 * (7-Zip DEFLATE), deduplicated or leaf-shared ('DCZ2' segment list, build_dc_afs.py --leaf-share) AFS is equivalent
 * for the game. DCZ2 checks: header in bounds, segments sorted by src, every stream inside the file and inflating to
 * exactly raw_len, and the segments tiling [0, raw size) with no gap or overlap.
 * Build: cc -O2 -Isrc/platform assets/tools/afs_equiv.c src/platform/dc_inflate.c src/platform/dc_lzs.c -o build-assets/afs_equiv
 * Run:   build-assets/afs_equiv NEW.AFS REF.AFS */
#include "dc_inflate.h"
#include "dc_lzs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

typedef struct { FILE *f; uint32_t n; uint8_t *tab; } Afs;

static int afs_open(Afs *a, const char *p) {
    uint8_t h[8];
    if (!(a->f = fopen(p, "rb")) || fread(h, 1, 8, a->f) != 8 || memcmp(h, "AFS", 4)) return -1;
    a->n = rd32(h + 4); a->tab = malloc(8 * (size_t)a->n);
    return fread(a->tab, 8, a->n, a->f) == a->n ? 0 : -1;
}

/* entry id -> decoded bytes (malloc), length in *len; NULL on error */
static uint8_t *afs_get(Afs *a, uint32_t id, long *len, int *packed) {
    uint32_t off = rd32(a->tab + 8 * id), sz = rd32(a->tab + 8 * id + 4);
    uint8_t *raw = malloc(sz ? sz : 1), *out;
    fseek(a->f, off, SEEK_SET);
    if (fread(raw, 1, sz, a->f) != sz) { free(raw); return NULL; }
    int lz = sz >= 16 && (!memcmp(raw, "DCZ3", 4) || !memcmp(raw, "DCZ4", 4));   /* LZ streams (dc_lzs.c), else DEFLATE */
    if (sz >= 16 && (!memcmp(raw, "DCZ2", 4) || !memcmp(raw, "DCZ4", 4))) {
        uint32_t usz = rd32(raw + 4), ns = rd32(raw + 8), hb = rd32(raw + 12), k, prev = 0;
        uint8_t *cov, *z;
        *packed = 2;
        if (hb != 16 + 16 * ns || hb > sz) { free(raw); return NULL; }
        out = malloc(usz + 16); cov = calloc(usz ? usz : 1, 1);
        for (k = 0; k < ns; k++) {
            const uint8_t *e = raw + 16 + 16 * k;
            uint32_t oo = rd32(e), rl = rd32(e + 4), src = rd32(e + 8), zl = rd32(e + 12), b;
            if (src < prev || oo + rl > usz || oo + rl < oo) goto bad;
            prev = src;
            for (b = oo; b < oo + rl; b++) { if (cov[b]) goto bad; cov[b] = 1; }
            z = malloc(zl ? zl : 1);
            fseek(a->f, src, SEEK_SET);
            if (src == 0xFFFFFFFFu) { memset(out + oo, 0, rl); free(z); continue; }
            if (fread(z, 1, zl, a->f) != zl || (lz ? dc_lzs_decode(out + oo, rl, z, zl, 0, 0) : dc_inflate(out + oo, rl + 16 > usz + 16 - oo ? usz + 16 - oo : rl + 16, z, zl)) != (long)rl) { free(z); goto bad; }
            free(z);
        }
        for (k = 0; k < usz; k++) if (!cov[k]) goto bad;
        free(cov); free(raw); *len = usz; return out;
    bad:
        free(cov); free(out); free(raw); return NULL;
    }
    *packed = sz >= 16 && (!memcmp(raw, "DCZ1", 4) || !memcmp(raw, "DCZ3", 4));
    if (!*packed) { *len = sz; return raw; }
    {
        uint32_t usz = rd32(raw + 4), zsz = rd32(raw + 8);
        if (16 + zsz > sz) { free(raw); return NULL; }
        out = malloc(usz + 16);
        *len = lz ? dc_lzs_decode(out, usz, raw + 16, zsz, 0, 0) : dc_inflate(out, usz + 16, raw + 16, zsz);
        free(raw);
        if (*len != (long)usz) { free(out); return NULL; }
        return out;
    }
}

int main(int argc, char **argv) {
    Afs n, r;
    uint32_t i, fail = 0, packed = 0, seg = 0;
    unsigned long long bytes = 0;
    if (argc < 3 || afs_open(&n, argv[1]) || afs_open(&r, argv[2])) { fprintf(stderr, "usage: afs_equiv NEW.AFS REF.AFS\n"); return 2; }
    if (n.n != r.n) { printf("afs_equiv: FAIL id count %u != %u\n", n.n, r.n); return 1; }
    for (i = 0; i < n.n; i++) {
        long ln, lr; int pn, pr;
        uint8_t *bn = afs_get(&n, i, &ln, &pn), *br = afs_get(&r, i, &lr, &pr);
        if (!bn || !br || ln != lr || memcmp(bn, br, (size_t)ln)) {
            if (fail++ < 10) printf("afs_equiv: id %u differs (%ld vs %ld bytes)\n", i, bn ? ln : -1L, br ? lr : -1L);
        }
        packed += pn == 1; seg += pn == 2; bytes += bn ? (unsigned long long)ln : 0;
        free(bn); free(br);
    }
    printf("afs_equiv: %s %u ids, %u DCZ1 + %u DCZ2 decoded by dc_inflate, %.1f MB decoded, %u mismatches\n",
           fail ? "FAIL" : "OK", n.n, packed, seg, bytes / 1e6, fail);
    return fail != 0;
}
