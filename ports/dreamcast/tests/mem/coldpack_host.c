/* Host check of a DCC1 COLD.BIN (src/mem/tools/coldpack.py) with the port's own decoder (src/platform/dc_inflate.c),
 * reading each page the way src/mem/dc_cold.c does: whole sectors into a 32-sector bounce buffer, inflate from
 * bounce + offset % 2048 into a 64 KiB frame (stored pages: sectors straight into the frame).
 *   cc -O2 -Isrc/platform tests/mem/coldpack_host.c -o build-mem/coldpack_host
 *   coldpack_host COLD.BIN IMAGE.bin      -> "COLDPACK_HOST OK pages N ..." or "FAIL ..." (exit 1) */
#include "../../src/platform/dc_inflate.c"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PAGE 0x10000u
#define SCT 2048u

static uint8_t *slurp(const char *p, size_t *n) {
    FILE *f = fopen(p, "rb");
    if (!f) { perror(p); exit(2); }
    fseek(f, 0, SEEK_END); *n = (size_t)ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *b = malloc(*n + 1);
    if (fread(b, 1, *n, f) != *n) { perror(p); exit(2); }
    fclose(f);
    return b;
}
static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: coldpack_host COLD.BIN IMAGE.bin\n"); return 2; }
    size_t zn, in;
    uint8_t *z = slurp(argv[1], &zn), *img = slurp(argv[2], &in);
    static uint8_t bounce[PAGE], frame[PAGE];
    static dc_inflate_ctx ctx;
    if (zn < 32 || memcmp(z, "DCC1", 4)) { printf("COLDPACK_HOST FAIL not DCC1\n"); return 1; }
    uint32_t ver = rd32(z + 4), page = rd32(z + 8), np = rd32(z + 12), size = rd32(z + 16), toff = rd32(z + 20);
    if (ver != 1 || page != PAGE || size != in || np != (size + PAGE - 1) / PAGE) {
        printf("COLDPACK_HOST FAIL header ver %u page %u np %u size %u (image %zu)\n", ver, page, np, size, in);
        return 1;
    }
    unsigned long stored = 0, sct = 0, zbytes = 0;
    double t_infl = 0;
    for (uint32_t i = 0; i < np; i++) {
        uint32_t o = rd32(z + toff + 8 * i), l = rd32(z + toff + 8 * i + 4), want = size - i * PAGE < PAGE ? size - i * PAGE : PAGE;
        memset(frame, 0xA5, sizeof frame);
        if (l & 0x80000000u) {
            l &= ~0x80000000u;
            if (o % SCT || l != want || o + l > zn) { printf("COLDPACK_HOST FAIL page %u stored entry %08x+%08x\n", i, o, l); return 1; }
            memcpy(frame, z + o, l); stored++; sct += (l + SCT - 1) / SCT;
        } else {
            uint32_t s0 = o / SCT, ns = (o % SCT + l + SCT - 1) / SCT;
            if (ns > PAGE / SCT || o + l > zn) { printf("COLDPACK_HOST FAIL page %u entry %08x+%08x spans %u sectors\n", i, o, l, ns); return 1; }
            size_t have = zn - (size_t)s0 * SCT, take = (size_t)ns * SCT < have ? (size_t)ns * SCT : have;
            memset(bounce, 0, sizeof bounce);
            memcpy(bounce, z + (size_t)s0 * SCT, take);
            clock_t c0 = clock();
            long got = dc_inflate_ex(&ctx, frame, PAGE, bounce + o % SCT, l, NULL, NULL);
            t_infl += (double)(clock() - c0) / CLOCKS_PER_SEC;
            if (got != (long)want) { printf("COLDPACK_HOST FAIL page %u inflated %ld bytes, want %u\n", i, got, want); return 1; }
            sct += ns; zbytes += l;
        }
        if (memcmp(frame, img + (size_t)i * PAGE, want)) { printf("COLDPACK_HOST FAIL page %u content differs\n", i); return 1; }
    }
    printf("COLDPACK_HOST OK pages %u (stored %lu), image %u -> file %zu bytes, sectors %lu (plain %u), host inflate %.1f us/page\n",
           np, stored, size, zn, sct, (size + SCT - 1) / SCT, np > stored ? t_infl * 1e6 / (double)(np - stored) : 0.0);
    return 0;
}
