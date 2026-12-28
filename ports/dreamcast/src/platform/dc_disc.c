/* See dc_disc.h. One reader thread owns the drive: synchronous reads are queued at the front and waited for,
 * asynchronous requests are queued FIFO. The commands themselves: dc_gdread.h (BIOS calls, not KOS's cdrom_read_sectors_ex,
 * which takes a failed DMA read for a good one).
 *  - DMA: CD_CMD_DMAREAD into (buf & 0x1FFFFFFF); needs 32-byte alignment; the calling thread sleeps on a semaphore
 *    signalled by the G1 DMA-end IRQ (or the vblank check), so other threads keep the CPU.
 *  - PIO (2-byte alignment): the BIOS copies the data (CPU time).
 *  - every command holds KOS's own G1 ATA semaphore; all commands here additionally come from one thread.
 * DMA targets must be physical RAM addresses. P1/P2 pointers (SH-4 0x8C000000.. / 0xAC000000..) are used directly.
 * PS2 heap/window pointers (TLB-mapped P0, < 0x80000000) are translated with the DMA module's dc_dma_phys
 * (src/dma/dc_dma.c), purged from the operand cache through their own virtual address (cache synonyms), and
 * the transfer goes to the uncached P2 alias of the physical range. KOS then skips its own cache invalidation.
 * Only a sector that straddles a physical page break is read through the bounce buffer. Without the DMA module
 * in the link (weak symbols) every P0 transfer uses the bounce buffer, as before. */
#include "platform/dc_crumb.h"
#include "dc_disc.h"
#include "dc_inflate.h"
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#ifdef _arch_dreamcast
#include <dc/cdrom.h>
#include <kos/thread.h>
#include <kos/mutex.h>
#include <kos/cond.h>
#include <kos/sem.h>
#include <kos/timer.h>
#include <arch/cache.h>
#include <arch/arch.h>
#include <arch/irq.h>
#include <dc/asic.h>
#include <dc/syscalls.h>
#include <dc/vblank.h>
#include "dc_hwwatch.h"
#include "dc_gdread.h"

dc_disc_stats_t dc_disc_stats;
uint32_t dc_disc_sim_kbps, dc_disc_sim_seek_us;
#ifndef DC_DISC_DMA_DEFAULT
#define DC_DISC_DMA_DEFAULT 1                /* 0: PIO (measurement builds only, see tests/gdrom/game.mk) */
#endif
int dc_disc_use_dma = DC_DISC_DMA_DEFAULT;
#ifndef DC_DISC_P0_DEFAULT
#define DC_DISC_P0_DEFAULT 1                 /* 0: TLB-mapped destinations through the bounce buffer (measurement) */
#endif
int dc_disc_p0_direct = DC_DISC_P0_DEFAULT;

#define BOUNCE_SCT 8                     /* 16 KiB DMA bounce (reader thread only). Used for one sector at a physical page
                                          * break (P0-direct DMA) or, without src/dma, in BOUNCE_SCT chunks: same data,
                                          * smaller chunks (bss_trim, docs/MEMORY_FIT.md section 10) */
#define CACHE_N    5                     /* sector cache: byte-read head/tail sectors */

static uint8_t  g_bounce[BOUNCE_SCT * 2048] __attribute__((aligned(32)));
static uint32_t g_next_lba = 0xFFFFFFFFu;     /* drive head model for the benchmark throttle */

/* src/dma/dc_dma.h (DMA workstream); weak so builds without dc_dma.c keep linking (bounce path) */
extern uint32_t dc_dma_phys(const void *p, size_t *contig) __attribute__((weak));
extern void dc_vm_hold(uint32_t pa, uint32_t n, int on) __attribute__((weak));   /* src/mem/dc_vmem.c */
extern void dc_dma_purge(const void *p, size_t n) __attribute__((weak));

/* ---- low level: called on the reader thread only ---- */
static int dma_ok(const void *buf) {
    uintptr_t a = (uintptr_t)buf;
    return dc_disc_use_dma && !(a & 31) && a >= 0x80000000u && a < 0xC0000000u;
}

/* ---- I/O accounting (always on; docs/GDROM.md "I/O accounting") ----
 * flycast transfers at about 1.8 MB/s and models no seek time; a real drive seeks for about 70 ms + 130 ms x
 * sqrt(distance / 360,000 sectors) whenever a command does not continue the previous one, plus about 2 ms per
 * command. Every drive command is counted per class (the opened file whose extent holds the LBA) with that projected
 * hardware time. One "[io]" line every IO_PERIOD_MS of activity (deltas), and one "[io] load" summary per burst of
 * non-stream reads (a burst ends after IO_GAP_MS without one: a game transition = one load burst). Reader thread only
 * (every command is issued there, or by a done() handler running on it), so no lock. */
