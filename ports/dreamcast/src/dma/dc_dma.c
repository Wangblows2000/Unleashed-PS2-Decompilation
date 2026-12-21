/* Dreamcast transfer primitives: see dc_dma.h (API, synchronisation rules) and docs/DMA.md (measurements). */
#include "platform/dc_crumb.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <kos.h>
#include <arch/timer.h>
#include <arch/cache.h>
#include <kos/genwait.h>
#include <dc/pvr.h>
#include <dc/sq.h>
#include <dc/spu.h>
#include <dc/g2bus.h>
#include <dc/asic.h>
#include <dc/vblank.h>
#include <arch/dmac.h>
#include "dc_dma.h"
#include "../platform/dc_hwwatch.h"

dc_dma_stats_t dc_dma_stats;

/* ================================================================ address translation */
/* UTLB memory-mapped arrays (SH7750 hardware manual, "UTLB address array" / "UTLB data array 1"). */
#define UTLB_ADDR(e) (*(volatile uint32_t *)(0xF6000000u | ((uint32_t)(e) << 8)))
#define UTLB_DATA(e) (*(volatile uint32_t *)(0xF7000000u | ((uint32_t)(e) << 8)))
static const uint32_t pg_size[4] = { 1u << 10, 4u << 10, 64u << 10, 1u << 20 };

/* MRU of resolved pages. The static UTLB map (dc_psmem) is never changed after it is created. */
#define TCACHE 8
static struct { uint32_t va, pa, size; } tc[TCACHE];
static unsigned tc_next;

static int mmu_on(void) { return (*(volatile uint32_t *)0xFF000010u) & 1u; }   /* MMUCR.AT */

static int utlb_find(uint32_t va, uint32_t *pbase, uint32_t *vbase, uint32_t *size) {
    for (unsigned i = 0; i < TCACHE; i++)
        if (tc[i].size && va - tc[i].va < tc[i].size) { *vbase = tc[i].va; *pbase = tc[i].pa; *size = tc[i].size; return 1; }
    for (unsigned e = 0; e < 64; e++) {
        uint32_t a = UTLB_ADDR(e), d = UTLB_DATA(e);
        if (!(a & 0x100u) || !(d & 0x100u)) continue;
        uint32_t sz = pg_size[((d >> 6) & 2u) | ((d >> 4) & 1u)];
        uint32_t vb = a & ~0x3FFu & ~(sz - 1);
        if (va - vb >= sz) continue;
        uint32_t pb = d & 0x1FFFFC00u & ~(sz - 1);
        tc[tc_next].va = vb; tc[tc_next].pa = pb; tc[tc_next].size = sz; tc_next = (tc_next + 1) % TCACHE;
        *vbase = vb; *pbase = pb; *size = sz;
        return 1;
    }
    return 0;
}

extern uint32_t dc_vm_phys(uint32_t va, uint32_t *run) __attribute__((weak));   /* src/mem/dc_vmem.c */
uint32_t dc_dma_phys(const void *p, size_t *contig) {
    uint32_t va = (uint32_t)(uintptr_t)p;
    if (va >= 0x80000000u && va < 0xE0000000u) {          /* P1 / P2 / P3 (KOS: P3 unmapped, treat as identity) */
        if (contig) *contig = 0x20000000u - (va & 0x1FFFFFFFu);
        return va & 0x1FFFFFFFu;
    }
    if (va >= 0x80000000u || !mmu_on()) {                 /* P4, or P0 without MMU (= physical) */
        if (va >= 0xE0000000u) return 0xFFFFFFFFu;
        if (contig) *contig = 0x20000000u - (va & 0x1FFFFFFFu);
        return va & 0x1FFFFFFFu;
    }
    if (dc_vm_phys) {                                     /* dc_vmem (COLD=1 / DIRECT psmem): authoritative, the */
        uint32_t run, pa = dc_vm_phys(va, &run);          /* UTLB holds only recently refilled DIRECT pages */
        if (pa != 0xFFFFFFFFu) { if (contig) *contig = run; return pa; }
    }
    uint32_t pb, vb, sz;
    irq_mask_t m = irq_disable();
    int ok = utlb_find(va, &pb, &vb, &sz);
    irq_restore(m);
    if (!ok) return 0xFFFFFFFFu;
    uint32_t pa = pb + (va - vb);
    if (contig) {                                         /* extend over physically adjacent following pages */
        size_t c = sz - (va - vb);
        uint32_t nv = vb + sz, np = pb + sz;
        for (int k = 0; k < 64 && c < (16u << 20); k++) {
            m = irq_disable(); ok = utlb_find(nv, &pb, &vb, &sz); irq_restore(m);
            if (!ok || vb != nv || pb != np) break;
            c += sz; nv += sz; np += sz;
        }
        *contig = c;
    }
    return pa;
}

