/* GD-ROM / ADXF benchmark + correctness test ELF on the real Dreamcast disc image (build-snap GDI with this
 * program as 1ST_READ.BIN, see tests/gdrom/Makefile). Serial output; all timings are from the machine it runs on
 * (flycast: EMULATOR numbers, the drive is near-instant there; "model" runs add the dc_disc drive throttle).
 * Stock 16 MiB (peak ~9 MiB of buffers: two 4 MiB + one compressed entry).
 *  1 raw transfer throughput, DMA vs PIO vs bounce, chunk sizes; CPU left to other threads during the transfer
 *  2 random single-sector read latency
 *  3 inflate throughput (from RAM)
 *  4 correctness: every unique AFS entry in the test set read through the async ADXF path vs the old
 *    synchronous algorithm (whole compressed read + one-shot inflate), CRC32 per entry printed ("CRC id crc
 *    bytes") for comparison with the host reference (build-gdrom/afs_crc_host.txt)
 *  5 load-time model: a list of files loaded (a) old way (sync, serial read then inflate), (b) async with a
 *    simulated 60 Hz game loop polling GetStat once per frame, (c) async with a busy-waiting caller. */
#include <kos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include "dc_disc.h"
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include "dc_inflate.h"
#include <dc/vblank.h>

KOS_INIT_FLAGS(INIT_DEFAULT);

static uint32_t crc_tab[256];
static void crc_init(void) {
    for (uint32_t i = 0; i < 256; i++) { uint32_t c = i; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; crc_tab[i] = c; }
}
static uint32_t crc32b(const uint8_t *p, uint32_t n) {
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = crc_tab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}
static uint64_t us(void) { return timer_us_gettime64(); }
static semaphore_t g_vbl = SEM_INITIALIZER(0);
static volatile uint32_t g_vcount;
static void vbl(uint32_t c, void *d) { (void)c; (void)d; g_vcount++; sem_signal(&g_vbl); }
static void wait_vbl(void) { while (sem_trywait(&g_vbl) == 0) ; sem_wait(&g_vbl); }

/* ---- CPU availability: a low-priority spinner counts while other threads sleep ---- */
static volatile uint32_t g_spin;
static volatile int g_spin_run = 1;
static double g_spin_rate;                     /* counts per us with nothing else running */
static void *spinner(void *a) { (void)a; while (g_spin_run) g_spin++; return 0; }
static void spin_calibrate(void) {
    uint32_t c0 = g_spin; uint64_t t0 = us();
    thd_sleep(200);
    g_spin_rate = (double)(g_spin - c0) / (double)(us() - t0);
}
static double cpu_free(uint32_t c0, uint64_t t0) { return 100.0 * (double)(g_spin - c0) / (g_spin_rate * (double)(us() - t0)); }

static dc_disc_file g_afs;
static uint32_t g_nfiles, *g_off, *g_size;

static int load_table(void) {
    static uint8_t h[2048 * 20] __attribute__((aligned(32)));
    if (dc_disc_open("ONEPS2.AFS", &g_afs) || dc_disc_read(&g_afs, 0, 20, h) || memcmp(h, "AFS", 4)) return -1;
    g_nfiles = h[4] | h[5] << 8 | h[6] << 16 | (uint32_t)h[7] << 24;
    g_off = malloc(g_nfiles * 4); g_size = malloc(g_nfiles * 4);
    for (uint32_t i = 0; i < g_nfiles; i++) { memcpy(&g_off[i], h + 8 + i * 8, 4); memcpy(&g_size[i], h + 12 + i * 8, 4); }
    return 0;
}

static void bench_raw(void) {
    static const uint32_t chunks[] = { 1, 4, 16, 64, 256 };
    uint8_t *big = memalign(32, 2048 * 256 + 64);
    const uint32_t total = 2048;                      /* sectors per measurement (4 MiB) */
    printf("GDB raw: mode chunk MB/s cpu_free%%   (EMULATOR)\n");
    for (int mode = 0; mode < 3; mode++) {
        dc_disc_use_dma = mode != 1;
        for (unsigned ci = 0; ci < sizeof chunks / sizeof chunks[0]; ci++) {
            uint32_t ch = chunks[ci], s, c0 = g_spin, base = 40000 + ci * 3000 + mode * 20000;
            uint64_t t0 = us(), dt;
            uint8_t *dst = mode == 2 ? big + 2 : big;     /* mode 2: unaligned -> DMA bounce + memcpy */
            int err = 0;
            for (s = 0; s < total; s += ch) err |= dc_disc_read(&g_afs, base + s, ch, dst);
            dt = us() - t0;
            printf("GDB raw %s %3u %7.2f %5.1f%s\n", mode == 0 ? "dma   " : mode == 1 ? "pio   " : "bounce", (unsigned)ch,
                   (double)total * 2048 / (double)dt, cpu_free(c0, t0), err ? " ERR" : "");
        }
    }
    dc_disc_use_dma = 1;
    free(big);
}

