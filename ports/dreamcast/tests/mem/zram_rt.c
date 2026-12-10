/* Host round-trip test for the dc_zram codec (src/mem/dc_zram.c compiled for x86 with -DDC_ZR_TEST).
 *   cc -O2 -DDC_ZR_TEST -Isrc tests/mem/zram_rt.c src/mem/dc_zram.c -o build-mem/zram_rt
 *   build-mem/zram_rt FILE[:PAGES] ...   (PAGES 64 KiB pages sampled evenly from FILE, default 64)
 * Also runs synthetic pages (zero, fill, random, sparse, ramp, float structs). Every page that compresses must decode
 * bit-exactly; pages are run back to back so the never-cleared hash table carries stale entries between them.
 * Probe check: each page is also compressed with the probe off; a page the probe refuses that would fit is a
 * false refusal (reported; exit 1). Exit 0 = all round trips exact and no false refusal. */
#include "mem/dc_zram.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
extern int dc_zr_noprobe;
static uint32_t page[DC_ZR_PAGE / 4 + 8], out[DC_ZR_PAGE / 4], back[DC_ZR_PAGE / 4 + 8];   /* page: the codec may read 1 word past a page (DC: next frame / RAM mirror) */
static unsigned long npages, nfit, nref, nfalse, bad; static unsigned long long bytes_out; static double tc, td;
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static void one(const char *what, long idx) {
    const uint32_t cap = DC_ZR_MAXLEN;
    dc_zr_noprobe = 0;
    double t0 = now();
    uint32_t n = dc_lz_compress((const uint8_t *)page, (uint8_t *)out, cap);
    tc += now() - t0;
    npages++;
    if (n) {
        if (n > cap || (n & 3)) { printf("FAIL %s #%ld: bad length %u\n", what, idx, n); bad++; return; }
        memset(back, 0xCD, sizeof back);   /* + guard words: the decoder must not write past the page */
        t0 = now();
        dc_lz_decompress((const uint8_t *)out, n, (uint8_t *)back);
        td += now() - t0;
        if (memcmp(back, page, DC_ZR_PAGE)) { printf("FAIL %s #%ld: round trip mismatch (len %u)\n", what, idx, n); bad++; return; }
        for (int k = 0; k < 8; k++) if (back[DC_ZR_PAGE / 4 + k] != 0xCDCDCDCDu) { printf("FAIL %s #%ld: wrote past the page\n", what, idx); bad++; return; }
        nfit++; bytes_out += n;
    } else {
        nref++;
        dc_zr_noprobe = 1;
        uint32_t m = dc_lz_compress((const uint8_t *)page, (uint8_t *)out, cap);
        dc_zr_noprobe = 0;
        if (m) {   /* probe or early abort refused a page that fits */
            dc_lz_decompress((const uint8_t *)out, m, (uint8_t *)back);
            if (memcmp(back, page, DC_ZR_PAGE)) { printf("FAIL %s #%ld: round trip mismatch (noprobe, len %u)\n", what, idx, m); bad++; }
            printf("false refusal %s #%ld: fits in %u\n", what, idx, m); nfalse++;
        }
    }
}
static uint32_t rng = 12345;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }
static void synth(void) {
    memset(page, 0, DC_ZR_PAGE); one("zero", 0);
    for (int k = 0; k < 16384; k++) { page[k] = 0x3F800000u; } one("fill", 0);
    for (int k = 0; k < 16384; k++) { page[k] = rnd(); } one("random", 0);
    memset(page, 0, DC_ZR_PAGE); for (int k = 0; k < 300; k++) page[rnd() & 16383] = rnd(); one("sparse", 0);
    for (int k = 0; k < 16384; k++) { page[k] = k; } one("ramp", 0);
    for (int k = 0; k < 16384; k++) { page[k] = (k & 7) == 0 ? 0x80000000u + (k << 4) : (k & 7) < 4 ? 0x3F800000u : (rnd() & 0xFF); } one("structs", 0);
    for (int k = 0; k < 16384; k++) { page[k] = k < 8192 ? rnd() : 0; } one("half-random", 0);
    for (int k = 0; k < 16384; k++) { page[k] = k >= 8192 ? rnd() : 0; } one("random-tail", 0);
    for (int k = 0; k < 16384; k++) { page[k] = (k % 3) ? 0x01020304u : 0x05060708u; } one("period3", 0);
    for (int k = 0; k < 16384; k++) { page[k] = (k & 1) ? 0 : 0x11111111u * (k & 15); } one("period2", 0);
}
int main(int argc, char **argv) {
    synth();
    printf("%-40s %6s %6s %6s %7s\n", "source", "pages", "fit", "ratio", "false");
    printf("%-40s %6lu %6lu %6.2f %7lu\n", "synthetic", npages, nfit, nfit ? (double)nfit * 65536 / bytes_out : 0, nfalse);
    for (int a = 1; a < argc; a++) {
        char path[1024]; long want = 64;
        snprintf(path, sizeof path, "%s", argv[a]);
        char *c = strrchr(path, ':'); if (c) { want = atol(c + 1); *c = 0; }
        FILE *f = fopen(path, "rb"); if (!f) { perror(path); return 2; }
        fseek(f, 0, SEEK_END); long sz = ftell(f), np = sz / DC_ZR_PAGE;
        unsigned long p0 = npages, f0 = nfit, x0 = nfalse; unsigned long long b0 = bytes_out;
        for (long k = 0; k < want && k < np; k++) {
            long pg = np <= want ? k : k * np / want;
            fseek(f, pg * (long)DC_ZR_PAGE, SEEK_SET);
            if (fread(page, 1, DC_ZR_PAGE, f) != DC_ZR_PAGE) break;
            one(path, pg);
        }
        fclose(f);
        printf("%-40.40s %6lu %6lu %6.2f %7lu\n", path, npages - p0, nfit - f0, nfit > f0 ? (double)(nfit - f0) * 65536 / (bytes_out - b0) : 0, nfalse - x0);
    }
    printf("total: %lu pages, %lu fit (ratio %.2f), %lu refused (%lu false), %lu FAILED; host %.1f us/compress %.1f us/decompress\n",
           npages, nfit, nfit ? (double)nfit * 65536 / bytes_out : 0, nref, nfalse, bad, tc * 1e6 / npages, nfit ? td * 1e6 / nfit : 0);
    return bad || nfalse ? 1 : 0;
}