/* ================================================================ cache */
void dc_dma_wback(const void *p, size_t n) {
    if (!n) return;
    if (n >= DC_DMA_WBACK_ALL_MIN) { dcache_wback_all(); return; }
    uintptr_t a = (uintptr_t)p & ~31u, e = (uintptr_t)p + n;
    for (; a < e; a += 32) __asm__ __volatile__("ocbwb @%0" : : "r"(a) : "memory");
}
/* game build: the shared out-of-line purge in dc_ps2k_sys.c (one 16 KiB KOS line buffer for the whole port). Weak, so
 * the standalone tests (tests/dma) link without it and purge the range line by line instead (same result). */
extern void dc_dcache_purge_all(void) __attribute__((weak));
void dc_dma_purge(const void *p, size_t n) {
    if (!n) return;
    if (n >= DC_DMA_PURGE_ALL_MIN && dc_dcache_purge_all) { dc_dcache_purge_all(); return; }
    uintptr_t a = (uintptr_t)p & ~31u, e = (uintptr_t)p + n;
    for (; a < e; a += 32) __asm__ __volatile__("ocbp @%0" : : "r"(a) : "memory");
}

/* ================================================================ CPU copies */
void dc_sq_copy(void *hw_dst, const void *src, size_t n) { if (n >= 32) sq_cpy(hw_dst, src, n & ~31u); }
void dc_sq_copy_aram(uint32_t aram_off, const void *src, size_t n) { spu_memload_sq(aram_off, src, n); }

/* ================================================================ async DMA queues */
#define QN 64   /* power of two */
typedef struct {
    uint32_t src_pa, dst, len;
    uint8_t kind, last;
    dc_dma_ticket seq;
    dc_dma_cb cb; void *arg; void *to_free;
} req_t;
typedef struct {
    req_t q[QN];
    volatile uint32_t head, tail;           /* head: running / next to start; tail: next free */
    volatile int busy, stalled;
    volatile dc_dma_ticket done_seq;
    dc_dma_ticket issued_seq;
    volatile uint32_t t0;                   /* ms: the running request started / the head request first failed to start */
    uint32_t suspect, hw_seen;              /* watchdog (dma_vbl): head index seen lost / stuck at the previous vblank */
    int dead;                               /* hardware held after an abort: queued requests are dropped until it frees */
} engine_t;
static engine_t eng[DC_DMA_NENGINES];
static void *volatile freeq[QN];
static volatile uint32_t free_head, free_tail;
static int inited;

static void engine_start(int e);
static void irq_done(void *data) {                    /* interrupt context */
    int e = (int)(uintptr_t)data;
    engine_t *E = &eng[e];
    req_t *r = &E->q[E->head % QN];
    DC_CRUMB(CR_DMAIRQ, (uint32_t)e << 28 | (E->head & 0xFFFFFFF), r->src_pa);
    if (r->last) {
        E->done_seq = r->seq;
        if (r->to_free && free_tail - free_head < QN) freeq[free_tail++ % QN] = r->to_free;
        if (r->cb) r->cb(r->arg);
    }
    E->head++;
    E->busy = 0;
    if (E->head != E->tail) engine_start(e);
    /* Wake waiters and switch to them now: without the reschedule a woken thread waits for the next timeslice
     * (10 ms KOS tick; measured as a 10 ms dc_dma_wait() before this was added, docs/DMA.md). */
    /* cntmax must be positive: KOS genwait_wake_cnt() counts only then (cntmax -1 returns 0 even when it woke). */
    if (genwait_wake_cnt((void *)E, 1 << 20, 0) > 0 && irq_inside_int()) thd_schedule(true);
}

