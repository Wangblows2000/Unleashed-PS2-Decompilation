/* Host test of the COLD.BIN page reader (src/mem/dc_lzp.c, the KOS build's code with a fake dc_disc over a file in
 * memory) on a packed file from src/mem/tools/coldlz.c: tests/mem/lzp/host.sh.
 *   host gen OUT          synthetic image: in-place hazards (zeros then random, random then zeros), runs, random,
 *                         offsets 1-3, long lengths, a partial last page
 *   host check PLAIN CLZ  every page through dc_lzp_read_page into an exactly 64 KiB frame (ASan: no write past it),
 *                         poisoned first, equal to the plain page and zero after the image's end; dc_lzp_read_pages
 *                         with several stage sizes; the plain image path; stale / corrupt index rejected; corrupt
 *                         blocks never write past the frame */
#include "../../../src/mem/dc_lzp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE DC_LZP_PAGE
static uint8_t *disc; static uint32_t disc_size;   /* the file the fake dc_disc reads */
int dc_disc_read(const dc_disc_file *f, uint32_t sct, uint32_t nsct, void *buf) {
    if (((uintptr_t)buf & 31) || (uint64_t)(f->lba + sct + nsct) * 2048 > ((disc_size + 2047) & ~2047u)) return -1;
    uint32_t o = (f->lba + sct) * 2048, n = nsct * 2048, have = o < disc_size ? disc_size - o : 0;
    memcpy(buf, disc + o, n < have ? n : have);
    if (n > have) memset((uint8_t *)buf + have, 0, n - have);   /* the last sector's tail */
    return 0;
}
int dc_disc_submit(dc_disc_req *r, int front) { (void)r; (void)front; return -1; }   /* no reader thread */
int dc_disc_wait(dc_disc_req *r) { (void)r; return -1; }

static uint8_t *load(const char *p, uint32_t *n) {
    FILE *f = fopen(p, "rb");
    if (!f) { perror(p); exit(2); }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *b = malloc((size_t)sz + 1);
    if (fread(b, 1, (size_t)sz, f) != (size_t)sz) exit(2);
    fclose(f); *n = (uint32_t)sz;
    return b;
}
static uint32_t rnd = 12345;
static uint8_t rb(void) { rnd = rnd * 1103515245u + 12345u; return (uint8_t)(rnd >> 16); }

static int gen(const char *out) {
    uint32_t np = 10, sz = (np - 1) * PAGE + 10000;
    uint8_t *b = calloc(np, PAGE);
    for (uint32_t i = 0; i < PAGE / 2; i++) b[0 * PAGE + PAGE / 2 + i] = rb();   /* zeros, then random */
    for (uint32_t i = 0; i < PAGE / 2; i++) b[1 * PAGE + i] = rb();              /* random, then zeros */
    /* page 2 all zeros */
    for (uint32_t i = 0; i < PAGE; i++) b[3 * PAGE + i] = rb();                  /* incompressible */
    for (uint32_t i = 0; i < PAGE; i++) b[4 * PAGE + i] = "ab"[i % 2] ^ (i % 997 == 0 ? rb() : 0);   /* offset 2 */
    for (uint32_t i = 0; i < PAGE; i++) b[5 * PAGE + i] = "xyz"[i % 3] ^ (i % 1301 == 0 ? rb() : 0); /* offset 3 */
    for (uint32_t i = 0; i < PAGE; i++) b[6 * PAGE + i] = (i / 300) & 1 ? 0x09 : rb();                /* runs of 300 */
    for (uint32_t i = 0; i < PAGE; i++) b[7 * PAGE + i] = (uint8_t)(i % 4 ? rb() & 7 : 0xE0 | (rb() & 3)); /* code-like */
    {   /* uniformly compressible (random picks of 16 random 4-byte words), random last 100: in place only with the side buffer */
        uint8_t w[64]; for (int k = 0; k < 64; k++) w[k] = rb();
        for (uint32_t i = 0; i < PAGE; i += 4) memcpy(b + 8 * PAGE + i, w + (rb() % 16) * 4, 4);
        for (uint32_t i = PAGE - 100; i < PAGE; i++) b[8 * PAGE + i] = rb();
    }
    for (uint32_t i = 0; i < 10000; i++) b[9 * PAGE + i] = (uint8_t)(i < 5000 ? 0x41 : rb());       /* partial last page */
    FILE *f = fopen(out, "wb");
    fwrite(b, 1, sz, f); fclose(f);
    return 0;
}

static const uint8_t *g_plain; static uint32_t g_psize, g_seen, g_bad;
static void put(uint32_t p, const uint8_t *d, void *u) {
    (void)u;
    uint32_t len = g_psize - p * PAGE < PAGE ? g_psize - p * PAGE : PAGE;
    if (p != g_seen || memcmp(d, g_plain + (size_t)p * PAGE, len)) g_bad++;
    for (uint32_t k = len; k < PAGE; k++) if (d[k]) { g_bad++; break; }
    g_seen++;
}