static void bench_seek(void) {
    static uint8_t b[2048] __attribute__((aligned(32)));
    uint32_t seed = 7, n = 48, s;
    uint64_t sum = 0, mx = 0;
    for (s = 0; s < n; s++) {
        uint64_t t0, dt;
        seed = seed * 1103515245u + 12345u;
        t0 = us();
        dc_disc_read(&g_afs, (seed >> 8) % (g_afs.size / 2048), 1, b);
        dt = us() - t0; sum += dt; if (dt > mx) mx = dt;
    }
    printf("GDB seek: %u random 1-sector reads avg %u us max %u us (EMULATOR)\n", (unsigned)n, (unsigned)(sum / n), (unsigned)mx);
}

/* old algorithm (pre-async cri_adxf_dc.c): whole compressed entry, then one-shot inflate */
/* 'DCZ2' the simple way: each segment's stream read on its own (absolute AFS byte offset) and inflated in one go;
 * SKIP segments (src 0xFFFFFFFF) are zero, as cri_adxf_dc.c returns them. z: the entry container (header + list). */
static int old_dcz2(const uint8_t *z, uint32_t zbytes, uint8_t *dst, uint32_t *bytes, uint64_t *t_read, uint64_t *t_inf) {
    uint32_t raw, ns, hb;
    memcpy(&raw, z + 4, 4); memcpy(&ns, z + 8, 4); memcpy(&hb, z + 12, 4);
    if (hb != 16 + 16 * ns || hb > zbytes) return -1;
    for (uint32_t k = 0; k < ns; k++) {
        uint32_t oo, rl, src, zl, s0, n;
        uint8_t *b;
        uint64_t t0 = us(), t1;
        memcpy(&oo, z + 16 + 16 * k, 4); memcpy(&rl, z + 20 + 16 * k, 4); memcpy(&src, z + 24 + 16 * k, 4); memcpy(&zl, z + 28 + 16 * k, 4);
        if (oo + rl > raw) return -1;
        if (src == 0xFFFFFFFFu) { memset(dst + oo, 0, rl); continue; }
        s0 = src / 2048; n = (src + zl + 2047) / 2048 - s0;
        if (!(b = memalign(32, n * 2048)) || dc_disc_read(&g_afs, s0, n, b)) { free(b); return -1; }
        t1 = us();
        if (dc_inflate(dst + oo, rl, b + src % 2048, zl) != (long)rl) { free(b); return -1; }
        *t_read += t1 - t0; *t_inf += us() - t1;
        free(b);
    }
    *bytes = raw;
    return 0;
}
static int old_read(uint32_t id, uint8_t *dst, uint32_t *bytes, uint64_t *t_read, uint64_t *t_inf) {
    uint32_t nsct = (g_size[id] + 2047) / 2048, raw, zs;
    uint8_t *z = memalign(32, nsct * 2048);
    uint64_t t0 = us(), t1;
    long r;
    if (!z || dc_disc_read(&g_afs, g_off[id] / 2048, nsct, z)) { free(z); return -1; }
    t1 = us();
    if (!memcmp(z, "DCZ2", 4)) { int e = old_dcz2(z, nsct * 2048, dst, bytes, t_read, t_inf); *t_read += t1 - t0; free(z); return e; }
    if (memcmp(z, "DCZ1", 4)) { memcpy(dst, z, g_size[id]); *bytes = g_size[id]; free(z); *t_read += t1 - t0; return 0; }
    memcpy(&raw, z + 4, 4); memcpy(&zs, z + 8, 4);
    r = dc_inflate(dst, raw, z + 16, zs);
    *t_read += t1 - t0; *t_inf += us() - t1;
    free(z); *bytes = raw;
    return r == (long)raw ? 0 : -1;
}

