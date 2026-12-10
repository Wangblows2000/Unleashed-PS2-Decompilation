/* dc_cold: disc-backed demand paging of cold translated code (see dc_cold.h, docs/MEMORY_FIT.md). */
#include "dc_cold.h"
#include "dc_vmem.h"
#include "../platform/dc_disc.h"
#include "../platform/dc_inflate.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <kos/thread.h>
#include <kos/mutex.h>
#include <arch/timer.h>
#include <arch/irq.h>
#include <dc/pvr.h>

/* coldsplit.py linker-script symbols (the assembler names: SH-ELF prepends '_' to C names, so name them explicitly) */
extern char __cold_start[] __asm__("__cold_start") __attribute__((weak));
extern char __cold_end[] __asm__("__cold_end") __attribute__((weak));

static dc_disc_file cold_file;
static uint32_t cold_lo, cold_hi;
static uint32_t pageins, reads_failed;

/* Compressed COLD.BIN ('DCC1', src/mem/tools/coldpack.py): page table, then every 64 KiB page as raw DEFLATE
 * (packed, offset % 2048 + length <= 64 KiB) or stored (sector-aligned, read straight into the frame).
 * A compressed page is read into a 32-sector bounce buffer as a CHAIN of zchunk-sector requests: the first goes to
 * the front of the dc_disc queue, each one's done() (reader thread) queues the next at the front, so the drive
 * reads them back to back while the faulting thread inflates (dc_inflate.c, the DCZ1 decoder) the chunks that have
 * landed; its refill() waits for the next one. Page-in ~ read time + inflate of the last chunk, instead of read +
 * inflate of the whole page. One bounce + inflate context + request chain, serialised by zlock (page-ins may come
 * from several threads; each blocks in the disc wait anyway). ztab == NULL: plain image (sh-elf-objcopy -j .cold). */
#define DCC_MAGIC  0x31434344u              /* "DCC1" */
#define DCC_STORED 0x80000000u
#define ZB_SCT     (DC_VM_FRAME / 2048)
#ifndef DC_COLD_CHUNK
#define DC_COLD_CHUNK 32u   /* sectors per chained request; 32 = one GD-ROM command per page (header word 6 overrides:
                             * coldpack --chunk). Emulator A/B (docs/MEMORY_FIT.md section 12): every extra command costs
                             * 12-14 ms, more than the inflate it overlaps, so chunks 2/4/8 lose to 32 */
#endif
static uint32_t *ztab, znpages, zsize;      /* ztab[2i] = file offset, ztab[2i+1] = length | DCC_STORED */
static uint8_t *zbounce;
static dc_inflate_ctx *zctx;
static mutex_t zlock = MUTEX_INITIALIZER;
static dc_disc_req zq[ZB_SCT];              /* the chain of the current page-in (zlock) */
static uint32_t zq_n, zq_next, zchunk = DC_COLD_CHUNK, zspan_lo, zspan_hi;
static uint64_t z_wait_ns, z_fill_ns;       /* compressed page-ins: time blocked on the disc, total */
static uint64_t s_wait_ns;                  /* stored page-ins: time in the read (submit to completion) */
static uint32_t z_pageins, z_stored, z_sct, z_sct_raw, z_reqs, z_bad;
static struct { const char *label; uint32_t n; } by_thread[8];   /* page-ins per faulting thread (KOS label) */

static void count_thread(void) {
    const char *l = thd_current ? thd_current->label : "?";
    for (int i = 0; i < 8; i++) {
        if (!by_thread[i].label) by_thread[i].label = l;
        if (by_thread[i].label == l) { by_thread[i].n++; return; }
    }
}

/* THREAD fill: runs on the faulting thread (normal context, may block). One 64 KiB page = 32 sectors, queued at
 * the front of the dc_disc request queue so a page-in is not stuck behind bulk AFS/ADX reads. The page past the
 * end of COLD.BIN is partially filled (rest zeroed). */
static uint8_t seen[64];                                /* 512 pages = 32 MiB of .cold */
static uint32_t distinct;
#ifdef DC_COLD_REPORT
static uint16_t pin_temp[sizeof seen * 8];             /* page-ins per page (test builds): "cold: temp" rows for
                                                         * coldpack.py --temp (which pages to keep stored) */