enum { IOC_OTHER, IOC_AFS, IOC_SEBANK, IOC_COLD, IOC_STREAM, IOC_PSDATA, IOC_OVL, IOC_N };
static const char *const ioc_name[IOC_N] = { "other", "afs", "sebank", "cold", "stream", "psdata", "ovl" };
typedef struct { uint32_t cmds, sct, seeks; uint64_t proj_us, seek_us, emu_us; } io_acc;
static io_acc g_io[IOC_N], g_io_per[IOC_N], g_io_burst[IOC_N];   /* totals; at the last [io] line; at burst start */
#define IO_EXT 32
static struct { uint32_t lba, end; uint8_t cls; } g_ext[IO_EXT];
static int g_next_ext;
static uint32_t g_hd = 0xFFFFFFFFu;             /* drive head model: LBA after the previous command */
static uint64_t g_io_last_line, g_burst_t0, g_burst_last;
static int g_burst;
#define IO_PERIOD_MS 5000u
#define IO_GAP_MS    1000u
static int io_class_of_path(const char *p) {
    char u[64]; size_t i, n = strlen(p);
    const char *e;
    if (n > sizeof u - 1) p += n - (sizeof u - 1), n = sizeof u - 1;
    for (i = 0; i <= n; i++) u[i] = (char)toupper((unsigned char)p[i]);
    e = strrchr(u, '.');
    if (strstr(u, "ONEPS2.AFS")) return IOC_AFS;
    if (strstr(u, "SEBANK.BIN")) return IOC_SEBANK;
    if (strstr(u, "COLD.BIN")) return IOC_COLD;
    if (strstr(u, "PSDATA.BIN")) return IOC_PSDATA;
    if (strstr(u, "OVL") || (e && (!strcmp(e, ".OVL") || !strcmp(e, ".SH4")))) return IOC_OVL;
    if (e && (!strcmp(e, ".ADX") || !strcmp(e, ".AIX") || !strcmp(e, ".AHX") || !strcmp(e, ".SFD") || !strcmp(e, ".AST")))
        return IOC_STREAM;
    return IOC_OTHER;
}
static void io_note_file(const char *path, uint32_t lba, uint32_t size) {   /* dc_disc_open: remember the extent */
    int i, c = io_class_of_path(path);
    uint32_t end = lba + (size + 2047) / 2048;
    if (c == IOC_OTHER) return;
    for (i = 0; i < g_next_ext; i++) if (g_ext[i].lba == lba) return;
    irq_mask_t o = irq_disable();                                 /* callers on any thread; the reader reads */
    if (g_next_ext < IO_EXT) {
        g_ext[g_next_ext].lba = lba; g_ext[g_next_ext].end = end; g_ext[g_next_ext].cls = (uint8_t)c;
        g_next_ext++;
    }
    irq_restore(o);
}
static int io_class(uint32_t lba) {
    for (int i = 0; i < g_next_ext; i++) if (lba >= g_ext[i].lba && lba < g_ext[i].end) return g_ext[i].cls;
    return IOC_OTHER;
}
static uint32_t isqrt(uint32_t x) { uint32_t r = 0, b = 1u << 30; while (b > x) b >>= 2;
    while (b) { if (x >= r + b) { x -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; } return r; }
static uint32_t io_seek_us(uint32_t from, uint32_t to) {          /* 70 ms + 130 ms * sqrt(d / 360000) */
    uint32_t d = from > to ? from - to : to - from;
    return 70000u + (uint32_t)(130000ull * isqrt(d) / 600u);
}
static void io_fmt(char *b, size_t bn, const io_acc *a, const io_acc *base) {   /* per-class deltas, non-zero only */
    size_t o = 0;
    b[0] = 0;
    for (int c = 0; c < IOC_N && o < bn; c++) {
        uint32_t cm = a[c].cmds - base[c].cmds;
        if (!cm) continue;
        o += (size_t)snprintf(b + o, bn - o, " | %s %u cmd %u sct %u seek %u ms", ioc_name[c], (unsigned)cm,
                              (unsigned)(a[c].sct - base[c].sct), (unsigned)(a[c].seeks - base[c].seeks),
                              (unsigned)((a[c].proj_us - base[c].proj_us) / 1000));
    }
}
static void io_sum(const io_acc *a, const io_acc *base, uint32_t *cm, uint32_t *sk, uint32_t *sc, uint64_t *pj, uint64_t *sj, uint64_t *em) {
    *cm = *sk = *sc = 0; *pj = *sj = *em = 0;
    for (int c = 0; c < IOC_N; c++) {
        *cm += a[c].cmds - base[c].cmds; *sk += a[c].seeks - base[c].seeks; *sc += a[c].sct - base[c].sct;
        *pj += a[c].proj_us - base[c].proj_us; *sj += a[c].seek_us - base[c].seek_us; *em += a[c].emu_us - base[c].emu_us;
    }
}
static void io_burst_end(void) {
    char b[400];
    uint32_t cm, sk, sc; uint64_t pj, sj, em;
    io_sum(g_io, g_io_burst, &cm, &sk, &sc, &pj, &sj, &em);
    io_fmt(b, sizeof b, g_io, g_io_burst);
    printf("[io] load t=%u..%u ms (%u ms): %u cmd %u sct (%u KiB) %u seek, projected HW %u ms (seek %u, transfer+cmd %u), emulator drive %u ms%s\n",
           (unsigned)g_burst_t0, (unsigned)g_burst_last, (unsigned)(g_burst_last - g_burst_t0), (unsigned)cm, (unsigned)sc,
           (unsigned)(sc * 2u), (unsigned)sk, (unsigned)(pj / 1000), (unsigned)(sj / 1000), (unsigned)((pj - sj) / 1000),
           (unsigned)(em / 1000), b);
    {   /* ADXF totals with each load: inflate time, disc waits, caller-blocked time, prefetch / read-ahead hits */
        extern void ADXF_DcStatsPrint(const char *tag) __attribute__((weak));
        if (ADXF_DcStatsPrint) ADXF_DcStatsPrint("load");
    }
    g_burst = 0;
}
static void io_tick(uint64_t now_ms) {                            /* reader thread: periodic line, burst end */
    if (g_burst && now_ms - g_burst_last >= IO_GAP_MS) io_burst_end();
    if (now_ms - g_io_last_line >= IO_PERIOD_MS) {
        uint32_t cm, sk, sc; uint64_t pj, sj, em;
        io_sum(g_io, g_io_per, &cm, &sk, &sc, &pj, &sj, &em);
        if (cm) {
            char b[400];
            io_fmt(b, sizeof b, g_io, g_io_per);
            printf("[io] t=%u ms +%u ms: %u cmd %u sct %u seek, projected HW %u ms (seek %u), emulator drive %u ms%s\n",
                   (unsigned)now_ms, (unsigned)(now_ms - g_io_last_line), (unsigned)cm, (unsigned)sc, (unsigned)sk,
                   (unsigned)(pj / 1000), (unsigned)(sj / 1000), (unsigned)(em / 1000), b);
            memcpy(g_io_per, g_io, sizeof g_io);
        }
        g_io_last_line = now_ms;
    }
}
static void io_account(uint32_t lba, uint32_t n, uint64_t emu_us) {
    int c = io_class(lba);
    io_acc *a = &g_io[c];
    uint64_t now = timer_ms_gettime64();
    uint32_t sk = lba != g_hd ? (g_hd == 0xFFFFFFFFu ? 70000u : io_seek_us(g_hd, lba)) : 0;
    a->cmds++; a->sct += n; a->emu_us += emu_us;
    if (sk) { a->seeks++; a->seek_us += sk; }
    a->proj_us += sk + 2000u + (uint64_t)n * 2048u * 1000000u / 1800000u;
    g_hd = lba + n;
    if (c != IOC_STREAM) {
        if (!g_burst) { g_burst = 1; g_burst_t0 = now; memcpy(g_io_burst, g_io, sizeof g_io);
                        g_io_burst[c].cmds--; g_io_burst[c].sct -= n; g_io_burst[c].emu_us -= emu_us;   /* include this one */
                        if (sk) { g_io_burst[c].seeks--; g_io_burst[c].seek_us -= sk; }
                        g_io_burst[c].proj_us -= sk + 2000u + (uint64_t)n * 2048u * 1000000u / 1800000u; }
        g_burst_last = now;
    }
    io_tick(now);
}

static volatile uint32_t g_at = ~0u;        /* the sector after the last command: where the drive stands (~0 unknown) */
static volatile uint32_t g_cmd_t0, g_cmd_lba, g_cmd_n;   /* hang report: running drive command, start us | 1 (0 = none) */
static uint32_t g_nfile;                    /* files known (files_load): the disc is up */
static int g_opt;                           /* dc_disc_req.opt of the reader's request */
static void where(char *b, size_t n, uint32_t lba);
static void bad_note(int rc, int k, uint32_t lba, uint32_t n) {
    char w[32];
    where(w, sizeof w, lba);
    dc_disc_stats.retries++; dc_perf_gd[0]++;
    printf("DISC: read lba %u x%u (%s) failed: %s %ld/%ld, try %d\n", (unsigned)lba, (unsigned)n, w, gd_name[-rc], (long)gd_cs.err1, (long)gd_cs.err2, k);
    dc_perf_gd[1] = gd_st.inits;
}
#ifdef DC_BENCH
/* Bench disc, last line: the longest read that was good at once; the drive's longest pause and the good read after it (ms, ms, s). */
uint32_t dc_disc_bench[3];
static void bench_read(uint64_t t0, uint32_t bad0, int r) {
    static uint64_t end;
    const uint64_t t = timer_us_gettime64();
    const uint32_t ms = (uint32_t)(t - t0) / 1000u, idle = end ? (uint32_t)((t0 - end) / 1000000u) : 0;
    end = t;
    if (r || dc_disc_stats.retries != bad0) return;
    if (ms > dc_disc_bench[0]) dc_disc_bench[0] = ms;
    if (idle > dc_disc_bench[2]) { dc_disc_bench[2] = idle; dc_disc_bench[1] = ms; }
}
#endif
static int cmd_read(uint32_t lba, uint32_t n, void *buf, int dma) {
    const uint64_t t0 = timer_us_gettime64();
    DC_CRUMB(CR_DISC, lba, (uint32_t)(uintptr_t)buf | (dma ? 1u : 0u));
    g_cmd_lba = lba; g_cmd_n = n; g_cmd_t0 = (uint32_t)t0 | 1u;
    const int k = g_opt >= DC_DISC_TRY ? g_opt - DC_DISC_TRY : 0;
#ifdef DC_BENCH
    const uint32_t bad0 = dc_disc_stats.retries;
#endif
    const int r = gd_read_sure(lba, n, buf, dma, bad_note, k, g_opt >= DC_DISC_TRY ? k + 1 : g_opt ? 2 : GD_TRIES);
    g_cmd_t0 = 0;
#ifdef DC_BENCH
    bench_read(t0, bad0, r);
#endif
    g_at = !r ? lba + n : ~0u;
    io_account(lba, n, timer_us_gettime64() - t0);
#ifdef DC_ADXF_TRACE   /* ADXFTRACE=1: every drive command (tests/gdrom/load_phases.py) */
    printf("DISC C %u %u %u %u\n", (unsigned)(t0 / 1000), (unsigned)(timer_us_gettime64() - t0), (unsigned)lba, (unsigned)n);
#endif
    DC_CRUMB(CR_DISC_END, lba, (uint32_t)r);
    if (!r) {
        /* a P1 buffer's lines were dropped before the DMA only: one that a prefetch past the end of the memory before it loaded
         * while the DMA ran would stay, with the old bytes (raw_read does it for P0 destinations) */
        if (dma && (uintptr_t)buf >> 29 == 4 && dc_dma_purge) dc_dma_purge(buf, n * 2048u);
        return 0;
    }
    dc_disc_stats.errors++;
    if (!g_opt && g_nfile) {                /* nobody can go on without these bytes: say what the drive said, and stop */
        static char why[56];
        char w[32];
        where(w, sizeof w, lba);
        snprintf(why, sizeof why, "disc: %s %ld/%ld %s lba", gd_name[-r], (long)gd_cs.err1, (long)gd_cs.err2, w);
        if (dc_hw_fatal) dc_hw_fatal(why, lba);
        arch_abort();
    }
    return -1;
}

static int raw_read(uint32_t lba, uint32_t n, void *buf) {
    uint64_t t0 = timer_us_gettime64();
    int r = 0;
    if (!n) return 0;
    if (dma_ok(buf)) {
        r = cmd_read(lba, n, buf, 1);
        dc_disc_stats.dma_sectors += n;
    } else if (!dc_disc_use_dma && !((uintptr_t)buf & 1)) {
        r = cmd_read(lba, n, buf, 0);
        dc_disc_stats.pio_sectors += n;
    } else if (dc_disc_use_dma && dc_disc_p0_direct && dc_dma_phys && dc_dma_purge && !((uintptr_t)buf & 31)
               && (uintptr_t)buf < 0x80000000u) {
        uint8_t *d = buf;                            /* TLB-mapped destination: DMA to its physical pages */
        uint32_t left = n;
        while (left && !r) {
            size_t contig = 0;
            uint32_t pa = dc_dma_phys(d, &contig), k = (uint32_t)(contig / 2048u);
            if (pa == 0xFFFFFFFFu) { r = -1; break; }  /* unmapped: the caller's pointer is invalid */
            if (k > left) k = left;
            if (k) {
                dc_dma_purge(d, k * 2048u);          /* no dirty line may land on the DMA'd data later */
                if (dc_vm_hold) dc_vm_hold(pa, k * 2048u, 1);   /* a command can take longer than the pin of dc_dma_phys lasts */
                r = cmd_read(lba, k, (void *)(uintptr_t)(0xA0000000u | pa), 1);
                if (dc_vm_hold) dc_vm_hold(pa, k * 2048u, 0);
                dc_dma_purge(d, k * 2048u);          /* nor a line that a prefetch loaded while the DMA ran stay */
                dc_disc_stats.p0_sectors += k;
            } else {                                 /* physical page break inside this sector */
                k = 1;
                r = cmd_read(lba, 1, g_bounce, 1);
                if (!r) memcpy(d, g_bounce, 2048u);
                dc_disc_stats.bounce_sectors += 1;
            }
            lba += k; d += k * 2048u; left -= k;
        }
        lba -= n;
    } else {
        uint8_t *d = buf;
        uint32_t left = n;
        while (left && !r) {
            uint32_t k = left > BOUNCE_SCT ? BOUNCE_SCT : left;
            r = cmd_read(lba, k, g_bounce, dc_disc_use_dma);
            if (!r) memcpy(d, g_bounce, k * 2048u);
            lba += k; d += k * 2048u; left -= k;
        }
        dc_disc_stats.bounce_sectors += n;
        lba -= n;
    }
    if (dc_disc_sim_kbps) {   /* benchmark drive model: hold the drive for seek + transfer time */
        uint64_t want = (uint64_t)n * 2048u * 1000u / dc_disc_sim_kbps + (lba != g_next_lba ? dc_disc_sim_seek_us : 0);
        uint64_t el = timer_us_gettime64() - t0;
        if (el < want) thd_sleep((unsigned)((want - el + 999) / 1000));
    }
    g_next_lba = lba + n;
    dc_disc_stats.reqs++;
    dc_disc_stats.sectors += n;
    dc_disc_stats.busy_us += timer_us_gettime64() - t0;
    return r;
}

/* ---- reader thread and request queue ---- */
static kthread_t  *g_reader;
static mutex_t     g_q;                     /* sync objects: initialised in start_reader */
static condvar_t   g_cv;
static semaphore_t g_qsem;
static dc_disc_req *g_head, *g_tail;
int dc_disc_on_reader(void) { return g_reader && thd_get_current() == g_reader; }
static volatile uint32_t g_done_seq;
/* reader progress, for the stuck-wait report: 0 waiting for work, 1 dequeued, 2 in raw_read, 3 in done(), 4 done */
static volatile int g_phase;
static volatile uint32_t g_cur_lba, g_cur_n;
static dc_disc_req *volatile g_cur;
static int g_run;                           /* a request is with the reader (g_q) */
static int g_hold;                          /* dc_disc_hold calls that are on (g_q) */
static volatile uint32_t g_mus_n, g_mus_t;  /* pieces of music asked for and not in yet; when the last one ended, ms (g_q) */
/* What stays in the queue while the drive is held: read-aheads, and a piece of music (opt DC_DISC_TRY and up: only the music thread waits for it, with
 * 0.7 s and more in the ring; between two commands of a file page it costs the game a seek there and one back) */
#define Q_HELD(r) ((r)->ahead || (r)->opt >= DC_DISC_TRY)
extern int dc_cold_playing(void) __attribute__((weak));   /* src/mem/dc_cold.c */
static uint32_t g_urg;                      /* when the last urgent read ended, ms; 0: none (g_q) */
/* The page a stage waits for is seldom the last: its code runs on into the next one, or into a file page. A piece of music begun in between
 * costs that one the rest of the piece and a seek back (night battles: 300 ms for a file page that takes 150) */
static int q_soon(const dc_disc_req *r) {   /* r of Q_HELD stays a little longer; g_q held */
    const uint32_t now = (uint32_t)timer_ms_gettime64();
    return g_urg && now - g_urg < DC_DISC_NEXT && now - r->t0 < DC_DISC_LATE && dc_cold_playing && dc_cold_playing();
}
static dc_disc_req *q_take(void) {          /* the first request that may run now, out of the queue; g_q held */
    dc_disc_req *p = 0, *r = g_head;
    while (r && Q_HELD(r) && (g_hold || q_soon(r))) { p = r; r = r->next; }
    if (!r) return 0;
    if (p) p->next = r->next; else g_head = r->next;
    if (g_tail == r) g_tail = p;
    r->next = 0; g_run = 1;
    return r;
}

static void *reader(void *arg) {
    (void)arg;
    int soon = 0;                           /* a request waits by q_soon: its count is used up, so the queue is asked again without one */
    for (;;) {
        dc_disc_req *r;
        int32_t st;
        g_phase = 0;
        if (sem_wait_timed(&g_qsem, soon ? 10 : 250) < 0 && !soon) { io_tick(timer_ms_gettime64()); continue; }   /* idle: burst end, [io] */
        mutex_lock(&g_q);
        r = q_take();
        soon = g_head && !g_hold;           /* (or one behind r, whose count may be gone too) */
        mutex_unlock(&g_q);
        if (!r) continue;
        const int urgent = r->urgent, music = r->opt >= DC_DISC_TRY;       /* (done() may send r off again) */
        g_cur = r; g_cur_lba = r->lba; g_cur_n = r->nsct; g_phase = 2; g_opt = r->opt;
        st = raw_read(r->lba, r->nsct, r->buf) ? DC_DISC_REQ_ERR : DC_DISC_REQ_OK;
        g_phase = 3;
        if (r->done) {
            r->state = st | 0x100;                   /* done() sees the result in r->state & 0xFF; a resubmit re-queues r */
            r->done(r);
            mutex_lock(&g_q);
            if (r->state & 0x100) r->state = st;     /* not resubmitted */
        } else {
            mutex_lock(&g_q);
            r->state = st;
        }
        if (music) { g_mus_t = (uint32_t)timer_ms_gettime64(); g_mus_n--; }
        if (urgent) { g_urg = (uint32_t)timer_ms_gettime64(); g_urg += !g_urg; }
        g_run = 0;
        g_done_seq++;
        g_phase = 4;
        cond_broadcast(&g_cv);
        mutex_unlock(&g_q);
    }
    return 0;
}

/* Hang report line (dc_hwwatch.c): reader phase, running command age and extent, queue length, completions. */
int dc_disc_diag(char *b, int n) {
    uint32_t t0 = g_cmd_t0;
    int q = -1;                                 /* -1: queue locked (being changed) */
    if (g_reader && mutex_trylock(&g_q) == 0) { q = 0; for (dc_disc_req *r = g_head; r && q < 99; r = r->next) q++; mutex_unlock(&g_q); }
    return snprintf(b, (size_t)n, "disc ph%d cmd %lums lba %lu x%lu q%d done %lu", g_phase,
                    (unsigned long)(t0 ? ((uint32_t)timer_us_gettime64() - t0) / 1000u : 0), (unsigned long)g_cmd_lba,
                    (unsigned long)g_cmd_n, q, (unsigned long)g_done_seq);
}

/* Second line, always there: what the drive did wrong since boot (all 0: nothing). rt repeated reads, fail / lost / short / tmo by kind
 * (f and l without rt: "recovered error", no answer, but the data was there),
 * rst BIOS resets, init drive starts, pg pages wrong after a good read; the last failure's codes and sector. */
int dc_disc_diag2(char *b, int n) {
    return snprintf(b, (size_t)n, "gd rt%lu f%lu l%lu s%lu t%lu r%lu i%lu pg%lu e%ld/%ld @%lu", (unsigned long)dc_disc_stats.retries,
                    (unsigned long)gd_st.failed, (unsigned long)gd_st.lost, (unsigned long)gd_st.shrt, (unsigned long)(gd_st.tmo + gd_st.nosend),
                    (unsigned long)gd_st.resets, (unsigned long)gd_st.inits, (unsigned long)dc_perf_gd[2], (long)gd_st.err1, (long)gd_st.err2,
                    (unsigned long)gd_st.lba);
}

/* The drive holds the game up: a read (with its repeats) runs for more than 2 s. Bounded (dc_gdread.h), so no hang yet. */
int dc_disc_slow(void) { const uint32_t t0 = g_cmd_t0; return t0 && (uint32_t)timer_us_gettime64() - t0 > 2000000u; }

static mutex_t g_cm;
static void start_reader(void) {
    static kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = PRIO_DEFAULT - 1, .label = "gdrom" };
    if (g_reader) return;
    /* Runtime init, not static initializers: a soft restart (KOS exit -> entry point, e.g. after the dev build's
     * HEAP EXHAUSTED exit in flycast) clears .bss but keeps .data, so an initialised semaphore kept the previous
     * run's negative count, the first submit's signal was lost and dc_disc_init waited forever. */
    mutex_init(&g_q, MUTEX_TYPE_NORMAL); cond_init(&g_cv); sem_init(&g_qsem, 0); mutex_init(&g_cm, MUTEX_TYPE_NORMAL);
    g_head = g_tail = 0;
    g_reader = thd_create_ex(&at, reader, 0);
    DC_HW_NAME(&g_cv, "disc cv"); DC_HW_NAME(&g_qsem, "disc q"); DC_HW_NAME(&g_q, "disc mtx"); DC_HW_NAME(&g_cm, "disc sct");
}

