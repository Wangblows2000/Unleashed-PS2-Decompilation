/* Host test: the dc_vmem page re-read of an AFS entry (refill_page in src/platform/cri_adxf_dc.c, a Dreamcast-only
 * block, extracted by tests/gdrom/rf_extract.py into build-gdrom/rf_extract.inc) over a real ONEPS2.AFS file: every
 * 64 KiB page of every compressed entry without SKIP segments (as dc_vmem asks for it: from the stream cuts, in order, so the
 * segment-index cache hits), plus unaligned pages in random order (cache misses, the stream that starts before the
 * page), each compared with the whole-entry read of the ADXF reader (zero past the raw size). As on the DC, the whole
 * read of a DCZ2/4 entry prefills the segment-index cache (rf_tc_prefill) unless the third argument is 0.
 * usage: host_rf AFS [unaligned pages per entry (default 3)] [prefill (default 1)] */
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include "dc_inflate.h"
#include "dc_lzs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static FILE *g_afs;
static unsigned long g_cmds, g_on;                      /* .. of these as a read-on */
static uint32_t g_at = ~0u, g_busy;                      /* the sector the drive stands at; the next g_busy - 1 read-on commands are let through, then somebody wants the drive */
volatile uint32_t dc_vm_ahead_asked, dc_vm_ahead_stop;
static uint32_t g_stop, g_pauses;                        /* the g_stop-th look at the other threads ends the run */
int dc_vm_ahead_pause(void) { g_pauses++; if (g_stop && !--g_stop) dc_vm_ahead_stop = 1; return dc_vm_ahead_stop != 0; }
static int dc_disc_read_lba(uint32_t lba, uint32_t n, void *buf) {     /* AFS-relative LBAs (the AFS at LBA 0) */
    size_t got;
    g_cmds++; g_at = lba + n;
    if (fseek(g_afs, (long)lba * 2048, SEEK_SET)) return -1;
    got = fread(buf, 1, (size_t)n * 2048, g_afs);
    if (got < (size_t)n * 2048) memset((char *)buf + got, 0, (size_t)n * 2048 - got);
    return 0;
}
static void thd_sleep(int ms) { (void)ms; }
static int dc_disc_read_on(uint32_t lba, uint32_t n, void *buf, int seek) {      /* src/platform/dc_disc.c: while the drive is idle, without seek only where it stands */
    if ((lba != g_at && !seek) || n > 8 || (g_busy && !--g_busy)) return 1;
    g_on++;
    return dc_disc_read_lba(lba, n, buf);
}
static uint64_t now_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000u + t.tv_nsec / 1000; }
static uint32_t rd32(const unsigned char *b) { return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24); }
#include "rf_extract.inc"