#endif
#ifdef DC_VM_FAULTLOG
static struct { uint32_t va, n; } flog[1024];
#endif
static int cold_read(uint32_t sct, uint32_t nsct, void *buf) {
    dc_disc_req r;
    memset(&r, 0, sizeof r);
    r.lba = cold_file.lba + sct;
    r.nsct = nsct;
    r.buf = buf;
#ifdef DC_COLD_DEBUG
    printf("cold: read lba %lu nsct %lu buf %p\n", (unsigned long)r.lba, (unsigned long)nsct, buf);
#endif
    if (dc_disc_submit(&r, 1) == 0) return dc_disc_wait(&r);
    return dc_disc_read(&cold_file, sct, nsct, buf);   /* no reader thread: synchronous path */
}
/* reader thread, request i done: queue request i + 1 at the front (no gap, no reordering behind other requests) */
static void zq_chain(dc_disc_req *r) {
    uint32_t i = (uint32_t)(uintptr_t)r->user;
    if (i + 1 >= zq_n) return;
    if ((r->state & 0xFF) == DC_DISC_REQ_OK && dc_disc_submit(&zq[i + 1], 1) == 0) return;
    for (uint32_t k = i + 1; k < zq_n; k++) zq[k].state = DC_DISC_REQ_ERR;   /* never queued: waiters see the error */
}
/* inflate input: the compressed bytes of chunk zq_next, once it has landed */
static int zq_refill(void *user, const uint8_t **p, size_t *n) {
    (void)user;
    uint32_t i = zq_next, lo, hi;
    if (i >= zq_n) return 1;
    uint64_t t0 = timer_ns_gettime64();
    int rc = dc_disc_wait(&zq[i]);
    z_wait_ns += timer_ns_gettime64() - t0;
    if (rc) return 1;
    zq_next++;
    lo = i * zchunk * 2048; hi = lo + zq[i].nsct * 2048;
    if (lo < zspan_lo) lo = zspan_lo;
    if (hi > zspan_hi) hi = zspan_hi;
    *p = zbounce + lo; *n = hi - lo;
    return 0;
}
static long cold_inflate(void *dst, uint32_t len, uint32_t zo, uint32_t zl, uint32_t *nreq) {
    uint32_t s0 = zo / 2048, nsct = (zo % 2048 + zl + 2047) / 2048;
    zq_n = (nsct + zchunk - 1) / zchunk; zq_next = 0; zspan_lo = zo % 2048; zspan_hi = zspan_lo + zl;
    for (uint32_t k = 0; k < zq_n; k++) {
        memset(&zq[k], 0, sizeof zq[k]);
        zq[k].lba = cold_file.lba + s0 + k * zchunk;
        zq[k].nsct = nsct - k * zchunk < zchunk ? nsct - k * zchunk : zchunk;
        zq[k].buf = zbounce + k * zchunk * 2048;
        zq[k].done = zq_chain; zq[k].user = (void *)(uintptr_t)k;
        zq[k].state = DC_DISC_REQ_QUEUED;            /* a wait before the chain reaches it blocks */
    }
    *nreq = zq_n;
    if (dc_disc_submit(&zq[0], 1) != 0) {            /* no reader thread: whole extent synchronously, then inflate */
        zq_n = 0;
        if (dc_disc_read(&cold_file, s0, nsct, zbounce) != 0) return -1;
        return dc_inflate_ex(zctx, dst, len, zbounce + zspan_lo, zl, NULL, NULL);
    }
    long got = dc_inflate_ex(zctx, dst, len, NULL, 0, zq_refill, NULL);
    while (zq_next < zq_n) dc_disc_wait(&zq[zq_next++]);   /* drain: the chain writes the bounce buffer */
    return got;
}
/* ---- L2: spare PVR texture RAM as a second-level page cache (docs/MEMORY_FIT.md section 18) ----
 * On hardware every disc page-in is a GD-ROM seek (70-200 ms): a working set larger than the frame pool must not
 * cycle through the disc. L2 = L2_SLOTS uncompressed 64 KiB page images in VRAM (pvr_mem_malloc at dc_cold_init; the
 * PVR texture allocator works around the block):
 *  - head (slots 0..L2_HEAD-1 = .cold pages 0..L2_HEAD-1): the co-access order (src/mem/cold_order.txt) puts the code
 *    of the steady phases there (title, attract, file select, stage gameplay core). Read once at dc_cold_init through
 *    the still unused frame pool (sequential reads, inflated if packed), never replaced;
 *  - victims (the other slots): a page >= L2_HEAD whose frame is taken by the clock is copied into the least recently
 *    used victim slot, so pages cycle through VRAM, not the disc (level-agnostic: no per-stage list).
 * A page-in of a page held in L2 is a VRAM -> frame copy: no disc, no inflate. VRAM is accessed with fmov.d only (one
 * 64-bit bus access per 8 bytes in the 64-bit area; no store queues, so no interplay with TA submission), interrupts
 * masked per 256-byte block while FPSCR.SZ = 1. */
