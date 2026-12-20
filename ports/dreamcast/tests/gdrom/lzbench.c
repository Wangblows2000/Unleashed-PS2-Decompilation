/* SH-4 decode cost of the ONEPS2.AFS stream codecs, from RAM: raw DEFLATE (dc_inflate_ex, 'DCZ1'/'DCZ2') vs LZ4
 * sequences (dc_lzs_decode, 'DCZ3'/'DCZ4') on the same real streams (tests/gdrom/mk_lzbench.py sample, linked in).
 * Input in 32 KiB refill spans like the ADXF ring; output into one 64 KiB buffer; CRC of every output checked.
 * Per deflate-ratio class: raw bytes, best-of-3 time per codec. Timings are from the machine it runs on (flycast:
 * EMULATOR numbers; Flycast does not model the SH-4 caches). Serial: "LZB: ..." lines, ends with "LZB: done".
 * LZB_OLD: a second LZ decoder (dc_lzs_decode_old, e.g. an earlier dc_lzs.c: make ... LZS_OLD=path) timed too.
 * Build/run: make -f tests/gdrom/Makefile lzbench / runlzbench */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include "dc_inflate.h"
#include "dc_lzs.h"
#ifdef LZB_OLD
long dc_lzs_decode_old(uint8_t *out, size_t cap, const uint8_t *in, size_t in_len, dc_inflate_refill refill, void *user);
#define NCODEC 3
#else
#define NCODEC 2
#endif
static const char *const codec_name[3] = { "deflate", "lz", "lz_old" };

KOS_INIT_FLAGS(INIT_DEFAULT);
extern const uint8_t lzb_blob[];
__asm__(".section .rodata\n.balign 32\n.global _lzb_blob\n_lzb_blob:\n.incbin \"" LZB_BIN "\"\n.previous\n");

static uint32_t crc_tab[256];
static uint32_t crc32b(const uint8_t *p, uint32_t n) {
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = crc_tab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}
typedef struct { const uint8_t *p; uint32_t left; } SRC;
static int refill(void *user, const uint8_t **p, size_t *n) {
    SRC *s = user;
    uint32_t k = s->left < 32768u ? s->left : 32768u;
    if (!k) return 1;
    *p = s->p; *n = k; s->p += k; s->left -= k;
    return 0;
}
static dc_inflate_ctx ctx;
static uint8_t out[65536 + 64] __attribute__((aligned(32)));
#define NCLS 4
static const char *const cls_name[NCLS] = { "deflate<10%", "10-30%", "30-60%", ">=60%" };

int main(int argc, char **argv) {
    uint32_t n = *(const uint32_t *)lzb_blob, i, rep, bad = 0;
    const uint32_t *h = (const uint32_t *)(lzb_blob + 4);
    const uint8_t **zd = malloc(n * sizeof *zd), **zl = malloc(n * sizeof *zl);
    uint64_t best[NCODEC][NCLS], raw[NCLS] = { 0 }, zin[NCODEC][NCLS] = { { 0 } };
    const uint8_t *p = lzb_blob + 4 + 16 * n;
    (void)argc; (void)argv;
    for (i = 0; i < 256; i++) { uint32_t c = i; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; crc_tab[i] = c; }
    for (i = 0; i < n; i++) {
        zd[i] = p; p += (h[4 * i + 1] + 3) & ~3u;
        zl[i] = p; p += (h[4 * i + 2] + 3) & ~3u;
    }
    memset(best, 0xFF, sizeof best);
    printf("LZB: %u streams\n", (unsigned)n);
    for (rep = 0; rep < 3; rep++) {
        for (int codec = 0; codec < NCODEC; codec++) {
            uint64_t t[NCLS] = { 0 };
            for (i = 0; i < n; i++) {
                uint32_t rl = h[4 * i], dl = h[4 * i + 1], ll = h[4 * i + 2], c = dl * 10u < rl ? 0 : dl * 10u < rl * 3u ? 1 : dl * 10u < rl * 6u ? 2 : 3;
                SRC s = { codec ? zl[i] : zd[i], codec ? ll : dl };
                long r;
                uint64_t t0 = timer_us_gettime64();
#ifdef LZB_OLD
                if (codec == 2) r = dc_lzs_decode_old(out, rl, 0, 0, refill, &s); else
#endif
                r = codec ? dc_lzs_decode(out, rl, 0, 0, refill, &s) : dc_inflate_ex(&ctx, out, rl, 0, 0, refill, &s);
                t[c] += timer_us_gettime64() - t0;
                if (r != (long)rl || crc32b(out, rl) != h[4 * i + 3]) { if (bad++ < 5) printf("LZB: BAD stream %u codec %d\n", (unsigned)i, codec); }
                if (!rep) { if (!codec) raw[c] += rl; zin[codec][c] += codec ? ll : dl; }
            }
            for (int c = 0; c < NCLS; c++) if (t[c] < best[codec][c]) best[codec][c] = t[c];
        }
    }
#ifdef LZB_OLD
    {
        uint64_t to = 0, tn = 0;
        for (int c = 0; c < NCLS; c++) { to += best[2][c]; tn += best[1][c]; }
        printf("LZB: lz %lu us vs lz_old %lu us: new/old time %.3f (EMULATOR)\n", (unsigned long)tn, (unsigned long)to, (double)tn / to);
    }
#endif
    (void)codec_name;
    {
        uint64_t R = 0, T[2] = { 0, 0 }, Z[2] = { 0, 0 };
        for (int c = 0; c < NCLS; c++) {
            if (!raw[c]) continue;
            printf("LZB: class %-12s raw %7lu B  deflate %7lu B %6lu us %5.2f MB/s | lz %7lu B %6lu us %5.2f MB/s | lz/deflate time %.2f size %.2f\n",
                   cls_name[c], (unsigned long)raw[c], (unsigned long)zin[0][c], (unsigned long)best[0][c], (double)raw[c] / best[0][c],
                   (unsigned long)zin[1][c], (unsigned long)best[1][c], (double)raw[c] / best[1][c],
                   (double)best[1][c] / best[0][c], (double)zin[1][c] / zin[0][c]);
            R += raw[c]; T[0] += best[0][c]; T[1] += best[1][c]; Z[0] += zin[0][c]; Z[1] += zin[1][c];
        }
        printf("LZB: all raw %lu B: deflate %lu B %lu us (%.2f MB/s), lz %lu B %lu us (%.2f MB/s); lz/deflate time %.3f size %.3f; %u bad (EMULATOR)\n",
               (unsigned long)R, (unsigned long)Z[0], (unsigned long)T[0], (double)R / T[0], (unsigned long)Z[1], (unsigned long)T[1],
               (double)R / T[1], (double)T[1] / T[0], (double)Z[1] / Z[0], (unsigned)bad);
    }
    printf("LZB: done\n");
    return 0;
}