int main(int argc, char **argv) {
    static uint8_t t1[RF_ISCT * ADXF_SCT_SIZE + 4096] __attribute__((aligned(32))), t2[RF_PAGE + sizeof(dc_inflate_ctx)] __attribute__((aligned(32))),
                   page[RF_PAGE + 64];
    int n, i, fail = 0, per = argc > 2 ? atoi(argv[2]) : 3, prefill = argc > 3 ? atoi(argv[3]) : 1;
    unsigned long pages = 0, una = 0, skipped = 0, ent = 0;
    unsigned seed = 777;
    uint64_t t_rf = 0;
    unsigned long on_try = 0, on_ok = 0, on_mem = 0, on_no = 0, on_cut = 0, li_try = 0, li_cut = 0;
    if (argc < 2 || !(g_afs = fopen(argv[1], "rb"))) return 2;
    ADXF_DcSetRoot("");
    if (ADXF_LoadPartitionNw(0, argv[1], 0, 0) != 0) { puts("FAIL partition"); return 1; }
    n = ADXF_GetPtNumFiles(0);
    for (i = 0; i < n; i++) {
        uint8_t hdr[2048], *whole;
        uint32_t off, kind, raw, sa, ns, k, nrow = 0, *rows = 0, grid = 0;
        int nsct, nb;
        ADXF f;
        fseek(g_afs, 8 + 8 * i, SEEK_SET);
        if (fread(hdr, 1, 8, g_afs) != 8) return 2;
        off = rd32(hdr);
        if (!rd32(hdr + 4)) continue;
        fseek(g_afs, off, SEEK_SET);
        if (fread(hdr, 1, sizeof hdr, g_afs) != sizeof hdr) memset(hdr, 0, sizeof hdr);
        if (!memcmp(hdr, "DCZ1", 4) || !memcmp(hdr, "DCZ3", 4)) kind = RF_DCZ1;
        else if (!memcmp(hdr, "DCZ2", 4) || !memcmp(hdr, "DCZ4", 4)) kind = RF_DCZ2;
        else continue;                                   /* raw entries: plain sector reads, codec-independent */
        if (kind == RF_DCZ2) {                           /* SKIP entries are never noted as file-backed (finish) */
            uint32_t sk = 0;
            nrow = rd32(hdr + 8); rows = malloc(16 * nrow);
            fseek(g_afs, off + 16, SEEK_SET);
            if (fread(rows, 16, nrow, g_afs) != nrow) return 2;
            for (k = 0; k < nrow; k++) sk |= rows[4 * k + 2] == 0xFFFFFFFFu;
            if (sk) { free(rows); skipped++; continue; }
            for (k = sk = 0; k < nrow; k++) {            /* where most streams start (assets/afs_grid.txt): there the pages start */
                uint32_t q, c = 0;
                for (q = 0; q < nrow; q++) c += rows[4 * q] && rows[4 * q] % RF_PAGE == rows[4 * k] % RF_PAGE;
                if (c > sk) { sk = c; grid = rows[4 * k] % RF_PAGE; }
            }
        }
        raw = rd32(hdr + 4); sa = off / 2048; ns = (raw + RF_PAGE - 1) / RF_PAGE;
        f = ADXF_OpenAfs(0, i); nsct = ADXF_GetFsizeSct(f); nb = ADXF_GetFsizeByte(f);
        whole = calloc(1, (size_t)ns * RF_PAGE + 2 * RF_PAGE);
        if ((uint32_t)nb != raw || ADXF_ReadNw(f, nsct, whole) != nsct) { printf("FAIL whole %d\n", i); fail++; ADXF_Close(f); free(whole); free(rows); rows = 0; continue; }
        ADXF_Close(f);
        if (rows && prefill) rf_tc_prefill(sa, kind << 30, raw, (const uint8_t *)rows, nrow, hdr[3] == '4');
        free(rows); rows = 0;
        memset(whole + raw, 0, (size_t)ns * RF_PAGE + 2 * RF_PAGE - raw);
        ent++;
        for (k = 0; k < ns + per; k++) {
            uint32_t eoff;
            uint64_t t0;
            if (k < ns) { eoff = grid + k * RF_PAGE; if (eoff >= raw) eoff = 0; }   /* as dc_vmem asks: at the cuts, in order */
            else { seed = seed * 1103515245u + 12345u; eoff = (seed >> 8) % (raw + 4096); eoff &= ~2047u; una++; }
            memset(page, 0xA5, sizeof page);
            t0 = now_us();
            if (refill_page(page, sa, kind << 30, eoff, t1, t2) || memcmp(page, whole + eoff, RF_PAGE) || page[RF_PAGE] != 0xA5) {
                if (fail++ < 10) printf("FAIL page id %d eoff %u (raw %u, %s)\n", i, (unsigned)eoff, (unsigned)raw, kind == RF_DCZ1 ? "dcz1/3" : "dcz2/4");
            }
            t_rf += now_us() - t0;
            pages++;
            /* the next page, read on with the same t1 (adxf_dc_refill_on): the same bytes, no seek; every 4th time the drive is wanted
             * by somebody else: given up, or, when the game waits for the page, read all the same */
            if (eoff + RF_PAGE < raw) {
                uint32_t want = (pages & 3) == 3, asked = want && (pages & 4);
                unsigned long c0 = g_cmds, o0 = g_on;
                int rc;
                if (rf_last.buf != t1) { rf_last.lba += rf_last.n; rf_last.n = 0; }
                uint32_t cut = !want && (pages & 7) == 5;   /* .. every 8th time memory is short during the decode */
                g_stop = cut ? 1 + (pages >> 3) % 9 : 0; dc_vm_ahead_stop = 0;
                g_busy = want ? 1 + (pages >> 3) % 3 : 0; dc_vm_ahead_asked = asked;
                memset(page, 0xA5, sizeof page);
                rf_on = 1; rc = refill_page(page, sa, kind << 30, eoff + RF_PAGE, t1, t2); rf_on = 0;
                on_try++; on_ok += !rc; on_mem += !rc && g_cmds == c0;
                if (!rc && (memcmp(page, whole + eoff + RF_PAGE, RF_PAGE) || page[RF_PAGE] != 0xA5)) { if (fail++ < 10) printf("FAIL read-on id %d eoff %u\n", i, (unsigned)eoff); }
                if (!asked && g_cmds - c0 != g_on - o0) { if (fail++ < 10) printf("FAIL read-on id %d eoff %u: a seek\n", i, (unsigned)eoff); }
                if (dc_vm_ahead_stop) { on_cut++; if (!rc && fail++ < 10) printf("FAIL read-on id %d eoff %u: goes on after the stop\n", i, (unsigned)eoff); }
                if (rc && !want && !dc_vm_ahead_stop && prefill && k < ns && nrow <= RF_TCR) on_no++;
                /* a page of the stage's list, anywhere in the entry, after whatever t1 held: right, always possible; the drive wanted meanwhile
                 * (g_busy): it waits; the run ended: given up */
                for (uint32_t q = 0; q < 2; q++) {
                    const uint32_t at = (uint32_t)rand_r(&seed) % raw & ~63u;
                    const int stop = (pages + q) % 5 == 0;
                    if (q && (pages & 1)) { memset(t1, 0x77, sizeof t1); rf_last.lba = 0; rf_last.n = 0; }   /* new frames */
                    else if (rf_last.buf != t1) { rf_last.lba += rf_last.n; rf_last.n = 0; }
                    g_busy = 1 + pages % 3; dc_vm_ahead_asked = 0; dc_vm_ahead_stop = 0; g_stop = stop ? 1 + pages % 4 : 0;
                    memset(page, 0xA5, sizeof page);
                    rf_on = 2; rc = refill_page(page, sa, kind << 30, at, t1, t2); rf_on = 0;
                    const uint32_t have = raw - at < RF_PAGE ? raw - at : RF_PAGE;
                    li_try++; li_cut += dc_vm_ahead_stop;
                    if (rc ? !dc_vm_ahead_stop : memcmp(page, whole + at, have) || page[RF_PAGE] != 0xA5) { if (fail++ < 10) printf("FAIL list page id %d offset %u rc %d\n", i, (unsigned)at, rc); }
                    for (uint32_t z = have; !rc && z < RF_PAGE; z++) if (page[z]) { if (fail++ < 10) printf("FAIL list page id %d offset %u: end\n", i, (unsigned)at); break; }
                    dc_vm_ahead_stop = 0; g_stop = 0; g_busy = 0;
                }
            }
        }
        free(whole);
    }
    printf("host_rf: %lu entries, %lu pages (%lu unaligned), %lu SKIP entries left out, %lu disc commands (%lu index misses%s), %.2f s, %d failures\n",
           ent, pages, una, skipped, g_cmds, (unsigned long)rfs.tmiss, prefill ? ", prefilled" : "", t_rf / 1e6, fail);
    if (on_no * 50 > on_try) { printf("FAIL read-on: with the drive free it gives up %lu times\n", on_no); fail++; }   /* streams out of disc order: few */
    printf("host_rf: read on %lu of %lu pages (%lu from sectors held), %lu commands, %u pauses, %lu cut off; not possible %lu times with the drive free\n", on_ok, on_try, on_mem, g_on, (unsigned)g_pauses, on_cut, on_no);
    printf("host_rf: %lu pages of a list, %lu cut off\n", li_try, li_cut);
    return fail != 0;
}
