/* Host test for src/platform/dc_inflate.c against zlib.
 *  1. synthetic raw-deflate streams (levels 0..9, sync/full flushes = empty stored blocks after Huffman blocks,
 *     random data = stored blocks) decoded whole and with random input spans (1 byte .. 64 KiB);
 *  2. every DCZ1 entry of a Dreamcast ONEPS2.AFS (optional argv[1]) decoded with random spans, compared with zlib.
 * Build/run: tests/gdrom/Makefile `make host` (output build-gdrom/host_inflate). */
#include "dc_inflate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

static uint32_t rng = 12345;
static uint32_t rnd(void) { rng = rng * 1103515245u + 12345u; return rng >> 8; }

typedef struct { const uint8_t *p; size_t n, off; int mode; } SRC;
static int refill(void *u, const uint8_t **p, size_t *n) {
    SRC *s = u; size_t k;
    if (s->off >= s->n) return 1;
    k = s->mode == 0 ? 1 : s->mode == 1 ? 1 + rnd() % 64 : 1 + rnd() % 65536;
    if (k > s->n - s->off) k = s->n - s->off;
    *p = s->p + s->off; *n = k; s->off += k;
    return 0;
}

static unsigned yields;
static void yfn(void) { yields++; }

static int check(const uint8_t *z, size_t zn, const uint8_t *raw, size_t rn, const char *what) {
    static dc_inflate_ctx c;
    uint8_t *o = malloc(rn + 64);
    int fail = 0, mode;
    long r = dc_inflate(o, rn + 64, z, zn);
    if (r != (long)rn || memcmp(o, raw, rn)) { printf("FAIL whole %s: %ld want %zu\n", what, r, rn); fail++; }
    for (mode = 0; mode < 3; mode++) {
        SRC s = { z, zn, 0, mode };
        if (mode == 0 && zn > 200000) continue;     /* 1-byte spans: small streams only */
        memset(o, 0xA5, rn);
        r = dc_inflate_ex(&c, o, rn + 64, 0, 0, refill, &s);
        if (r != (long)rn || memcmp(o, raw, rn)) { printf("FAIL spans%d %s: %ld want %zu\n", mode, what, r, rn); fail++; }
    }
    for (mode = 0; mode < 6; mode++) {   /* dc_inflate_head (page re-reads: output buffer exactly cap bytes), yield hook */
        SRC s = { z, zn, 0, 2 };
        size_t cap = 1 + rnd() % rn;
        uint8_t *h = malloc(cap);
        c.yield = yfn; c.yield_bytes = 1 + rnd() % 4096;
        r = dc_inflate_head(&c, h, cap, refill, &s);
        c.yield = 0;
        if (r != (long)cap || memcmp(h, raw, cap)) { printf("FAIL head %s: %ld want %zu\n", what, r, cap); fail++; }
        free(h);
    }
    free(o);
    return fail;
}

static int synthetic(void) {
    int fail = 0, level, t;
    for (t = 0; t < 40; t++) {
        size_t rn = 1 + rnd() % 300000, i = 0, zcap;
        uint8_t *raw = malloc(rn), *z;
        z_stream zs;
        while (i < rn) {   /* runs of text-like, random and repeated bytes */
            size_t run = 1 + rnd() % 20000, k, kind = rnd() % 3;
            for (k = 0; k < run && i < rn; k++, i++)
                raw[i] = kind == 0 ? (uint8_t)("unleashed dreamcast "[rnd() % 20]) : kind == 1 ? (uint8_t)rnd() : (uint8_t)(i / 97);
        }
        level = t % 10;
        zcap = compressBound(rn) + 1024;
        z = malloc(zcap);
        memset(&zs, 0, sizeof zs);
        deflateInit2(&zs, level, Z_DEFLATED, -15, 9, t & 1 ? Z_FILTERED : Z_DEFAULT_STRATEGY);
        zs.next_out = z; zs.avail_out = (uInt)zcap;
        for (i = 0; i < rn;) {   /* feed in pieces with random flush modes: empty stored blocks mid-stream */
            size_t k = 1 + rnd() % 70000; int fl = rnd() % 4 == 0 ? Z_SYNC_FLUSH : rnd() % 4 == 0 ? Z_FULL_FLUSH : Z_NO_FLUSH;
            if (k > rn - i) k = rn - i;
            zs.next_in = raw + i; zs.avail_in = (uInt)k; i += k;
            deflate(&zs, i == rn ? Z_FINISH : fl);
        }
        { char what[64]; snprintf(what, sizeof what, "synthetic %d (level %d, %zu bytes)", t, level, rn);
          fail += check(z, zs.total_out, raw, rn, what); }
        deflateEnd(&zs); free(z); free(raw);
    }
    printf("synthetic: %s (yields %u)\n", fail ? "FAIL" : "ok (40 streams x 4 decode modes + 6 heads)", yields);
    return fail;
}

static int afs(const char *path) {
    FILE *f = fopen(path, "rb");
    uint8_t h[8], *tab;
    uint32_t n, i, nz = 0;
    int fail = 0;
    if (!f || fread(h, 1, 8, f) != 8 || memcmp(h, "AFS", 4)) { printf("FAIL open %s\n", path); return 1; }
    n = h[4] | h[5] << 8 | h[6] << 16 | (uint32_t)h[7] << 24;
    tab = malloc(n * 8); if (fread(tab, 8, n, f) != n) return 1;
    for (i = 0; i < n; i++) {
        uint32_t off, sz, rawn, zn; uint8_t *e, *raw; uLongf rl; char what[48];
        memcpy(&off, tab + i * 8, 4); memcpy(&sz, tab + i * 8 + 4, 4);
        if (sz < 16) continue;
        e = malloc(sz); fseek(f, off, SEEK_SET); if (fread(e, 1, sz, f) != sz) { fail++; free(e); continue; }
        if (memcmp(e, "DCZ1", 4)) { free(e); continue; }
        memcpy(&rawn, e + 4, 4); memcpy(&zn, e + 8, 4);
        raw = malloc(rawn + 1);
        { z_stream zs; memset(&zs, 0, sizeof zs); inflateInit2(&zs, -15); zs.next_in = e + 16; zs.avail_in = zn;
          zs.next_out = raw; zs.avail_out = rawn; inflate(&zs, Z_FINISH); rl = zs.total_out; inflateEnd(&zs); }
        snprintf(what, sizeof what, "afs id %u", (unsigned)i);
        if (rl != rawn) { printf("FAIL zlib %s\n", what); fail++; }
        else fail += check(e + 16, zn, raw, rawn, what);
        nz++; free(raw); free(e);
    }
    printf("afs: %u DCZ1 entries checked: %s\n", (unsigned)nz, fail ? "FAIL" : "ok");
    fclose(f); free(tab);
    return fail;
}

int main(int argc, char **argv) {
    int fail = synthetic();
    if (argc > 1) fail += afs(argv[1]);
    printf(fail ? "INFLATE TEST: FAILED (%d)\n" : "INFLATE TEST: ALL OK\n", fail);
    return fail != 0;
}