extern void dc_vm_note_write(uint32_t va, uint32_t len) __attribute__((weak));   /* src/mem/dc_vmem.c */
extern void dc_vm_disc_asked(void) __attribute__((weak));   /* same file: its optional reads in a load give way */
int dc_disc_submit(dc_disc_req *r, int front) {
    if (!g_reader) start_reader();
    if (!g_reader) return -1;
    /* TLB-mapped destination (PS2 memory): DMA stores raise no write exception, so file-backed pages there stop being
     * file-backed first (may re-read a dropped page: caller's thread; the reader's chained resubmits are covered by
     * their first submit / the ADXF read start) */
    if (dc_vm_note_write && (uintptr_t)r->buf < 0x80000000u && thd_get_current() != g_reader)
        dc_vm_note_write((uint32_t)(uintptr_t)r->buf, r->nsct * 2048u);
    if (dc_vm_disc_asked) dc_vm_disc_asked();
    mutex_lock(&g_q);
    r->state = DC_DISC_REQ_QUEUED;
    r->next = 0; r->ahead = front < 0; r->urgent = front > 0 && !r->opt;   /* (a piece of music comes with front 1 too) */ r->t0 = (uint32_t)timer_ms_gettime64();
    if (r->opt >= DC_DISC_TRY) g_mus_n++;
    if (front > 0) { r->next = g_head; g_head = r; if (!g_tail) g_tail = r; }
    else { if (g_tail) g_tail->next = r; else g_head = r; g_tail = r; }
    mutex_unlock(&g_q);
    sem_signal(&g_qsem);
    return 0;
}