static void bench_inflate(void) {
    static const uint32_t ids[] = { 0, 1, 1842, 3479, 2054 };
    uint64_t tin = 0, tout = 0, tr = 0, ti = 0;
    for (unsigned i = 0; i < sizeof ids / sizeof ids[0]; i++) {
        uint32_t id = ids[i], nb = 0;
        uint8_t *dst;
        if (id >= g_nfiles) continue;
        dst = memalign(64, 4u << 20);
        if (dst && old_read(id, dst, &nb, &tr, &ti) == 0) { tin += g_size[id]; tout += nb; }
        free(dst);
    }
    printf("GDB inflate: %u KiB -> %u KiB in %u ms = %.2f MB/s out (disc read %u ms) (EMULATOR)\n", (unsigned)(tin >> 10),
           (unsigned)(tout >> 10), (unsigned)(ti / 1000), (double)tout / (double)ti, (unsigned)(tr / 1000));
}

/* async ADXF read of one entry, the way the game's loader does it (open, poll open-done, size, alloc, ReadNw,
 * poll GetStat). frame_us > 0: one poll per simulated frame of frame_us with work_us CPU each; 0: busy-wait. */
static uint8_t *adxf_load(uint32_t id, uint32_t *bytes, int frame_us, int work_us, uint32_t *frames, uint32_t *late) {
    ADXF f = ADXF_OpenAfs(0, (int32_t)id);
    uint8_t *buf;
    int ns;
    if (!f) return 0;
    while (!ADXF_DcIsOpenDone(f)) { if (frame_us) thd_sleep(1); else thd_pass(); }
    ns = ADXF_GetFsizeSct(f);
    buf = memalign(64, (size_t)ns * 2048);
    if (!buf || ADXF_ReadNw(f, ns, buf) != ns) { free(buf); ADXF_Close(f); return 0; }
    for (;;) {
        int st = ADXF_GetStat(f);
        if (st == ADXF_STAT_READEND) break;
        if (st == ADXF_STAT_ERROR) { free(buf); ADXF_Close(f); return 0; }
        if (frame_us) {                                         /* one game frame: CPU work, then vsync wait */
            uint32_t v0 = g_vcount;
            uint64_t t0 = us();
            while (us() - t0 < (uint64_t)work_us) ;
            wait_vbl();
            if (g_vcount - v0 > 1) (*late)++;                   /* frame spanned more than one vblank */
            (*frames)++;
        }
    }
    *bytes = (uint32_t)ADXF_GetFsizeByte(f);
    ADXF_Close(f);
    return buf;
}

static uint32_t *g_ids, g_nids;

static int verify(void) {
    int fail = 0;
    uint32_t done = 0;
    uint64_t t0 = us();
    for (uint32_t k = 0; k < g_nids; k++) {
        uint32_t id = g_ids[k], nb = 0, nb2 = 0, c1, c2, fr = 0, lt = 0;
        uint64_t a = 0, b = 0;
        uint8_t *x = adxf_load(id, &nb, 0, 0, &fr, &lt), *y = memalign(64, nb + 2048);
        if (!x || !y || old_read(id, y, &nb2, &a, &b) || nb != nb2) { printf("GDB VERIFY FAIL id %u (read)\n", (unsigned)id); fail++; free(x); free(y); continue; }
        c1 = crc32b(x, nb); c2 = crc32b(y, nb2);
        if (c1 != c2 || memcmp(x, y, nb)) { printf("GDB VERIFY FAIL id %u crc %08lx vs %08lx\n", (unsigned)id, (unsigned long)c1, (unsigned long)c2); fail++; }
        printf("CRC %u %08lx %u\n", (unsigned)id, (unsigned long)c1, (unsigned)nb);
        free(x); free(y); done++;
    }
    printf("GDB verify: %u entries async == sync: %s (%u ms)\n", (unsigned)done, fail ? "FAIL" : "ok", (unsigned)((us() - t0) / 1000));
    return fail;
}

static void frames_only(void) {                        /* control: same frame loop, no loading */
    for (int w = 8; w <= 14; w += 6) {
        uint32_t late = 0, n = 120;
        for (uint32_t k = 0; k < n; k++) {
            uint32_t v0 = g_vcount; uint64_t t0 = us();
            while (us() - t0 < (uint64_t)w * 1000) ;
            wait_vbl();
            if (g_vcount - v0 > 1) late++;
        }
        printf("GDB frames-only %dms: %u frames late %u\n", w, (unsigned)n, (unsigned)late);
    }
}

