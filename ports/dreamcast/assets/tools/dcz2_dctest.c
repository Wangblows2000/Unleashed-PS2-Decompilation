/* Dreamcast test ELF: 'DCZ2' (build_dc_afs.py --leaf-share) entries through the asynchronous ADXF path on the
 * GD-ROM (ring + G1 DMA + inflate worker), against the same ids of a DCZ1 AFS on the same disc.
 * Disc: ONEPS2.AFS (leaf-shared) + DCZ1.AFS (reference build). Ids: -DTEST_IDS=... (ids.h from the host script).
 * Prints "CRC id crc bytes" (compare with build-gdrom/afs_crc_host.txt), "DCZ2 VERIFY ok/FAIL" (byte compare with the
 * DCZ1 copy), and load times of the id list from each AFS: emulator drive, then the dc_disc drive model
 * (ASSUMED 1200 KB/s + 100 ms per non-sequential request; not a measurement of real hardware).
 * Build: see docs/BUILD_PERF.md (kos-cc with src/platform/dc_disc.c, cri_adxf_dc.c (+ DCZ2 patch), dc_inflate.c). */
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include "dc_disc.h"
#include <kos.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "ids.h"

static const uint32_t ids1[] = { TEST_IDS };           /* DCZ2 worst cases: most spans, long headers, repeats */
static const uint32_t ids2[] = { TEST_IDS2 };          /* consecutive stored ids (one stage's files), mixed DCZ1/DCZ2 */
static const uint32_t *ids = ids1;
#define N1 (sizeof ids1 / sizeof ids1[0])
#define N2 (sizeof ids2 / sizeof ids2[0])

static uint32_t crc_tab[256];
static uint32_t crc32b(const uint8_t *p, uint32_t n) {
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = crc_tab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}
static uint8_t *load(int pt, uint32_t id, uint32_t *nb) {
    ADXF f = ADXF_OpenAfs(pt, (int32_t)id);
    int ns;
    uint8_t *buf;
    if (!f) return 0;
    ns = ADXF_GetFsizeSct(f);
    buf = memalign(64, (size_t)ns * 2048);
    if (!buf || ADXF_ReadNw(f, ns, buf) != ns) { free(buf); ADXF_Close(f); return 0; }
    for (;;) {
        int st = ADXF_GetStat(f);
        if (st == ADXF_STAT_READEND) break;
        if (st == ADXF_STAT_ERROR) { free(buf); ADXF_Close(f); return 0; }
        thd_sleep(1);
    }
    *nb = (uint32_t)ADXF_GetFsizeByte(f);
    ADXF_Close(f);
    return buf;
}
static unsigned timed(int pt, uint32_t n) {
    uint64_t t0 = timer_us_gettime64();
    for (uint32_t k = 0; k < n; k++) { uint32_t nb; uint8_t *b = load(pt, ids[k], &nb); if (!b) printf("DCZ2 load FAIL pt %d id %u\n", pt, (unsigned)ids[k]); free(b); }
    return (unsigned)((timer_us_gettime64() - t0) / 1000);
}

int main(int argc, char **argv) {
    int fail = 0;
    (void)argc; (void)argv;
    for (uint32_t i = 0; i < 256; i++) { uint32_t c = i; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; crc_tab[i] = c; }
    printf("DCZ2: start, %u + %u ids\n", (unsigned)N1, (unsigned)N2);
    if (dc_disc_init() || ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) || ADXF_LoadPartitionNw(1, "DCZ1.AFS", 0, 0)) { printf("DCZ2: disc FAIL\n"); return 1; }
    for (uint32_t k = 0; k < N1 + N2; k++) {
        uint32_t a = 0, b = 0;
        ids = k < N1 ? ids1 : ids2 - N1;
        uint8_t *x = load(0, ids[k], &a), *y = load(1, ids[k], &b);
        if (!x || !y || a != b || memcmp(x, y, a)) { printf("DCZ2 VERIFY FAIL id %u (%u vs %u bytes)\n", (unsigned)ids[k], (unsigned)a, (unsigned)b); fail++; }
        else printf("CRC %u %08lx %u\n", (unsigned)ids[k], (unsigned long)crc32b(x, a), (unsigned)a);
        free(x); free(y);
    }
    printf("DCZ2 VERIFY %s: %u ids, %d failed\n", fail ? "FAIL" : "ok", (unsigned)(N1 + N2), fail);
    for (int m = 0; m < 2; m++) {
        const char *tag = m ? "model 1200 KB/s + 100 ms seek (ASSUMED)" : "emulator drive";
        if (m) { dc_disc_sim_kbps = 1200; dc_disc_sim_seek_us = 100000; }
        ids = ids1; { unsigned a = timed(1, N1), b = timed(0, N1); printf("DCZ2 TIME %s, worst-case set: DCZ1 %u ms, DCZ2 %u ms\n", tag, a, b); }
        ids = ids2; { unsigned a = timed(1, N2), b = timed(0, N2); printf("DCZ2 TIME %s, stage set: DCZ1 %u ms, DCZ2 %u ms\n", tag, a, b); }
    }
    printf("DCZ2: done\n");
    return 0;
}