void dc_disc_hold(int on) {
    unsigned n = 0;
    if (!g_reader) start_reader();
    if (!g_reader) return;
    mutex_lock(&g_q);
    g_hold += on ? 1 : -1;
    int music = 0;
    if (!g_hold) for (const dc_disc_req *r = g_head; r; r = r->next) { n += Q_HELD(r); music |= !g_run & (r->opt >= DC_DISC_TRY); }
    mutex_unlock(&g_q);
    while (n--) sem_signal(&g_qsem);        /* the reader may have passed them over: once more for each (it takes nothing from an empty queue) */
    if (music) thd_pass();                  /* the reader takes it now: KOS switches at a wait or a tick only, and the next page of a row of them would hold the drive again before (the ring lasts 0.7 s) */
}

static int pending(const dc_disc_req *r) {
    int32_t s = r->state;
    return s == DC_DISC_REQ_QUEUED || s == DC_DISC_REQ_BUSY || (s & 0x100);
}

int dc_disc_wait(dc_disc_req *r) {
    int waited = 0;
#ifdef DC_ADXF_TRACE
    uint64_t t0 = timer_us_gettime64();
#endif
    mutex_lock(&g_q);
    while (pending(r)) {
        if (cond_wait_timed(&g_cv, &g_q, 2000) && pending(r) && (++waited & 7) == 1) {   /* report every 16 s */
            int n = 0;
            dc_disc_req *q;
            for (q = g_head; q && n < 64; q = q->next) n++;
            printf("DISC: wait stuck %d s: req %p lba %u x%u state %lx | queue %d (head %p) | reader %s phase %d req %p "
                   "lba %u x%u, completions %u\n", waited * 2, (void *)r, (unsigned)r->lba, (unsigned)r->nsct,
                   (unsigned long)r->state, n, (void *)g_head, g_reader ? "up" : "NONE", g_phase, (void *)g_cur,
                   (unsigned)g_cur_lba, (unsigned)g_cur_n, (unsigned)g_done_seq);
        }
    }
    mutex_unlock(&g_q);
#ifdef DC_ADXF_TRACE   /* who waited for which read, how long */
    if (timer_us_gettime64() - t0 >= 500) printf("DISC W %u %u %u %u %s\n", (unsigned)(t0 / 1000), (unsigned)(timer_us_gettime64() - t0),
                                                 (unsigned)r->lba, (unsigned)r->nsct, thd_get_current()->label);
#endif
    return r->state == DC_DISC_REQ_OK ? 0 : -1;
}