static void loadtest(const char *tag) {
    uint64_t t0, tr = 0, ti = 0, told, tf, tb;
    uint32_t c0, frames = 0, late = 0, totb = 0;
    /* (a) old: synchronous, serial read + inflate in the caller */
    c0 = g_spin; t0 = us();
    for (uint32_t k = 0; k < g_nids; k++) {
        uint32_t nb = 0; uint8_t *y = memalign(64, 4u << 20);
        if (y) old_read(g_ids[k], y, &nb, &tr, &ti);
        totb += nb; free(y);
    }
    told = us() - t0;
    printf("GDB load %s old-sync: %u files %u KiB %u ms (read %u inflate %u) cpu_free %.1f%%\n", tag, (unsigned)g_nids,
           (unsigned)(totb >> 10), (unsigned)(told / 1000), (unsigned)(tr / 1000), (unsigned)(ti / 1000), cpu_free(c0, t0));
    /* (b) async, 60 Hz game loop (vblank paced) with W ms CPU work per frame, one GetStat poll per frame */
    for (int w = 8; w <= 14; w += 6) {
        memset(&adxf_stats, 0, sizeof adxf_stats);
        frames = late = 0;
        c0 = g_spin; t0 = us();
        for (uint32_t k = 0; k < g_nids; k++) { uint32_t nb; free(adxf_load(g_ids[k], &nb, 16667, w * 1000, &frames, &late)); }
        tf = us() - t0;
        printf("GDB load %s async-frames-%dms: %u ms, frames %u late %u, cpu_free %.1f%%\n", tag, w,
               (unsigned)(tf / 1000), (unsigned)frames, (unsigned)late, cpu_free(c0, t0));
        ADXF_DcStatsPrint("async-frames");
    }
    /* (c) async, busy-waiting caller */
    memset(&adxf_stats, 0, sizeof adxf_stats);
    t0 = us();
    for (uint32_t k = 0; k < g_nids; k++) { uint32_t nb; free(adxf_load(g_ids[k], &nb, 0, 0, &frames, &late)); }
    tb = us() - t0;
    printf("GDB load %s async-busy: %u ms\n", tag, (unsigned)(tb / 1000));
    ADXF_DcStatsPrint("async-busy");
}

#ifdef GDB_P0
/* DMA straight into TLB-mapped destinations (dc_disc P0 path, src/dma): two 1 MiB pages mapped like dc_psmem but
 * physically swapped (0x600000 -> B, 0x700000 -> A), a 1 MiB read at 0x680000 crosses the discontiguous boundary.
 * The destination is pre-filled through the cache first (dirty lines the purge must drop on hardware; flycast
 * does not model the cache, so there this checks the address split and the data only). */
#include <arch/mmu.h>
static int test_p0(void) {
    uint8_t *blk = memalign(1 << 20, 2 << 20), *ref, *dst = (uint8_t *)0x00680000;
    uint32_t A = (uint32_t)blk & 0x1FFFFFFFu, B = A + (1 << 20), nsct = 512, lba = g_afs.lba + 64;
    int fail = 0;
    ref = memalign(32, nsct * 2048);
    if (!blk || !ref) { printf("GDB p0: no memory\n"); return 1; }
    mmu_init_basic();
    mmu_page_map_static(0x00600000, B, PAGE_SIZE_1M, MMU_ALL_RDWR, true);
    mmu_page_map_static(0x00700000, A, PAGE_SIZE_1M, MMU_ALL_RDWR, true);
    if (dc_disc_read_lba(lba, nsct, ref)) { printf("GDB p0: reference read FAIL\n"); return 1; }
    for (int mode = 1; mode >= 0; mode--) {
        uint32_t p0 = dc_disc_stats.p0_sectors, bo = dc_disc_stats.bounce_sectors;
        uint64_t t;
        int bad;
        dc_disc_p0_direct = mode;
        memset(dst, 0xA5, nsct * 2048);
        t = us();
        bad = dc_disc_read_lba(lba, nsct, dst) != 0;
        t = us() - t;
        bad |= memcmp(dst, ref, nsct * 2048) != 0;
        if (mode) {                                   /* physical view (uncached P2): halves landed in B+0x80000 and A */
            bad |= memcmp((uint8_t *)(0xA0000000u | (B + 0x80000)), ref, 0x80000) != 0;
            bad |= memcmp((uint8_t *)(0xA0000000u | A), ref + 0x80000, 0x80000) != 0;
        }
        fail += bad;
        printf("GDB p0 %s: %u sct into TLB-mapped 0x680000: %s, %u us, p0-dma %u bounce %u sectors\n", mode ? "direct" : "bounce",
               (unsigned)nsct, bad ? "FAIL" : "ok", (unsigned)t, (unsigned)(dc_disc_stats.p0_sectors - p0),
               (unsigned)(dc_disc_stats.bounce_sectors - bo));
    }
    {   /* unaligned TLB-mapped destination: must take the bounce path */
        uint32_t p0 = dc_disc_stats.p0_sectors;
        int bad = dc_disc_read_lba(lba, 8, dst + 4) != 0 || memcmp(dst + 4, ref, 8 * 2048) != 0 || dc_disc_stats.p0_sectors != p0;
        fail += bad;
        printf("GDB p0 unaligned: %s\n", bad ? "FAIL" : "ok");
    }
    dc_disc_p0_direct = 1;
    free(ref);
    return fail;
}