static const pvr_dma_type_t pvr_kind[4] = { PVR_DMA_TA, PVR_DMA_VRAM64, PVR_DMA_VRAM32, PVR_DMA_YUV };

/* Starts the head request (IRQs disabled by the caller or in IRQ context). The source is passed as its P2 alias:
 * KOS dma_map_src()/g2 masking then do no cache work (done at submit on the caller's own pointer) and yield the
 * physical address. */
static int ch2_idle(void) {                /* ~0.4 ms at most */
    for (int k = 0; k < 4096; k++) if (!dma_is_running(DMA_CHANNEL_2)) return 1;
    return 0;
}
static void engine_start(int e) {
    engine_t *E = &eng[e];
    req_t *r = &E->q[E->head % QN];
    int rc;
    DC_CRUMB(e == DC_DMA_PVR ? CR_PVRDMA : CR_AICADMA, r->src_pa | (uint32_t)r->kind << 29, r->dst ^ r->len << 20);
    uint32_t now = (uint32_t)timer_ms_gettime64();
    if (E->dead) rc = -1;                   /* hardware held after an abort: dma_vbl drops the queue until it frees */
    /* KOS dma_transfer() first waits for the previous ch2 transfer with an UNTIMED genwait that only the DMTE2 IRQ wakes,
     * and the PVR config enables no DMTE2 IRQ (completion = Holly's ch2-DMA-end event): a start while the SH-4 DMAC
     * still runs ch2 blocks that thread forever (in an IRQ it spins with IRQs masked). Flycast finishes ch2 at once
     * (CHCR2.TE set on start), hardware does not: TE is awaited here for a bounded spin (it follows Holly's end within
     * bus cycles), else the start is held (stalled) and retried by a waiter or dma_vbl. */
    else if (e == DC_DMA_PVR && !ch2_idle()) rc = -1;
    else if (e == DC_DMA_PVR)
        rc = pvr_dma_transfer((const void *)(uintptr_t)(0xA0000000u | r->src_pa), r->dst, r->len, pvr_kind[r->kind],
                              false, irq_done, (void *)(uintptr_t)e);
    else
        rc = spu_dma_transfer((void *)(uintptr_t)(0xA0000000u | r->src_pa), r->dst, r->len, 0, irq_done, (void *)(uintptr_t)e);
    if (rc == 0) { E->busy = 1; E->stalled = 0; E->t0 = now; }
    else {                                  /* channel held (foreign user / previous transfer): retried by waiters, dma_vbl */
        if (!E->stalled) E->t0 = now;
        E->stalled = 1; dc_dma_stats.start_fail++;
    }
}

/* ---- completion watchdog (docs/DMA.md "Hardware completion guard"): runs at every vblank in IRQ context ----
 * Every transfer here completes through an IRQ (Holly ch2-DMA end, G2 ch0 end). A wait on it is bounded: a request
 * running for DC_DMA_LOST_MS whose channel the hardware reports idle (C2DST / CHCR2, ADST) on two vblanks in a row (any
 * pending end event is dispatched between them) lost its IRQ: KOS's own end handler is called (it clears KOS's channel
 * state and calls irq_done). One still running after DC_DMA_ABORT_MS is aborted (DMAC ch2 / G2 enable off) and completed
 * the same way; a head request that could not be started for DC_DMA_ABORT_MS (channel held) is completed without a
 * transfer, as are the queued ones while the hardware stays held (dead). Each case is a HW-GUARD event: the data of
 * that transfer is lost (a frame's TA list or texture, a sound RAM upload), the game does not hang. */