#define L2_SLOTS 28u                         /* 1792 KiB of VRAM */
#define L2_HEAD  18u                         /* pinned head pages; the rest are victim slots */
static uint8_t *l2;                          /* VRAM block, 64-bit area (pvr_mem_malloc) */
static uint32_t l2_n, l2_head;               /* slots carved, head slots filled */
static uint8_t l2_of[512];                   /* page -> slot + 1 (0 = not in L2); .cold <= 512 pages (seen[]) */
static uint16_t l2_page[L2_SLOTS];           /* slot -> page (0xFFFF = empty) */
static uint32_t l2_use[L2_SLOTS], l2_clock;  /* victim LRU stamps */
static uint16_t *ftag;                       /* frame -> page it holds (0xFFFF = none) */
static uint8_t *fpool;                       /* the frame pool (ftag index = (dst - fpool) / DC_VM_FRAME) */
static uint32_t nfpool;
static uint32_t l2_hits, l2_victims, l2_fill_ms;
static uint64_t l2_hit_ns, l2_vict_ns;

static void vram_copy(void *dst, const void *src, uint32_t n) {   /* n % 32 == 0, both 8-aligned */
    uint8_t *d = dst; const uint8_t *s = src;
    while (n) {                                 /* 256-byte blocks of four 64-bit loads then four 64-bit stores */
        uint32_t c = n > 256 ? 256 : n, k = c / 32;
        int old = irq_disable();
        __asm__ volatile(
            "fschg\n"
            "1:\n\t"
            "fmov.d @%1+,dr0\n\t"
            "fmov.d @%1+,dr2\n\t"
            "fmov.d @%1+,dr4\n\t"
            "fmov.d @%1+,dr6\n\t"
            "fmov.d dr0,@%0\n\t"
            "add #8,%0\n\t"
            "fmov.d dr2,@%0\n\t"
            "add #8,%0\n\t"
            "fmov.d dr4,@%0\n\t"
            "add #8,%0\n\t"
            "fmov.d dr6,@%0\n\t"
            "dt %2\n\t"
            "bf/s 1b\n\t"
            "add #8,%0\n\t"
            "fschg\n"
            : "+r"(d), "+r"(s), "+r"(k) :: "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "memory", "t");
        irq_restore(old);
        n -= c;
    }
}
static uint8_t *l2_slot(uint32_t s) { return l2 + s * DC_VM_FRAME; }
/* the frame dst is about to be refilled: its page (clean code) goes to a victim slot unless L2 has it */
static void l2_victim(void *dst) {
    if (!l2 || l2_n <= l2_head || !ftag) return;
    uint32_t k = (uint32_t)((uint8_t *)dst - fpool) / DC_VM_FRAME;
    if (k >= nfpool) return;
    uint32_t pg = ftag[k];
    ftag[k] = 0xFFFF;
    if (pg == 0xFFFF || pg >= sizeof l2_of || l2_of[pg]) return;
    uint32_t s = l2_head, best = ~0u;
    for (uint32_t i = l2_head; i < l2_n; i++) {                    /* empty slot, else the least recently used */
        if (l2_page[i] == 0xFFFF) { s = i; break; }
        if (l2_use[i] < best) { best = l2_use[i]; s = i; }
    }
    uint64_t t0 = timer_ns_gettime64();
    if (l2_page[s] != 0xFFFF) l2_of[l2_page[s]] = 0;
    vram_copy(l2_slot(s), dst, DC_VM_FRAME);
    l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); l2_use[s] = ++l2_clock;
    l2_victims++; l2_vict_ns += timer_ns_gettime64() - t0;
}
/* dc_cold_init, before the region is added (no page mapped, the pool is free): head pages -> VRAM */
static void l2_init(void *pool, unsigned nframes) {
    for (uint32_t i = 0; i < L2_SLOTS; i++) l2_page[i] = 0xFFFF;
    if (!ztab || !(ftag = malloc(nframes * sizeof *ftag))) return;
    for (unsigned i = 0; i < nframes; i++) ftag[i] = 0xFFFF;
    fpool = pool; nfpool = nframes;
    uint32_t want = L2_SLOTS, avail = pvr_mem_available();
    pvr_ptr_t p = pvr_mem_malloc(want * DC_VM_FRAME);
    if (!p) { printf("cold: l2: no VRAM for %lu KiB (free %lu KiB)\n", (unsigned long)(want * 64), (unsigned long)(avail >> 10)); return; }
    l2 = (uint8_t *)p; l2_n = want;
    uint64_t t0 = timer_ms_gettime64();
    uint32_t head = L2_HEAD < znpages ? L2_HEAD : znpages, pg = 0, cap = nframes * DC_VM_FRAME;
    while (pg < head) {                         /* read [first, last) spans that fit the pool, then copy page by page */
        uint32_t a = ztab[2 * pg] & ~2047u, q = pg, b = a;
        while (q < head) {
            uint32_t e = ztab[2 * q] + (ztab[2 * q + 1] & ~DCC_STORED);
            if (e - a > cap) break;
            b = e; q++;
        }
        if (q == pg) break;
        uint32_t nsct = (b - a + 2047) / 2048;
        if (dc_disc_read(&cold_file, a / 2048, nsct, pool) != 0) { printf("cold: l2: read failed\n"); break; }
        for (; pg < q; pg++) {
            uint32_t zo = ztab[2 * pg], zl = ztab[2 * pg + 1], n = zl & ~DCC_STORED, av = zsize - pg * DC_VM_FRAME;
            const uint8_t *src = (const uint8_t *)pool + (zo - a);
            if (av > DC_VM_FRAME) av = DC_VM_FRAME;
            memset(zbounce, 0, DC_VM_FRAME);
            if (zl & DCC_STORED) memcpy(zbounce, src, n < av ? n : av);
            else if (dc_inflate_ex(zctx, zbounce, DC_VM_FRAME, src, n, NULL, NULL) != (long)av) { printf("cold: l2: page %lu bad\n", (unsigned long)pg); goto out; }
            vram_copy(l2_slot(pg), zbounce, DC_VM_FRAME);
            l2_page[pg] = (uint16_t)pg; l2_of[pg] = (uint8_t)(pg + 1);
        }
    }
out:
    l2_head = pg;
    l2_fill_ms = (uint32_t)(timer_ms_gettime64() - t0);
    printf("cold: l2 %lu KiB VRAM at %p (free before %lu KiB): head pages 0..%lu read in %lu ms, %lu victim slots\n",
           (unsigned long)(l2_n * 64), (void *)l2, (unsigned long)(avail >> 10), (unsigned long)l2_head - 1, (unsigned long)l2_fill_ms,
           (unsigned long)(l2_n - l2_head));
}