void dc_disc_wait_any(void) {
    uint32_t s;
    mutex_lock(&g_q);
    s = g_done_seq;
    while (s == g_done_seq) cond_wait(&g_cv, &g_q);
    mutex_unlock(&g_q);
}

int dc_disc_read_lba(uint32_t lba, uint32_t nsct, void *buf) {
    dc_disc_req r;
    if (!nsct) return 0;
    if (dc_disc_on_reader()) { g_opt = 0; return raw_read(lba, nsct, buf); }   /* from a done() handler */
    memset(&r, 0, sizeof r);
    r.lba = lba; r.nsct = nsct; r.buf = buf;
    if (dc_disc_submit(&r, 1)) return -1;
    return dc_disc_wait(&r);
}

/* Optional read (a read-ahead): only while nobody else has or waits for the drive and, without `seek`, it stands at lba: then nobody is
 * behind it for longer than these sectors (the caller asks for few), with it for a seek more. 0 = read, 1 = not now, nothing read, -1 = error. */
int dc_disc_read_on(uint32_t lba, uint32_t nsct, void *buf, int seek) {
    dc_disc_req r;
    if (!g_reader || thd_get_current() == g_reader) return -1;
    memset(&r, 0, sizeof r);
    r.lba = lba; r.nsct = nsct; r.buf = buf; r.opt = 1;
    mutex_lock(&g_q);
    if (g_head || g_run || g_hold || (!seek && g_at != lba)) { mutex_unlock(&g_q); return 1; }
    r.state = DC_DISC_REQ_QUEUED;
    g_head = g_tail = &r;
    mutex_unlock(&g_q);
    sem_signal(&g_qsem);
    return dc_disc_wait(&r);
}