#define DC_DMA_LOST_MS  50u     /* largest transfer: 64 KiB, < 2 ms on either engine */
#define DC_DMA_ABORT_MS 500u
static const uint16_t end_evt[DC_DMA_NENGINES] = { ASIC_EVT_PVR_DMA, ASIC_EVT_G2_DMA0 };
static asic_evt_handler_entry_t end_hnd[DC_DMA_NENGINES];
static int hw_busy(int e) {
    if (e == DC_DMA_PVR) return (*(volatile uint32_t *)0xA05F6808u & 1) || dma_is_running(DMA_CHANNEL_2);   /* SB_C2DST */
    return *(volatile uint32_t *)0xA05F7818u & 1;                                                          /* SB_ADST */
}
static void hw_abort(int e) {
    if (e == DC_DMA_PVR) { *(volatile uint32_t *)0xFFA0002Cu = 0; *(volatile uint32_t *)0xA05F6808u = 0; }   /* CHCR2, C2DST */
    else { *(volatile uint32_t *)0xA05F7814u = 0; *(volatile uint32_t *)0xA05F7818u = 0; }               /* SB_ADEN, ADST */
}
static void end_deliver(int e) {           /* IRQ context: as the end IRQ would */
    if (!end_hnd[e].hdl) {                  /* KOS's handler (pvr_dma / g2dma), read once: swap and restore */
        end_hnd[e] = asic_evt_set_handler(end_evt[e], NULL, NULL);
        asic_evt_set_handler(end_evt[e], end_hnd[e].hdl, end_hnd[e].data);
    }
    if (end_hnd[e].hdl) end_hnd[e].hdl(end_evt[e], end_hnd[e].data);
    else irq_done((void *)(uintptr_t)e);
}
static void dma_vbl(uint32_t code, void *data) {
    (void)code; (void)data;
    uint32_t now = (uint32_t)timer_ms_gettime64();
    for (int e = 0; e < DC_DMA_NENGINES; e++) {
        engine_t *E = &eng[e];
        if (E->busy) {
            uint32_t age = now - E->t0, hb = hw_busy(e);
            if (age < DC_DMA_LOST_MS || (hb && age < DC_DMA_ABORT_MS)) { E->suspect = 0; continue; }
            uint32_t key = E->head + 1;                     /* 0 = nothing suspected */
            if (E->suspect != key) { E->suspect = key; E->hw_seen = hb; continue; }   /* second look next vblank */
            E->suspect = 0;
            if (hb) { DC_HW_GUARD(e == DC_DMA_PVR ? HWG_DMA_STUCK_P : HWG_DMA_STUCK_A, age, E->q[E->head % QN].len, E->q[E->head % QN].src_pa);
                      hw_abort(e); E->dead = hw_busy(e); }
            else DC_HW_GUARD(e == DC_DMA_PVR ? HWG_DMA_LOST_P : HWG_DMA_LOST_A, age, E->q[E->head % QN].len, E->q[E->head % QN].src_pa);
            uint32_t h = E->head;
            end_deliver(e);
            if (E->busy && E->head == h) irq_done((void *)(uintptr_t)e);   /* KOS's handler saw nothing in flight */
        } else if (E->head != E->tail) {                    /* queued, not running: start failed (channel held) */
            if (E->dead && !hw_busy(e)) E->dead = 0;
            if (!E->stalled) { E->stalled = 1; E->t0 = now; }
            engine_start(e);
            if (E->busy) continue;
            if (!E->dead && now - E->t0 < DC_DMA_ABORT_MS) continue;
            DC_HW_GUARD(e == DC_DMA_PVR ? HWG_DMA_DROP_P : HWG_DMA_DROP_A, now - E->t0, E->tail - E->head, hw_busy(e));
            E->dead = hw_busy(e);
            while (!E->busy && E->head != E->tail) { E->stalled = 0; irq_done((void *)(uintptr_t)e); }   /* completes, tries the next */
            E->t0 = now;
        } else if (E->dead && !hw_busy(e)) E->dead = 0;
    }
}
/* Hang report line (dc_hwwatch.c): per engine busy, queued, age of the running / stalled request, stalled, dead. */
int dc_dma_diag(char *b, int n) {
    uint32_t now = (uint32_t)timer_ms_gettime64();
    int o = 0;
    for (int e = 0; e < DC_DMA_NENGINES && o < n; e++) {
        engine_t *E = &eng[e];
        o += snprintf(b + o, (size_t)(n - o), "%sdma%c b%d q%lu %lums s%d d%d", e ? " " : "", e ? 'A' : 'P', E->busy,
                      (unsigned long)(E->tail - E->head), (unsigned long)(E->busy || E->stalled ? now - E->t0 : 0), E->stalled, E->dead);
    }
    return o;
}