static int cold_fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    (void)arg;
    uint32_t off = va - cold_lo, nsct, avail;
    int rc;
    l2_victim(dst);
    if (l2 && off / DC_VM_FRAME < sizeof l2_of && l2_of[off / DC_VM_FRAME] && len == DC_VM_FRAME) {   /* L2 hit */
        uint32_t s = l2_of[off / DC_VM_FRAME] - 1;
        uint64_t t0 = timer_ns_gettime64();
        vram_copy(dst, l2_slot(s), DC_VM_FRAME);
        if (s >= l2_head) l2_use[s] = ++l2_clock;
        l2_hits++; l2_hit_ns += timer_ns_gettime64() - t0;
        if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)(off / DC_VM_FRAME);
#ifdef DC_VM_FAULTLOG
        { extern volatile uint32_t dc_vm_fault_va; printf("cold: pi %lu %08lx l2\n", (unsigned long)(off / DC_VM_FRAME), (unsigned long)dc_vm_fault_va); }
#endif
        count_thread();
        return 0;
    }
    if (ztab) {
        uint32_t pg = off / DC_VM_FRAME;
        if (pg >= znpages) return -1;
        uint32_t zo = ztab[2 * pg], zl = ztab[2 * pg + 1];
        avail = zsize - pg * DC_VM_FRAME;
        if (avail > len) avail = len;
        uint64_t t0 = timer_ns_gettime64();
        uint32_t nreq = 1;
        if (zl & DCC_STORED) {                     /* stored page: sector-aligned, straight into the frame */
            nsct = ((zl & ~DCC_STORED) + 2047) / 2048;
            uint64_t t1 = timer_ns_gettime64();
            rc = cold_read(zo / 2048, nsct, dst);
            s_wait_ns += timer_ns_gettime64() - t1;
            z_stored++;
        } else {
            nsct = (zo % 2048 + zl + 2047) / 2048;
            mutex_lock(&zlock);
            long got = cold_inflate(dst, len, zo, zl, &nreq);
            mutex_unlock(&zlock);
            rc = 0;
            if (got != (long)avail) {
                if (!z_bad++) printf("cold: page %lu inflated to %ld bytes, expected %lu (COLD.BIN corrupt or stale)\n",
                                     (unsigned long)pg, got, (unsigned long)avail);
                rc = -1;
            }
        }
        z_fill_ns += timer_ns_gettime64() - t0;
        if (rc != 0) { reads_failed++; return -1; }
        z_pageins++; z_sct += nsct; z_sct_raw += (avail + 2047) / 2048; z_reqs += nreq;
        if (avail < len) memset((char *)dst + avail, 0, len - avail);
    } else {
        if (off >= cold_file.size) return -1;
        avail = cold_file.size - off;
        if (avail > len) avail = len;
        nsct = (avail + 2047) / 2048;
        rc = cold_read(off / 2048, nsct, dst);
#ifdef DC_COLD_DEBUG
        printf("cold: fill done rc %d first word %08lx\n", rc, (unsigned long)*(volatile uint32_t *)dst);
#endif
        if (rc != 0) { reads_failed++; return -1; }
        if (nsct * 2048 < len) memset((char *)dst + nsct * 2048, 0, len - nsct * 2048);
    }
    pageins++;
    if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)(off / DC_VM_FRAME);