/* The music thread reads piece after piece: a stream is being opened (some twelve pieces), and nobody fills the other streams meanwhile. A code page read
 * ahead between two pieces doubles the time of each (150 to 310 ms), and the stream that plays has 1.5 s in its ring */
int dc_disc_music(void) { return g_mus_n || (g_mus_t && (uint32_t)timer_ms_gettime64() - g_mus_t < DC_DISC_ROW); }

int dc_disc_idle(void) {
    mutex_lock(&g_q);
    const int idle = !g_head && !g_run && !g_hold;
    mutex_unlock(&g_q);
    return idle;
}

int dc_disc_read(const dc_disc_file *f, uint32_t sct, uint32_t nsct, void *buf) {
    return dc_disc_read_lba(f->lba + sct, nsct, buf);
}

/* ---- whole file, stored or DCZ1 ('DCZ1', u32 raw, u32 zsize, u32 0, raw deflate) ----
 * DCZ1: ZF_SCT-sector chunks are double-buffered through the reader thread and inflated in the caller as they
 * land (read and inflate overlap; temporary 128 KiB + 8 KiB, freed on return). */
#define ZF_SCT 32            /* 2 x 64 KiB in flight: fewer drive commands per MiB */
static uint32_t le32(const uint8_t *p);
typedef struct { const dc_disc_file *f; uint32_t nsct, next, cons; uint8_t *buf[2]; dc_disc_req r[2]; int err; } zfile;
static void zf_issue(zfile *z) {
    uint32_t c = z->next++, s = c & 1, sct = c * ZF_SCT;
    memset(&z->r[s], 0, sizeof z->r[s]);
    z->r[s].lba = z->f->lba + sct;
    z->r[s].nsct = z->nsct - sct < ZF_SCT ? z->nsct - sct : ZF_SCT;
    z->r[s].buf = z->buf[s];
    if (dc_disc_submit(&z->r[s], 1)) z->err = 1;
}
static int zf_refill(void *user, const uint8_t **p, size_t *n) {
    zfile *z = user;
    uint32_t c = z->cons, s = c & 1, off, len;
    if (z->err || c >= z->next) return 1;
    if (c > 0 && z->next * ZF_SCT < z->nsct) zf_issue(z);     /* chunk c-1 consumed: its buffer takes chunk c+1 */
    if (dc_disc_wait(&z->r[s])) { z->err = 1; return 1; }
    z->cons++;
    off = c ? 0u : 16u;                                        /* chunk 0 starts with the 16-byte header */
    len = z->r[s].nsct * 2048u;
    if ((uint64_t)(c * ZF_SCT) * 2048u + len > z->f->size) len = z->f->size - c * ZF_SCT * 2048u;
    *p = z->buf[s] + off; *n = len - off;
    return 0;
}
extern uint32_t dc_psmem_kos_sample(const char *where) __attribute__((weak));   /* KOS heap low-water (dc_psmem.c) */
long dc_disc_read_file_z(const dc_disc_file *f, void *dst, uint32_t cap) {
    uint8_t *mem;
    dc_inflate_ctx *ctx;
    zfile z;
    long r = -1;
    uint32_t raw = 0;
    int dcz;
    if (!f->size) return 0;
    mem = memalign(32, 2 * ZF_SCT * 2048 + sizeof *ctx);
    if (!mem) return -1;
    if (dc_psmem_kos_sample) dc_psmem_kos_sample("dcz1 buffers");   /* the largest transient KOS block */
    memset(&z, 0, sizeof z);
    z.f = f; z.nsct = (f->size + 2047) / 2048; z.buf[0] = mem; z.buf[1] = mem + ZF_SCT * 2048;
    ctx = (dc_inflate_ctx *)(mem + 2 * ZF_SCT * 2048);
    zf_issue(&z);                                              /* chunk 0 carries the header: no separate */
    if (z.nsct > ZF_SCT) zf_issue(&z);                         /* header read (and no second seek to it) */
    if (dc_disc_wait(&z.r[0])) z.err = 1;
    dcz = !z.err && f->size >= 16 && !memcmp(mem, "DCZ1", 4);
    if (dcz) {
        raw = le32(mem + 4);
        if (raw <= cap && 16 + le32(mem + 8) <= f->size) {
            memset(ctx, 0, sizeof *ctx);
            r = dc_inflate_ex(ctx, dst, raw, 0, 0, zf_refill, &z);
        }
    }
    while (z.cons < z.next) dc_disc_wait(&z.r[z.cons++ & 1]);  /* drain before freeing the buffers */
    free(mem);
    if (dcz) return r == (long)raw && !z.err ? r : -1;
    if (z.err || f->size > cap) return -1;                     /* stored file: read as is */
    return dc_disc_read(f, 0, z.nsct, dst) ? -1 : (long)f->size;
}

