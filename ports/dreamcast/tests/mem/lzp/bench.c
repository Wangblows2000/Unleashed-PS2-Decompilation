/* SH-4 decode time of src/mem/dc_lzp.c on a real packed COLD.BIN (tests/mem/lzp/run.sh): the CLZ1 file is linked
 * into this ELF (blob.S, .incbin); every compressed page is copied to the end of a 64 KiB frame and decoded in place,
 * as dc_lzp_read_page does after its read. Prints per page "LZP p <page> cs <bytes> us <decode us> h <FNV-1a of the
 * page>" and a summary; check.py compares the hashes with the plain image. Baseline: a 64 KiB memcpy. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#define DC_LZP_HOST 1   /* decoder only (no dc_disc reader) */
#include "../../../src/mem/dc_lzp.c"

extern const uint8_t lzp_blob[], lzp_blob_end[];
static uint8_t frame[DC_LZP_PAGE] __attribute__((aligned(32))), frame2[DC_LZP_PAGE] __attribute__((aligned(32)));

static uint32_t fnv(const uint8_t *p, uint32_t n) { uint32_t h = 2166136261u; while (n--) { h ^= *p++; h *= 16777619u; } return h; }

int main(void) {
    printf("LZP start\n");
    const dc_lzp_hdr *h = (const dc_lzp_hdr *)lzp_blob;
    const dc_lzp_ent *e = (const dc_lzp_ent *)(lzp_blob + sizeof *h);
    if (h->magic != DC_LZP_MAGIC) { printf("LZP bad blob\nLZP DONE\n"); return 0; }
    uint64_t tot = 0, totc = 0; uint32_t n = 0, worst = 0, bad = 0;
    uint8_t side[DC_LZP_SIDE];
    for (uint32_t p = 0; p < h->npages; p++) {
        uint32_t len = h->plain_size - p * DC_LZP_PAGE < DC_LZP_PAGE ? h->plain_size - p * DC_LZP_PAGE : DC_LZP_PAGE;
        uint32_t info = e[p].info, cs = info & ~DC_LZP_RAW, nsct = (cs + 2047) / 2048;
        const uint8_t *src = lzp_blob + (size_t)e[p].sct * 2048;
        if (info & DC_LZP_RAW) { printf("LZP p %lu raw\n", (unsigned long)p); continue; }
        memcpy(frame + DC_LZP_PAGE - nsct * 2048, src, nsct * 2048);   /* what the sector read leaves */
        uint64_t t0 = timer_us_gettime64();
        int r = dc_lzp_decode(frame, len, frame + DC_LZP_PAGE - cs, cs, side);
        uint32_t us = (uint32_t)(timer_us_gettime64() - t0);
        if (r) bad++;
        tot += us; totc += cs; n++; if (us > worst) worst = us;
        printf("LZP p %lu cs %lu us %lu h %08lx%s\n", (unsigned long)p, (unsigned long)cs, (unsigned long)us,
               (unsigned long)fnv(frame, len), r ? " BAD" : "");
    }
    uint64_t t0 = timer_us_gettime64();
    for (int k = 0; k < 16; k++) { memcpy(frame2, frame, DC_LZP_PAGE); __asm__ volatile("" ::: "memory"); }
    uint32_t mus = (uint32_t)((timer_us_gettime64() - t0) / 16);
    printf("LZP summary: %lu pages decoded, %lu bad, decode avg %lu us worst %lu us per 64 KiB page, %llu compressed bytes; memcpy 64 KiB %lu us\n",
           (unsigned long)n, (unsigned long)bad, (unsigned long)(n ? tot / n : 0), (unsigned long)worst,
           (unsigned long long)totc, (unsigned long)mus);
    printf("LZP DONE\n");
    return 0;
}