#ifdef DC_VM_FAULTLOG
    { extern volatile uint32_t dc_vm_fault_va; printf("cold: pi %lu %08lx disc\n", (unsigned long)(off / DC_VM_FRAME), (unsigned long)dc_vm_fault_va); }
    {   /* test builds: page-ins per faulting address (the cold function entered, or a return / literal inside one) */
        extern volatile uint32_t dc_vm_fault_va;
        uint32_t a = dc_vm_fault_va, h = (a * 2654435761u) >> 22, k;
        for (k = 0; k < 16; k++, h = (h + 1) & 1023) {
            if (flog[h].va == a) { flog[h].n++; break; }
            if (!flog[h].n) { flog[h].va = a; flog[h].n = 1; break; }
        }
    }
#endif
    {   uint32_t pg = off / DC_VM_FRAME;   /* distinct pages ever loaded = cold working set beyond the hot list */
        if (pg < sizeof seen * 8 && !(seen[pg >> 3] & (1u << (pg & 7)))) { seen[pg >> 3] |= (uint8_t)(1u << (pg & 7)); distinct++; }
#ifdef DC_COLD_REPORT
        if (pg < sizeof seen * 8 && pin_temp[pg] < 0xFFFFu) pin_temp[pg]++;
#endif
    }
    count_thread();
    return 0;
}

#ifdef DC_COLD_REPORT   /* test builds: print the counters every DC_COLD_REPORT seconds while page-ins happen */
/* Heap touch census (test builds only; docs/MEMORY_FIT.md section 11): 64 KiB pages of the game heap block (base/size
 * at gp-0x52F4/-0x52F0, 12 descriptors at 0x00877280) holding any non-zero word. Lower bound of the RAM that a
 * demand-zero backing of the PS2 heap layout would have allocated so far (pages keep their content, like PS2). */
