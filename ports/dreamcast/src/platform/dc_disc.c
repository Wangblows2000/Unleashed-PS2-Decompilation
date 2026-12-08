/* See dc_disc.h. One reader thread owns the drive: synchronous reads are queued at the front and waited for,
 * asynchronous requests are queued FIFO. KOS facts used (kernel/arch/dreamcast/hardware/cdrom.c):
 *  - cdrom_read_sectors_ex(buf, fad, n, true): CD_CMD_DMAREAD into (buf & 0x1FFFFFFF); needs 32-byte alignment;
 *    invalidates the operand cache over n * 2048 bytes for cacheable addresses; the calling thread sleeps on a
 *    semaphore signalled by the G1 DMA-end IRQ (or the vblank check), so other threads keep the CPU.
 *  - cdrom_read_sectors(buf, fad, n): PIO (2-byte alignment); the BIOS copies the data (CPU time).
 *  - every command holds KOS's own G1 ATA semaphore; all commands here additionally come from one thread.
 * DMA targets must be physical RAM addresses. P1/P2 pointers (SH-4 0x8C000000.. / 0xAC000000..) are used directly.
 * PS2 heap/window pointers (TLB-mapped P0, < 0x80000000) are translated with the DMA module's dc_dma_phys
 * (src/dma/dc_dma.c), purged from the operand cache through their own virtual address (cache synonyms), and
 * the transfer goes to the uncached P2 alias of the physical range. KOS then skips its own cache invalidation.
 * Only a sector that straddles a physical page break is read through the bounce buffer. Without the DMA module
 * in the link (weak symbols) every P0 transfer uses the bounce buffer, as before. */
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
#define RETRIES    3
#define CACHE_N    8                     /* sector cache: directory sectors, byte-read head/tail sectors */

static uint32_t g_root_lba, g_root_size;
static uint8_t  g_bounce[BOUNCE_SCT * 2048] __attribute__((aligned(32)));
static uint32_t g_next_lba = 0xFFFFFFFFu;     /* drive head model for the benchmark throttle */

/* src/dma/dc_dma.h (DMA workstream); weak so builds without dc_dma.c keep linking (bounce path) */
extern uint32_t dc_dma_phys(const void *p, size_t *contig) __attribute__((weak));
extern void dc_dma_purge(const void *p, size_t n) __attribute__((weak));

/* ---- low level: called on the reader thread only ---- */
static int dma_ok(const void *buf) {
    uintptr_t a = (uintptr_t)buf;
    return dc_disc_use_dma && !(a & 31) && a >= 0x80000000u && a < 0xC0000000u;
}

static int cmd_read(uint32_t lba, uint32_t n, void *buf, int dma) {
    int r = -1, tries;
    for (tries = 0; tries <= RETRIES; tries++) {
        r = dma ? cdrom_read_sectors_ex(buf, lba + 150, n, true) : cdrom_read_sectors(buf, lba + 150, n);  /* FAD = LBA + 150 */
        if (r == ERR_OK) return 0;
        dc_disc_stats.retries++;
        printf("DISC: read lba %u x%u %s failed (%d), try %d\n", (unsigned)lba, (unsigned)n, dma ? "dma" : "pio", r, tries + 1);
        if (r == ERR_DISC_CHG || r == ERR_NO_DISC || r == ERR_TIMEOUT) cdrom_reinit();
    }
    dc_disc_stats.errors++;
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
                r = cmd_read(lba, k, (void *)(uintptr_t)(0xA0000000u | pa), 1);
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
static volatile uint32_t g_done_seq;
/* reader progress, for the stuck-wait report: 0 waiting for work, 1 dequeued, 2 in raw_read, 3 in done(), 4 done */
static volatile int g_phase;
static volatile uint32_t g_cur_lba, g_cur_n;
static dc_disc_req *volatile g_cur;

static void *reader(void *arg) {
    (void)arg;
    for (;;) {
        dc_disc_req *r;
        int32_t st;
        g_phase = 0;
        sem_wait(&g_qsem);
        mutex_lock(&g_q);
        r = g_head;
        if (r) { g_head = r->next; if (!g_head) g_tail = 0; r->next = 0; }
        mutex_unlock(&g_q);
        if (!r) continue;
        g_cur = r; g_cur_lba = r->lba; g_cur_n = r->nsct; g_phase = 2;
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
        g_done_seq++;
        g_phase = 4;
        cond_broadcast(&g_cv);
        mutex_unlock(&g_q);
    }
    return 0;
}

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
}