static void run_deferred(void) {
    while (free_head != free_tail) {
        void *p;
        irq_mask_t m = irq_disable();
        p = freeq[free_head % QN]; free_head++;
        irq_restore(m);
        free(p);
    }
}
static void kick(int e) {
    engine_t *E = &eng[e];
    irq_mask_t m = irq_disable();
    if (!E->busy && E->head != E->tail) engine_start(e);
    irq_restore(m);
}
void dc_dma_poll(void) {
    run_deferred();
    for (int e = 0; e < DC_DMA_NENGINES; e++) if (eng[e].stalled) kick(e);
}

int dc_dma_init(void) {
    if (inited) return 0;
    g2_dma_init();                              /* idempotent in KOS; pvr_dma_init() is part of pvr_init() */
    memset(eng, 0, sizeof eng);
    inited = 1;
    vblank_handler_add(dma_vbl, NULL);
    DC_HW_NAME(&eng[DC_DMA_PVR], "dmaP"); DC_HW_NAME(&eng[DC_DMA_AICA], "dmaA");
    return 0;
}

static int enqueue(int e, uint32_t src_pa, uint32_t dst, uint32_t len, int kind, int last, dc_dma_ticket seq,
                   dc_dma_cb cb, void *arg, void *to_free) {
    engine_t *E = &eng[e];
    for (;;) {                                  /* queue full: wait for the running request */
        irq_mask_t m = irq_disable();
        if (E->tail - E->head < QN) {
            req_t *r = &E->q[E->tail % QN];
            r->src_pa = src_pa; r->dst = dst; r->len = len; r->kind = (uint8_t)kind; r->last = (uint8_t)last;
            r->seq = seq; r->cb = cb; r->arg = arg; r->to_free = to_free;
            E->tail++;
            if (!E->busy) engine_start(e);
            irq_restore(m);
            dc_dma_stats.chunks[e]++;
            return 0;
        }
        if (E->stalled) { irq_restore(m); kick(e); m = irq_disable(); }
        if (E->tail - E->head >= QN) genwait_wait((void *)E, "dc_dma queue", 10);   /* woken by irq_done (IRQs off: no
                                                     * lost wakeup); timed: a held channel is retried, dma_vbl bounds it */
        irq_restore(m);
    }
}