#define HC_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
static uint32_t heap_hw, heap_last;
static void heap_census(int force) {
    uint32_t base = HC_W32(0x00872C7Cu), size = HC_W32(0x00872C80u);
    if (!base || !size || size > 0x4000000u) return;
    uint32_t lo = base & ~0xFFFFu, hi = (base + size + 0xFFFFu) & ~0xFFFFu, n = 0;
    static uint8_t nz[1024], ever[1024];   /* ever: page non-zero at any sample (union = pages a demand-backed heap needs) */
    uint32_t ne = 0;
    for (uint32_t p = lo, k = 0; p < hi && k < sizeof nz; p += 0x10000, k++) {
        unsigned any = 0;
        for (uint32_t q = p; q < p + 0x10000 && !any; q += 0x1000) {   /* ANON pages: read the backed ones from P1 only */
            uint32_t pa = 0; int b = dc_vm_anon_peek(q, &pa);
            if (!b) continue;
            const volatile uint32_t *w = (const volatile uint32_t *)(uintptr_t)(b < 0 ? q : pa | 0x80000000u); unsigned i = 0;
            while (i < 0x400 && !w[i]) i++;
            any = i < 0x400;
        }
        nz[k] = any; n += nz[k]; ever[k] |= nz[k]; ne += ever[k];
    }
    if (n > heap_hw) heap_hw = n;
    if (!force && n == heap_last) return;
    heap_last = n;
    printf("heapscan: block %08lx+%06lx: %lu of %lu pages non-zero (%lu KiB), high water %lu KiB, ever %lu KiB |",
           (unsigned long)base, (unsigned long)size, (unsigned long)n, (unsigned long)((hi - lo) >> 16),
           (unsigned long)(n * 64), (unsigned long)(heap_hw * 64), (unsigned long)(ne * 64));
    for (int h = 0; h < 12; h++) {   /* heap h: pages non-zero now / ever / spanned, in the CURRENT layout */
        uint32_t b = HC_W32(0x00877280u + h * 0x30), s = HC_W32(0x00877280u + h * 0x30 + 4), c = 0, e = 0, t = 0;
        for (uint32_t p = b & ~0xFFFFu; p < b + s && p >= lo && p < hi; p += 0x10000) {
            t++; c += nz[(p - lo) >> 16]; e += ever[(p - lo) >> 16];
        }
        printf(" %d:%lu/%lu/%lu", h, (unsigned long)c, (unsigned long)e, (unsigned long)t);
    }
    printf("\n");
    dc_vm_anon_report();   /* ANON (demand-backed PS2 memory): pages backed, zero-fill time, misses */
    extern void dc_heaprel_report(void) __attribute__((weak));
    if (dc_heaprel_report) dc_heaprel_report();   /* game heap -> ANON frame release (src/mem/dc_heaprel.c) */
}
static void *reporter(void *a) {
    (void)a;
    uint32_t last = 0;
    for (;;) {
        thd_sleep(DC_COLD_REPORT * 1000);
        if (pageins != last) { last = pageins; dc_cold_stats(); }
        heap_census(0);
    }
    return NULL;
}
#endif

uint32_t dc_cold_pageins(void) { return pageins; }   /* dc_hud: page-ins since boot */

/* Always on: one line every 2 s while page-ins happen ("cold: rate 3.5 pi/s (7 in 2.0 s, total 412, fill 21934 ms)"), so
 * every serial log shows the paging rate of each phase (steady phases should print nothing). */
static void *rate_reporter(void *a) {
    (void)a;
    uint32_t last = 0, last_h = 0;
    uint64_t t0 = timer_ms_gettime64();
    for (;;) {
        thd_sleep(2000);
        uint32_t n = pageins, h = l2_hits; uint64_t t1 = timer_ms_gettime64();
        if (n != last || h != last_h) {
            last_h = h;
            uint32_t d = n - last, ms = (uint32_t)(t1 - t0);
            printf("cold: rate %lu.%lu pi/s (%lu in %lu ms, total %lu, fill %lu ms) | l2 hits %lu (%lu us each) victims %lu (%lu us each)\n",
                   (unsigned long)(d * 1000 / ms), (unsigned long)(d * 10000 / ms % 10), (unsigned long)d, (unsigned long)ms,
                   (unsigned long)n, (unsigned long)(z_fill_ns / 1000000), (unsigned long)l2_hits,
                   (unsigned long)(l2_hits ? l2_hit_ns / 1000 / l2_hits : 0), (unsigned long)l2_victims,
                   (unsigned long)(l2_victims ? l2_vict_ns / 1000 / l2_victims : 0));
            last = n;
        }
        t0 = t1;
    }
    return NULL;
}

