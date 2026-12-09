/* SE bank wave pack SEBANK.BIN: index lookup and reads. See sebank.h. Portable C: KOS (raw GD-ROM, src/platform/dc_disc.c)
 * and host stdio (tests/aica/host_sebank.c). */
#include "sebank.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _arch_dreamcast
#include "../platform/dc_disc.h"
/* weak: AICA test ELFs link these objects without the disc layer; without a pack every bank keeps its EE copy */
extern int dc_disc_open(const char *path, dc_disc_file *out) __attribute__((weak));
extern int dc_disc_read_bytes(const dc_disc_file *f, uint32_t off, uint32_t len, void *buf) __attribute__((weak));
static dc_disc_file pf;
static int io_open(void) { return dc_disc_open && dc_disc_read_bytes && dc_disc_open("SEBANK.BIN", &pf) == 0 ? 0 : -1; }
static int io_read(uint32_t off, uint32_t len, void *buf) {
    if (off > pf.size || len > pf.size - off) return -1;
    return dc_disc_read_bytes(&pf, off, len, buf);
}
#else
static FILE *pf;
static char path[512] = "SEBANK.BIN";
static int io_open(void) { return (pf = fopen(path, "rb")) ? 0 : -1; }
static int io_read(uint32_t off, uint32_t len, void *buf) {
    return fseek(pf, (long)off, SEEK_SET) || fread(buf, 1, len, pf) != len ? -1 : 0;
}
#endif

typedef struct { uint8_t key[16]; uint32_t off, len; } ent_t;
static int st;                 /* 0 not opened yet, 1 open, -1 unavailable (reported once) */
static uint32_t n;
static ent_t *ix;

#ifndef _arch_dreamcast
void sebank_set_path(const char *p) {
    snprintf(path, sizeof path, "%s", p);
    if (pf) fclose(pf);
    pf = NULL; free(ix); ix = NULL; n = 0; st = 0;
}
#endif

static uint32_t rd32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }

static int open_pack(void) {
    uint8_t h[16], *raw = NULL;
    if (st) return st > 0 ? 0 : -1;
    st = -1;
    if (io_open() || io_read(0, 16, h) || memcmp(h, "DCSP", 4) || rd32(h + 4) != 1) {
        printf("SEBANK: SEBANK.BIN missing or not a version 1 pack: SE banks without wave data\n");
        return -1;
    }
    n = rd32(h + 8);
    if (rd32(h + 12) != 16 + 32 * n || n > 4096 || !(raw = malloc(32 * n + 1)) || !(ix = malloc(sizeof *ix * n + 1)) ||
        io_read(16, 32 * n, raw)) {
        printf("SEBANK: SEBANK.BIN index unreadable (%lu parts)\n", (unsigned long)n);
        free(raw); free(ix); ix = NULL; n = 0;
        return -1;
    }
    for (uint32_t i = 0; i < n; i++) {
        memcpy(ix[i].key, raw + 32 * i, 16);
        ix[i].off = rd32(raw + 32 * i + 16); ix[i].len = rd32(raw + 32 * i + 20);
    }
    free(raw);
    st = 1;
    printf("SEBANK: SEBANK.BIN %lu SE bank wave parts\n", (unsigned long)n);
    return 0;
}

int sebank_find(const uint8_t key[16], uint32_t len, uint32_t *off) {
    if (open_pack()) return -1;
    uint32_t lo = 0, hi = n;
    while (lo < hi) {                                    /* index sorted by key */
        uint32_t m = (lo + hi) / 2;
        int c = memcmp(ix[m].key, key, 16);
        if (!c) {
            if (ix[m].len != len) return -1;
            *off = ix[m].off;
            return 0;
        }
        if (c < 0) lo = m + 1; else hi = m;
    }
    return -1;
}

int sebank_read(uint32_t off, uint32_t len, void *buf) {
    if (open_pack()) return -1;
    return io_read(off, len, buf);
}