/* dc_disc_read_file_z (whole DCZ1 file, inflate overlapped with the reads; candidate loader for PSDATA.BIN) vs the
 * serial read-then-inflate the game build uses today, on AFS entries: the boot list plus the largest entry. */
static int test_filez(const char *tag) {
    uint32_t big = 0, fail = 0;
    uint64_t tz = 0, ts = 0, trd = 0, tin = 0, tot = 0;
    for (uint32_t i = 0; i < g_nfiles; i++) if (g_size[i] > g_size[big]) big = i;
    for (uint32_t k = 0; k <= g_nids; k++) {
        uint32_t id = k < g_nids ? g_ids[k] : big, nb = 0;
        dc_disc_file e = { g_afs.lba + g_off[id] / 2048, g_size[id] };
        uint8_t *x = memalign(32, 4u << 20), *y = memalign(32, 4u << 20);
        uint64_t t0, a = 0, b = 0;
        long r;
        if (!x || !y) { free(x); free(y); printf("GDB filez: no memory\n"); return 1; }
        if (dc_disc_read(&g_afs, g_off[id] / 2048, 1, x) || !memcmp(x, "DCZ2", 4)) { free(x); free(y); continue; }   /* DCZ1 loader */
        t0 = us();
        r = dc_disc_read_file_z(&e, x, 4u << 20);
        tz += us() - t0;
        t0 = us();
        if (old_read(id, y, &nb, &a, &b) || r != (long)nb || memcmp(x, y, nb)) { fail++; printf("GDB filez FAIL id %u (%ld vs %u)\n", (unsigned)id, r, (unsigned)nb); }
        ts += us() - t0; trd += a; tin += b; tot += nb;
        if (k == g_nids) printf("GDB filez %s largest id %u: %u -> %u bytes\n", tag, (unsigned)id, (unsigned)g_size[id], (unsigned)nb);
        free(x); free(y);
    }
    printf("GDB filez %s: %u files %u KiB: overlapped %u ms vs serial %u ms (read %u + inflate %u): %s\n", tag, (unsigned)(g_nids + 1),
           (unsigned)(tot >> 10), (unsigned)(tz / 1000), (unsigned)(ts / 1000), (unsigned)(trd / 1000), (unsigned)(tin / 1000), fail ? "FAIL" : "ok");
    return (int)fail;
}

/* Read-ahead latency: the boot list with an idle gap before each file (the game's CPU work between loads), time
 * from OpenAfs to READEND (busy-wait caller), read-ahead off vs on. */
static void ralat(const char *tag, int gap_ms) {
    for (int ra = 0; ra <= 1; ra++) {
        uint64_t tot = 0;
        adxf_dc_readahead = ra;
        memset(&adxf_stats, 0, sizeof adxf_stats);
        for (uint32_t k = 0; k < g_nids; k++) {
            uint32_t nb, fr = 0, lt = 0;
            uint64_t t0;
            thd_sleep(gap_ms);
            t0 = us();
            free(adxf_load(g_ids[k], &nb, 0, 0, &fr, &lt));
            tot += us() - t0;
        }
        printf("GDB readahead %s gap %d ms ra %d: %u files, open->READEND total %u ms\n", tag, gap_ms, ra, (unsigned)g_nids,
               (unsigned)(tot / 1000));
        ADXF_DcStatsPrint("readahead");
    }
    adxf_dc_readahead = 1;
}
#endif