/* dc_psmem sizes the PS2 heap from the free KOS heap: it calls this first (weak ref), so the frame pool is taken
 * before the heap and the KOS reserve stays intact (a pool allocated after the heap fails on 16 MiB: the heap's
 * 1 MiB alignment slack and the free-list fragments are counted as free but cannot hold a 1 MiB pool). */
static void *pre_pool;
static unsigned pre_n;
static uint8_t *zmem;                       /* bounce (32 sectors) + inflate context: one block, freed for a plain image */
static int zmem_alloc(void) {
    if (!zmem && (zmem = memalign(32, DC_VM_FRAME + sizeof(dc_inflate_ctx)))) {
        zbounce = zmem; zctx = (dc_inflate_ctx *)(zmem + DC_VM_FRAME); zctx->yield = NULL; zctx->yield_bytes = 0;
    }
    return zmem ? 0 : -1;
}
int dc_cold_prealloc(unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    if (!pre_pool && (pre_pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME))) pre_n = nframes;
    zmem_alloc();                                        /* before the heap too; COLD.BIN is read in dc_cold_init */
    return pre_pool && zmem ? 0 : -1;
}

/* 'DCC1' header + page table (coldpack.py) -> ztab; 0 = compressed, 1 = plain image, -1 = bad file */
static int cold_open_table(void) {
    if (zmem_alloc() != 0 || dc_disc_read(&cold_file, 0, 1, zbounce) != 0) return -1;
    const uint32_t *h = (const uint32_t *)zbounce;
    if (h[0] != DCC_MAGIC) return 1;
    uint32_t np = h[3], tend = h[5] + np * 8, nsct = (tend + 2047) / 2048;
    if (h[1] != 1 || h[2] != DC_VM_FRAME || h[4] != cold_hi - cold_lo || np != (h[4] + DC_VM_FRAME - 1) / DC_VM_FRAME
        || nsct > ZB_SCT || (np && !(ztab = malloc(np * 8)))) {
        printf("cold: DCC1 header: version %lu page %lu pages %lu image %lu bytes; .cold is %lu bytes (stale COLD.BIN?)\n",
               (unsigned long)h[1], (unsigned long)h[2], (unsigned long)np, (unsigned long)h[4], (unsigned long)(cold_hi - cold_lo));
        return -1;
    }
    uint32_t toff = h[5];
    zsize = h[4]; znpages = np;
    if (h[6] >= 1 && h[6] <= ZB_SCT) zchunk = h[6];      /* packer's chunk hint (tuning without a relink) */
    if (nsct > 1 && dc_disc_read(&cold_file, 0, nsct, zbounce) != 0) return -1;
    memcpy(ztab, zbounce + toff, np * 8);
    for (uint32_t i = 0; i < np; i++) {
        uint32_t o = ztab[2 * i], l = ztab[2 * i + 1];
        int bad = l & DCC_STORED ? o % 2048 || (l & ~DCC_STORED) > DC_VM_FRAME : o % 2048 + l > DC_VM_FRAME;
        if (bad || o + (l & ~DCC_STORED) > cold_file.size) {
            printf("cold: DCC1 page %lu entry %08lx+%08lx invalid\n", (unsigned long)i, (unsigned long)o, (unsigned long)l);
            return -1;
        }
    }
    return 0;
}

int dc_cold_contains(uint32_t addr) { return addr - cold_lo < cold_hi - cold_lo; }