/* ---- sector cache (LRU, CACHE_N sectors) ---- */
static struct { uint32_t lba, age; int valid; } g_ce[CACHE_N];
static uint8_t g_cd[CACHE_N][2048] __attribute__((aligned(32)));
static uint32_t g_age;

/* Copies [off, off+len) of sector lba to dst through the cache. */
static int cached(uint32_t lba, uint32_t off, uint32_t len, void *dst) {
    int i, v = 0;
    mutex_lock(&g_cm);
    for (i = 0; i < CACHE_N; i++) if (g_ce[i].valid && g_ce[i].lba == lba) break;
    if (i < CACHE_N) dc_disc_stats.cache_hits++;
    else {
        for (i = 0, v = 1; v < CACHE_N; v++) if (!g_ce[v].valid || g_ce[v].age < g_ce[i].age) i = v;
        dc_disc_stats.cache_misses++;
        g_ce[i].valid = 0;
        if (dc_disc_read_lba(lba, 1, g_cd[i])) { mutex_unlock(&g_cm); return -1; }
        g_ce[i].valid = 1; g_ce[i].lba = lba;
    }
    g_ce[i].age = ++g_age;
    memcpy(dst, g_cd[i] + off, len);
    mutex_unlock(&g_cm);
    return 0;
}

int dc_disc_read_bytes(const dc_disc_file *f, uint32_t off, uint32_t len, void *buf) {
    uint8_t *d = buf;
    if (off & 2047) {                                   /* head */
        uint32_t o = off & 2047, c = 2048 - o;
        if (c > len) c = len;
        if (cached(f->lba + (off >> 11), o, c, d)) return -1;
        d += c; off += c; len -= c;
    }
    if (len >= 2048) {                                  /* whole sectors */
        uint32_t n = len >> 11;
        if (dc_disc_read(f, off >> 11, n, d)) return -1;
        d += n << 11; off += n << 11; len -= n << 11;
    }
    if (len && cached(f->lba + (off >> 11), 0, len, d)) return -1;   /* tail */
    return 0;
}

/* ---- ISO9660 on the high-density track ---- */
static uint32_t le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* Every file of the disc: hash of its upper-case path -> extent, read once at boot in one pass (345 files: 4 KiB, three
 * sectors of the sector cache). The directories lie at the inner edge of the disc, the data at the outer one: a lookup on
 * the disc cost 0.17-0.4 s of seeks per stage load, and a long seek under the music stream in play. */