/* frames-8ms async load per (yield, prefetch) setting: isolates the worker yield and the open prefetch */
static void loadmatrix(void) {
    static const int cfg[][2] = { { 4096, 1 }, { 0, 1 }, { 4096, 0 }, { 0, 0 } };
    for (unsigned c = 0; c < sizeof cfg / sizeof cfg[0]; c++) {
        uint32_t frames = 0, late = 0, c0 = g_spin;
        uint64_t t0 = us();
        adxf_dc_yield_bytes = cfg[c][0]; adxf_dc_prefetch = cfg[c][1];
        memset(&adxf_stats, 0, sizeof adxf_stats);
        for (uint32_t k = 0; k < g_nids; k++) { uint32_t nb; free(adxf_load(g_ids[k], &nb, 16667, 8000, &frames, &late)); }
        printf("GDB matrix yield %d prefetch %d: %u ms, frames %u late %u, cpu_free %.1f%%\n", cfg[c][0], cfg[c][1],
               (unsigned)((us() - t0) / 1000), (unsigned)frames, (unsigned)late, cpu_free(c0, t0));
        ADXF_DcStatsPrint("matrix");
        dc_disc_stats_print("matrix");
    }
    adxf_dc_yield_bytes = 4096; adxf_dc_prefetch = 1;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    kthread_attr_t at = { .create_detached = true, .stack_size = 4096, .prio = PRIO_MAX, .label = "spin" };   /* PRIO_MAX: never aged, idle time only */
    crc_init();
    printf("GDB: start\n");
    if (dc_disc_init() || load_table()) { printf("GDB: disc FAIL\n"); return 1; }
    if (ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) != 0) { printf("GDB: partition FAIL\n"); return 1; }
    thd_create_ex(&at, spinner, 0);
    vblank_handler_add(vbl, 0);
    spin_calibrate();
    printf("GDB: AFS lba %u size %u files %u, spin %.1f/us\n", (unsigned)g_afs.lba, (unsigned)g_afs.size, (unsigned)g_nfiles, g_spin_rate);
#if !defined(GDB_QUICK) && !defined(GDB_P0)
    bench_raw();
    bench_seek();
    bench_inflate();
#endif
    {   /* test set: the game-boot list when compiled in, else every 64th unique entry */
#ifdef GDB_IDS
        static const uint32_t ids[] = { GDB_IDS };
        g_nids = sizeof ids / sizeof ids[0]; g_ids = (uint32_t *)ids;
#else
        g_ids = malloc(g_nfiles * 4);
        for (uint32_t i = 0; i < g_nfiles; i += 64) {
            uint32_t j; for (j = 0; j < g_nids && g_off[g_ids[j]] != g_off[i]; j++) ;
            if (j == g_nids && g_size[i]) g_ids[g_nids++] = i;
        }
#endif
    }
#ifdef GDB_P0
    {
        int pf = test_p0();
        int vf = verify();                              /* boot order: read-ahead in flight / claimed paths */
        ADXF_DcStatsPrint("verify");
        vf += test_filez("emu");
        ralat("emu", 300);
        dc_disc_sim_kbps = GDB_SIM_KBPS; dc_disc_sim_seek_us = GDB_SIM_SEEK_US;
        printf("GDB: drive model %u KB/s, seek %u us (ASSUMED real-GD-ROM-like parameters, not a measurement)\n",
               (unsigned)dc_disc_sim_kbps, (unsigned)dc_disc_sim_seek_us);
        ralat("model", 300);
        vf += test_filez("model");
        dc_disc_stats_print("end");
        printf("GDB p0/readahead: p0 %s, verify %s\n", pf ? "FAIL" : "ok", vf ? "FAIL" : "ok");
        printf("GDB: done\n");
        return 0;
    }
#endif
    frames_only();
#ifdef GDB_QUICK
    if (g_nids > 32) g_nids = 32;
    loadmatrix();
    printf("GDB: done\n");
    return 0;
#endif
    verify();
    dc_disc_stats_print("after verify");
    loadtest("emu");
    dc_disc_sim_kbps = GDB_SIM_KBPS; dc_disc_sim_seek_us = GDB_SIM_SEEK_US;
    printf("GDB: drive model %u KB/s, seek %u us (ASSUMED real-GD-ROM-like parameters, not a measurement)\n",
           (unsigned)dc_disc_sim_kbps, (unsigned)dc_disc_sim_seek_us);
    if (g_nids > 24) g_nids = 24;                       /* bound the (slow) model run */
    loadtest("model");
    dc_disc_stats_print("end");
    printf("GDB: done\n");
    printf("UNLEASHED-DC: exit\n");
    g_spin_run = 0;
    return 0;
}