int dc_disc_submit(dc_disc_req *r, int front) {
    if (!g_reader) start_reader();
    if (!g_reader) return -1;
    mutex_lock(&g_q);
    r->state = DC_DISC_REQ_QUEUED;
    r->next = 0;
    if (front) { r->next = g_head; g_head = r; if (!g_tail) g_tail = r; }
    else { if (g_tail) g_tail->next = r; else g_head = r; g_tail = r; }
    mutex_unlock(&g_q);
    sem_signal(&g_qsem);
    return 0;
}

static int pending(const dc_disc_req *r) {
    int32_t s = r->state;
    return s == DC_DISC_REQ_QUEUED || s == DC_DISC_REQ_BUSY || (s & 0x100);
}

int dc_disc_wait(dc_disc_req *r) {
    int waited = 0;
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
    if (thd_get_current() == g_reader && g_reader) return raw_read(lba, nsct, buf);   /* from a done() handler */
    memset(&r, 0, sizeof r);
    r.lba = lba; r.nsct = nsct; r.buf = buf;
    if (dc_disc_submit(&r, 1)) return -1;
    return dc_disc_wait(&r);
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

int dc_disc_init(void) {
    cd_toc_t toc;
    uint32_t lba = 45000;
    static uint8_t pvd[2048] __attribute__((aligned(32)));
    int i;
    cdrom_reinit();
    if (cdrom_read_toc(&toc, true) == 0) {
        for (i = TOC_TRACK(toc.last); i >= TOC_TRACK(toc.first); i--)
            if (TOC_CTRL(toc.entry[i - 1]) == 4) { lba = TOC_LBA(toc.entry[i - 1]) - 150; break; }
    }
    start_reader();
    if (dc_disc_read_lba(lba + 16, 1, pvd) || memcmp(pvd, "\001CD001", 6)) return -1;
    g_root_lba  = le32(pvd + 156 + 2);
    g_root_size = le32(pvd + 156 + 10);
    return 0;
}

static int namecmp(const uint8_t *rec, const char *name, size_t len) {
    size_t n = rec[32], i;
    const uint8_t *s = rec + 33;
    for (i = 0; i < n && s[i] != ';'; i++) ;
    n = i;
    if (n && s[n - 1] == '.') n--;              /* "NAME." for extension-less files */
    if (n != len) return 1;
    for (i = 0; i < n; i++) if (toupper(s[i]) != toupper((unsigned char)name[i])) return 1;
    return 0;
}

int dc_disc_open(const char *path, dc_disc_file *out) {
    uint32_t lba = g_root_lba, size = g_root_size;
    uint8_t sec[2048];
    while (*path == '/' || *path == '\\') path++;
    while (*path) {
        const char *e = path;
        uint32_t s, found = 0;
        while (*e && *e != '/' && *e != '\\') e++;
        for (s = 0; s < (size + 2047) / 2048 && !found; s++) {
            uint32_t p = 0;
            if (cached(lba + s, 0, 2048, sec)) return -1;
            while (p < 2048 && sec[p]) {
                if (!namecmp(sec + p, path, (size_t)(e - path))) {
                    lba = le32(sec + p + 2); size = le32(sec + p + 10);
                    found = 1; break;
                }
                p += sec[p];
            }
        }
        if (!found) return -1;
        path = e;
        while (*path == '/' || *path == '\\') path++;
    }
    out->lba = lba; out->size = size;
    return 0;
}

void dc_disc_stats_print(const char *tag) {
    dc_disc_stats_t *s = &dc_disc_stats;
    printf("DISC %s: reqs %u sectors %u (dma %u p0-dma %u bounce %u pio %u) busy %u ms retries %u errors %u cache %u/%u\n",
           tag ? tag : "", (unsigned)s->reqs, (unsigned)s->sectors, (unsigned)s->dma_sectors, (unsigned)s->p0_sectors, (unsigned)s->bounce_sectors,
           (unsigned)s->pio_sectors, (unsigned)(s->busy_us / 1000), (unsigned)s->retries, (unsigned)s->errors,
           (unsigned)s->cache_hits, (unsigned)(s->cache_hits + s->cache_misses));
}
#endif