#define FNV0 2166136261u
static struct { uint32_t h, lba, size; } *g_file;
static uint32_t fnv(uint32_t h, int c) { return (h ^ (uint8_t)c) * 16777619u; }
/* "cold+12": class of the file (its number in the table if it has none) and the sector in it */
static void where(char *b, size_t n, uint32_t lba) {
    for (uint32_t i = 0; i < g_nfile; i++) if (lba - g_file[i].lba < (g_file[i].size + 2047) / 2048) {
        const int c = io_class(lba);
        if (c != IOC_OTHER) snprintf(b, n, "%s+%lu", ioc_name[c], (unsigned long)(lba - g_file[i].lba));
        else snprintf(b, n, "file %lu+%lu", (unsigned long)i, (unsigned long)(lba - g_file[i].lba));
        return;
    }
    snprintf(b, n, "-");
}
static int files_load(uint32_t root_lba, uint32_t root_size) {
    enum { WIN = 16, DIRS = 96 };
    free(g_file); g_file = NULL; g_nfile = 0;
    struct { uint32_t lba, size, h; } *dir = malloc(DIRS * sizeof *dir);
    uint8_t *win = memalign(32, WIN * 2048);
    uint32_t nd = 1, cap = 0, w = ~0u;
    int bad = !dir || !win;
    if (!bad) { dir[0].lba = root_lba; dir[0].size = root_size; dir[0].h = FNV0; }
    for (uint32_t d = 0; d < nd && !bad; d++)                       /* breadth first = the order they lie in (make_gdi.py) */
        for (uint32_t k = 0; k < (dir[d].size + 2047) / 2048 && !bad; k++) {
            uint32_t l = dir[d].lba + k, p = 0;
            if (l < w || l >= w + WIN) { w = l; if (dc_disc_read_lba(w, WIN, win)) { bad = 1; break; } }
            const uint8_t *r = win + (l - w) * 2048;
            for (; p < 2048 && r[p]; p += r[p]) {
                const uint8_t *e = r + p; uint32_t n = 0, h = dir[d].h;
                if (e[32] == 1 && e[33] < 2) continue;              /* "." and ".." */
                while (n < e[32] && e[33 + n] != ';') n++;
                if (n && e[33 + n - 1] == '.') n--;                 /* "NAME." = a file without extension */
                for (uint32_t i = 0; i < n; i++) h = fnv(h, toupper(e[33 + i]));
                if (e[25] & 2) {
                    if (nd == DIRS) { bad = 1; break; }
                    dir[nd].lba = le32(e + 2); dir[nd].size = le32(e + 10); dir[nd++].h = fnv(h, '/');
                    continue;
                }
                for (uint32_t i = 0; i < g_nfile; i++) if (g_file[i].h == h) { printf("DISC: two files with path hash %08lx\n", (unsigned long)h); bad = 1; }
                if (g_nfile == cap) {
                    void *t = realloc(g_file, (cap += 64) * sizeof *g_file);
                    if (!t) { bad = 1; break; }
                    g_file = t;
                }
                g_file[g_nfile].h = h; g_file[g_nfile].lba = le32(e + 2); g_file[g_nfile++].size = le32(e + 10);
            }
        }
    free(win); free(dir);
    if (bad) { printf("DISC: directories not read\n"); return -1; }
    void *t = realloc(g_file, g_nfile * sizeof *g_file); if (t) g_file = t;
    printf("DISC: %lu files in %lu directories, table %lu B\n", (unsigned long)g_nfile, (unsigned long)nd, (unsigned long)(g_nfile * sizeof *g_file));
    return 0;
}

int dc_disc_init(void) {
    cd_toc_t toc;
    uint32_t lba = 45000;
    static uint8_t pvd[2048] __attribute__((aligned(32)));
    int i, hd, found = 0;
    gd_setup();
    gd_reinit();
    /* GD-ROM: high-density TOC, track 3 at LBA 45000. CD-R (multisession self-boot, tools/make_cdi.py): the drive has no
     * high-density area, so use the low-density TOC; its last CTRL=4 track is session 2 (data, LBA 11702). */
    for (hd = 1; hd >= 0 && !found; hd--) {
        cd_cmd_toc_params_t tp = { .area = hd ? CD_AREA_HIGH : CD_AREA_LOW, .buffer = &toc };
        if (gd_cmd(CD_CMD_GETTOC2, &tp, 0, 15000)) continue;
        if (TOC_TRACK(toc.first) < 1 || TOC_TRACK(toc.last) > 99 || TOC_TRACK(toc.first) > TOC_TRACK(toc.last)) continue;
        for (i = TOC_TRACK(toc.last); i >= TOC_TRACK(toc.first); i--)
            if (TOC_CTRL(toc.entry[i - 1]) == 4) { lba = TOC_LBA(toc.entry[i - 1]) - 150; found = 1; break; }
    }
    start_reader();
    if (dc_disc_read_lba(lba + 16, 1, pvd) || memcmp(pvd, "\001CD001", 6)) return -1;
    return files_load(le32(pvd + 156 + 2), le32(pvd + 156 + 10));
}

int dc_disc_open(const char *path, dc_disc_file *out) {
    uint32_t h = FNV0;
    const char *p = path;
    while (*p == '/' || *p == '\\') p++;
    for (; *p; p++) {
        if (*p == '/' || *p == '\\') { while (p[1] == '/' || p[1] == '\\') p++; if (p[1]) h = fnv(h, '/'); }
        else h = fnv(h, toupper((unsigned char)*p));
    }
    for (uint32_t i = 0; i < g_nfile; i++) if (g_file[i].h == h) {
        out->lba = g_file[i].lba; out->size = g_file[i].size;
        io_note_file(path, out->lba, out->size);
        return 0;
    }
    return -1;
}

void dc_disc_stats_print(const char *tag) {
    dc_disc_stats_t *s = &dc_disc_stats;
    printf("DISC %s: reqs %u sectors %u (dma %u p0-dma %u bounce %u pio %u) busy %u ms retries %u errors %u cache %u/%u\n",
           tag ? tag : "", (unsigned)s->reqs, (unsigned)s->sectors, (unsigned)s->dma_sectors, (unsigned)s->p0_sectors, (unsigned)s->bounce_sectors,
           (unsigned)s->pio_sectors, (unsigned)(s->busy_us / 1000), (unsigned)s->retries, (unsigned)s->errors,
           (unsigned)s->cache_hits, (unsigned)(s->cache_hits + s->cache_misses));
}
#endif