static dc_dma_ticket submit(int e, const void *src, uint32_t dst, size_t len, int kind, unsigned flags, dc_dma_cb cb, void *arg) {
    if (!inited) dc_dma_init();
    run_deferred();
    if (!len || ((uintptr_t)src & 31u) || (e == DC_DMA_PVR && (len & 31u))) { dc_dma_stats.rejected++; return 0; }
    uint64_t t0 = timer_ns_gettime64();
    dc_dma_wback(src, len);
    dc_dma_stats.wback_ns += timer_ns_gettime64() - t0;
    dc_dma_ticket seq = ++eng[e].issued_seq;
    if (!seq) seq = ++eng[e].issued_seq;        /* 0 is reserved */
    const uint8_t *p = (const uint8_t *)src;
    size_t left = len;
    while (left) {
        size_t contig;
        uint32_t pa = dc_dma_phys(p, &contig);
        if (pa == 0xFFFFFFFFu) { dc_dma_stats.rejected++; return 0; }
        size_t n = left < contig ? left : contig;
        n &= ~(size_t)31;                        /* physical pages are >= 1 KiB: n stays > 0 */
        if (n == 0) n = left;
        enqueue(e, pa, dst, (uint32_t)n, kind, n == left, seq, n == left ? cb : NULL, arg,
                n == left && (flags & DC_DMA_FREE_SRC) ? (void *)src : NULL);
        if (e == DC_DMA_AICA || (kind != DC_DMA_TA && kind != DC_DMA_YUV)) dst += (uint32_t)n;   /* TA/YUV: FIFO, fixed address */
        p += n; left -= n;
    }
    dc_dma_stats.reqs[e]++; dc_dma_stats.bytes[e] += (uint32_t)len;
    return seq;
}

dc_dma_ticket dc_dma_pvr(const void *src, uint32_t dst_off, size_t len, int kind, unsigned flags, dc_dma_cb cb, void *arg) {
    if (kind < 0 || kind > 3) { dc_dma_stats.rejected++; return 0; }
    return submit(DC_DMA_PVR, src, kind == DC_DMA_VRAM64 || kind == DC_DMA_VRAM32 ? (dst_off & 0x00FFFFFFu) : 0, len, kind, flags, cb, arg);
}

dc_dma_ticket dc_dma_aica(uint32_t aram_off, const void *src, size_t len, unsigned flags, dc_dma_cb cb, void *arg) {
    if ((aram_off & 31u) || !len) { dc_dma_stats.rejected++; return 0; }
    size_t main = len & ~(size_t)31, tail = len & 31u;
    if (tail)                                   /* PIO tail at submit time (rounded up to 4 bytes, like spu_memload) */
        spu_memload(aram_off + (uint32_t)main, (const uint8_t *)src + main, tail);
    if (main) return submit(DC_DMA_AICA, src, aram_off & 0x1FFFFFu, main, 0, flags, cb, arg);
    /* tail only: complete in order (after everything queued before it) without the DMA */
    engine_t *E = &eng[DC_DMA_AICA];
    dc_dma_wait(DC_DMA_AICA, E->issued_seq);
    dc_dma_ticket seq = ++E->issued_seq;
    if (!seq) seq = ++E->issued_seq;
    E->done_seq = seq;
    if (cb) cb(arg);
    if (flags & DC_DMA_FREE_SRC) free((void *)src);
    dc_dma_stats.reqs[DC_DMA_AICA]++; dc_dma_stats.bytes[DC_DMA_AICA] += (uint32_t)len;
    return seq;
}

int dc_dma_done(int e, dc_dma_ticket t) { return (int32_t)(eng[e].done_seq - t) >= 0; }
dc_dma_ticket dc_dma_last(int e) { return eng[e].issued_seq; }

void dc_dma_wait(int e, dc_dma_ticket t) {
    if (!t || dc_dma_done(e, t)) { run_deferred(); return; }
    uint64_t t0 = timer_ns_gettime64();
    dc_dma_stats.waits++;
    while (!dc_dma_done(e, t)) {
        if (eng[e].stalled) kick(e);
        irq_mask_t m = irq_disable();
        /* also while not busy (held channel: kick failed): a timed wait, never a spin at the caller's priority; the
         * request completes through irq_done, which dma_vbl reaches within DC_DMA_ABORT_MS in every case */
        if (!dc_dma_done(e, t)) genwait_wait((void *)&eng[e], "dc_dma wait", 10);
        irq_restore(m);
    }
    dc_dma_stats.wait_ns += timer_ns_gettime64() - t0;
    run_deferred();
}
void dc_dma_wait_all(void) { for (int e = 0; e < DC_DMA_NENGINES; e++) dc_dma_wait(e, eng[e].issued_seq); }