int dc_cold_init(const char *path, unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    cold_lo = (uint32_t)(uintptr_t)__cold_start;
    cold_hi = (uint32_t)(uintptr_t)__cold_end;
    if (dc_disc_open(path, &cold_file) != 0) { printf("cold: %s missing\n", path); return -1; }
    int fmt = cold_open_table();
    if (fmt < 0) return -1;
    if (fmt == 1) {                                      /* plain image: no bounce / inflate context */
        free(zmem); zmem = NULL; zbounce = NULL; zctx = NULL;
        if (cold_file.size < cold_hi - cold_lo) {
            printf("cold: %s smaller than .cold (%lu bytes)\n", path, (unsigned long)(cold_hi - cold_lo));
            return -1;
        }
    }
    void *pool = pre_pool && pre_n == nframes ? pre_pool : NULL;
    if (!pool) { free(pre_pool); pre_pool = NULL; pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME); }
    if (!pool) { printf("cold: no memory for %u frames\n", nframes); return -1; }
    if (dc_vm_init(pool, nframes) != 0) return -1;
    l2_init(pool, nframes);
    dc_vm_noblock_thread("gdrom");                       /* dc_disc reader: a page-in there would wait for itself */
    uint32_t size = (cold_hi - cold_lo + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    if (dc_vm_add_paged(cold_lo, size, NULL, cold_fill, NULL) != 0) { printf("cold: add_paged failed\n"); return -1; }
#ifdef DC_COLD_REPORT
    thd_create(1, reporter, NULL);                       /* detached, default priority */
#endif
    thd_create(1, rate_reporter, NULL);
    printf("cold: .cold %#lx..%#lx (%lu KiB) paged from %s (%s, %lu KiB), %u x 64 KiB frames\n", (unsigned long)cold_lo,
           (unsigned long)cold_hi, (unsigned long)((cold_hi - cold_lo) >> 10), path,
           ztab ? "DCC1 deflate pages" : "plain image", (unsigned long)(cold_file.size >> 10), nframes);
    if (ztab) printf("cold: DCC1 %lu pages, chained reads of %lu sectors\n", (unsigned long)znpages, (unsigned long)zchunk);
    return 0;
}

void dc_cold_stats(void) {
    printf("cold: pageins %lu (distinct pages %lu = %lu KiB, fill %lu us total), evictions %lu, resident TLB reloads %lu, read errors %lu, fatal %lu\n",
           (unsigned long)pageins, (unsigned long)distinct, (unsigned long)(distinct * 64),
           (unsigned long)(dc_vm_stats.thread_fill_ns / 1000), (unsigned long)dc_vm_stats.evictions,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)reads_failed, (unsigned long)dc_vm_stats.fatal);
    for (int i = 0; i < 8 && by_thread[i].label; i++) printf("cold: pageins on thread '%s': %lu\n", by_thread[i].label, (unsigned long)by_thread[i].n);
#ifdef DC_COLD_REPORT
    {   uint32_t np = (uint32_t)((cold_hi - cold_lo + DC_VM_FRAME - 1) / DC_VM_FRAME);
        if (np > sizeof seen * 8) np = sizeof seen * 8;
        for (uint32_t i = 0; i < np; i += 16) {            /* "cold: temp FIRST: c c c ..." (16 pages per row) */
            char line[16 * 6 + 24];
            int k = snprintf(line, sizeof line, "cold: temp %lu:", (unsigned long)i);
            for (uint32_t j = i; j < np && j < i + 16; j++) k += snprintf(line + k, sizeof line - (size_t)k, " %u", pin_temp[j]);
            printf("%s\n", line);
        }
    }
#endif
#ifdef DC_VM_FAULTLOG
    {   char line[200]; int k = 0;
        for (int i = 0; i < 1024; i++) if (flog[i].n) {
            if (!k) k = snprintf(line, sizeof line, "cold: faults");
            k += snprintf(line + k, sizeof line - (size_t)k, " %lx:%lu", (unsigned long)flog[i].va, (unsigned long)flog[i].n);
            if (k > 160) { printf("%s\n", line); k = 0; }
        }
        if (k) printf("%s\n", line);
    }
#endif
    if (ztab && z_pageins)
        printf("cold: DCC1 pageins %lu (%lu stored): sectors %lu (plain image %lu) in %lu requests of <= %lu, fill %lu us = %lu us per page-in, of it disc wait %lu us (compressed %lu, stored %lu), %lu corrupt\n",
               (unsigned long)z_pageins, (unsigned long)z_stored, (unsigned long)z_sct, (unsigned long)z_sct_raw,
               (unsigned long)z_reqs, (unsigned long)zchunk, (unsigned long)(z_fill_ns / 1000),
               (unsigned long)(z_fill_ns / 1000 / z_pageins), (unsigned long)((z_wait_ns + s_wait_ns) / 1000),
               (unsigned long)(z_wait_ns / 1000), (unsigned long)(s_wait_ns / 1000), (unsigned long)z_bad);
#ifdef DC_COLD_REPORT
    heap_census(1);
#endif
}