static int pages(const char *tag, dc_disc_file *f, const uint8_t *plain, uint32_t psize) {
    uint32_t np = (psize + PAGE - 1) / PAGE, bad = 0;
    for (uint32_t p = 0; p < np; p++) {
        uint8_t *fr = aligned_alloc(32, PAGE);   /* exactly one frame: ASan reports any write past it */
        memset(fr, 0xA5, PAGE);
        uint32_t len = psize - p * PAGE < PAGE ? psize - p * PAGE : PAGE;
        int r = dc_lzp_read_page(f, p, fr, 1);
        int ok = r > 0 && !memcmp(fr, plain + (size_t)p * PAGE, len);
        for (uint32_t k = len; ok && k < PAGE; k++) if (fr[k]) ok = 0;
        if (!ok) { printf("%s: page %u wrong (rc %d)\n", tag, p, r); bad++; }
        free(fr);
    }
    static const uint32_t stages[] = { 1, 2, 3, 7, 64 };
    for (unsigned s = 0; s < sizeof stages / sizeof *stages; s++) {
        uint32_t ss = stages[s] * PAGE;
        uint8_t *st = aligned_alloc(32, ss), *fr = aligned_alloc(32, PAGE);
        g_plain = plain; g_psize = psize; g_seen = 0; g_bad = 0;
        uint32_t got = dc_lzp_read_pages(f, 0, np, st, ss, fr, put, NULL);
        if (got != np || g_bad || g_seen != np) { printf("%s: read_pages stage %u: %u of %u pages, %u wrong\n", tag, stages[s], got, np, g_bad); bad++; }
        g_seen = 3; g_bad = 0;   /* a middle range */
        if (np > 5 && (dc_lzp_read_pages(f, 3, 2, st, ss, fr, put, NULL) != 2 || g_bad)) { printf("%s: read_pages 3..4 wrong\n", tag); bad++; }
        free(st); free(fr);
    }
    return bad;
}

static int check(const char *plainp, const char *clzp) {
    uint32_t psize, csize, bad = 0;
    uint8_t *plain = load(plainp, &psize), *clz = load(clzp, &csize);
    dc_disc_file f = { 0, csize };
    /* CLZ1 */
    disc = clz; disc_size = csize;
    if (dc_lzp_open(&f, psize) != 1) { printf("open: CLZ1 not accepted\n"); return 1; }
    dc_lzp_stats_t z = { 0 }; dc_lzp_stats = z;
    bad += pages("clz1", &f, plain, psize);
    printf("clz1: %u pages decoded, %u plain; %u sectors for %u plain sectors\n", dc_lzp_stats.pages, dc_lzp_stats.raw,
           dc_lzp_stats.sct, dc_lzp_stats.plain_sct);
    if (dc_lzp_open(&f, psize + 1) != -1) { printf("open: stale size accepted\n"); bad++; }
    /* corrupt index: a page that does not follow its predecessor */
    dc_lzp_ent *e = (dc_lzp_ent *)(clz + sizeof(dc_lzp_hdr));
    uint32_t np = (psize + PAGE - 1) / PAGE;
    if (np > 1) {
        e[1].sct++;
        if (dc_lzp_open(&f, psize) != -1) { printf("open: corrupt index accepted\n"); bad++; }
        e[1].sct--;
        uint32_t keep = e[np - 1].info;
        e[np - 1].info = (keep & DC_LZP_RAW) | (PAGE + 1);
        if (dc_lzp_open(&f, psize) != -1) { printf("open: oversized page accepted\n"); bad++; }
        e[np - 1].info = keep;
    }
    /* corrupt blocks: flip bytes of compressed pages; the reader may fail or decode garbage, never write past the frame */
    if (dc_lzp_open(&f, psize) != 1) { printf("open: CLZ1 not accepted after restore\n"); return 1; }
    uint32_t fails = 0, trials = 0;
    for (uint32_t p = 0; p < np; p++) {
        if (e[p].info & DC_LZP_RAW) continue;
        uint32_t cs = e[p].info, n = (cs + 2047) / 2048, end = (e[p].sct + n) * 2048;
        for (int t = 0; t < (np > 20 ? 8 : 40); t++, trials++) {
            uint32_t at = end - 1 - (uint32_t)(rb() | rb() << 8) % cs;
            uint8_t old = clz[at];
            clz[at] ^= (uint8_t)(1 + rb() % 255);
            uint8_t *fr = aligned_alloc(32, PAGE);
            if (dc_lzp_read_page(&f, p, fr, 1) < 0) fails++;
            free(fr);
            clz[at] = old;
        }
    }
    printf("corrupt blocks: %u of %u flips rejected, none wrote past the frame (ASan)\n", fails, trials);
    /* the plain image */
    disc = plain; disc_size = psize; f.size = psize;
    if (dc_lzp_open(&f, psize) != 0) { printf("open: plain image not accepted\n"); return 1; }
    bad += pages("plain", &f, plain, psize);
    printf("%s\n", bad ? "FAIL" : "PASS");
    return bad ? 1 : 0;
}

int main(int argc, char **argv) {
    if (argc == 3 && !strcmp(argv[1], "gen")) return gen(argv[2]);
    if (argc == 4 && !strcmp(argv[1], "check")) return check(argv[2], argv[3]);
    fprintf(stderr, "usage: host gen OUT | host check PLAIN CLZ\n");
    return 2;
}
