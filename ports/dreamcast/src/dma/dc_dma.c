/* Dreamcast transfer primitives: see dc_dma.h (API, synchronisation rules) and docs/DMA.md (measurements). */
#include "platform/dc_crumb.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <kos.h>
#include <arch/timer.h>
#include <arch/cache.h>
#include <arch/dmac.h>
#include <kos/genwait.h>
#include <dc/pvr.h>
#include <dc/sq.h>
#include <dc/fifo.h>
#include <dc/spu.h>
#include <dc/g2bus.h>
#include <stdio.h>
#include "dc_dma.h"
#include "../platform/dc_hwwatch.h"
#include "../pvr/dc_stats.h"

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
/* game build: the out-of-line purge in dc_ps2k_sys.c. Weak, so
 * the standalone tests (tests/dma) link without it and write back / purge the range line by line instead (same result). */
extern void dc_dcache_purge_all(void) __attribute__((weak));
/* Large ranges: the whole-cache PURGE (0 into every entry of the address array, not
 * associative: every dirty line is written back), never KOS dcache_wback_all(). That one rewrites each OC address-array entry with A=1 (0xF4000008):
 * an associative write, whose tag operand the SH-4 translates through the UTLB when MMUCR.AT=1 (SH7750 hardware
 * manual, 4.6 "Memory-Mapped Cache", OC address array associative write). The tag is a physical address (0x0Cxxxxxx);
 * as a P0 virtual address it is unmapped here (dc_psmem/dc_vmem map the PS2 space), nothing matches and NO line is
 * written back: the DMA engine read stale RAM for up to 16 KiB of the range (TA lists, textures, sound RAM uploads
 * >= DC_DMA_WBACK_ALL_MIN). Flycast models no operand cache, so only the console showed it. */
/* every line of [p, p + n): eight per turn, `ocbwb` + `add` go as a pair (was 5 cycles a line, 12,800 lines an update in Dragon Road) */
#define DC_LINES(OP, p, n) do {                                                                                        \
        uintptr_t a_ = (uintptr_t)(p) & ~31u; size_t k_ = ((uintptr_t)(p) + (n) - a_ + 31) >> 5;                       \
        for (; k_ >= 8; k_ -= 8)                                                                                       \
            __asm__ __volatile__(OP " @%0\n\tadd #32,%0\n\t" OP " @%0\n\tadd #32,%0\n\t" OP " @%0\n\tadd #32,%0\n\t" OP " @%0\n\tadd #32,%0\n\t" \
                                 OP " @%0\n\tadd #32,%0\n\t" OP " @%0\n\tadd #32,%0\n\t" OP " @%0\n\tadd #32,%0\n\t" OP " @%0\n\tadd #32,%0" : "+r"(a_) : : "memory"); \
        for (; k_; k_--, a_ += 32) __asm__ __volatile__(OP " @%0" : : "r"(a_) : "memory");                             \
    } while (0)
void dc_dma_wback(const void *p, size_t n) {
    if (!n) return;
    if (n >= DC_DMA_WBACK_ALL_MIN && dc_dcache_purge_all) { dc_dcache_purge_all(); return; }
    DC_LINES("ocbwb", p, n);
}
void dc_dma_purge(const void *p, size_t n) {
    if (!n) return;
    if (n >= DC_DMA_PURGE_ALL_MIN && dc_dcache_purge_all) { dc_dcache_purge_all(); return; }
    DC_LINES("ocbp", p, n);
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
    uint32_t waiters;                       /* threads asleep on it; changed and read with interrupts off */
} engine_t;
static engine_t eng[DC_DMA_NENGINES];
#ifndef DC_NOSTATS
/* Flycast ends a PVR DMA in its start write: no wait for one shows there. The model gives each 5 ns a byte (200 MB/s) on a clock
 * that every modelled wait moves on; on a console, where the real wait has passed when this is asked, it adds next to nothing. */
static uint64_t model_end, model_off, model_t[64];
static void model_wait(dc_dma_ticket t) {
    if (!t || eng[DC_DMA_PVR].issued_seq - t >= 64u) return;
    const uint64_t now = timer_ns_gettime64() + model_off, e = model_t[t & 63];
    if (e > now) { model_off += e - now; dc_dma_stats.model_us += (uint32_t)(e - now) / 1000u; }
}
#endif
/* The TA's error events: input FIFO overflow (data lost), illegal parameter (a strip without its end). Counted, nothing else. KOS reads and
 * clears all of SB_ISTERR at every Holly interrupt and calls the handler of each bit it finds; the events themselves are not enabled, so
 * they cause no interrupt: a count is an interrupt that found the bit. */
static void ta_err(uint32_t code, void *data) {
    (void)data;
    dc_dma_stats.ta_err[code == ASIC_EVT_PVR_TA_INPUT_ERR]++; dc_perf_vf[DCV_DMA]++;
}
static void *volatile freeq[QN];
static volatile uint32_t free_head, free_tail;
static int inited;

static void engine_start(int e);
static void irq_done(void *data) {                    /* interrupt context, or c2d_poll: interrupts off, nobody waits */
    int e = (int)(uintptr_t)data;
    engine_t *E = &eng[e];
    req_t *r = &E->q[E->head % QN];
    DC_CRUMB(CR_DMAIRQ, (uint32_t)e << 28 | (E->head & 0xFFFFFFF), r->src_pa);
    if (e == DC_DMA_PVR) {   /* did the DMAC send this request, all of it? */
        /* Flycast never moves SAR2, the console's DMAC does: "still at the start" counts as wrong from the first DMA that
         * moved it, those before included. */
        static uint8_t moves;
        const uint32_t sar = *(volatile uint32_t *)0xFFA00020u & 0x1FFFFFFFu, tcr = *(volatile uint32_t *)0xFFA00028u;
        if (!tcr && sar == r->src_pa + r->len) {
            if (!moves) { moves = 1; dc_dma_stats.end_bad += dc_dma_stats.end_start; dc_perf_vf[DCV_DMA] += dc_dma_stats.end_start; }
        } else if (!tcr && sar == r->src_pa && !moves) dc_dma_stats.end_start++;
        else {
            dc_dma_stats.end_bad++; dc_perf_vf[DCV_DMA]++;   /* (no printf in the interrupt: ta_texchk.h prints it) */
            dc_dma_stats.end_sar = sar - r->src_pa; dc_dma_stats.end_tcr = tcr; dc_dma_stats.end_len = r->len;
            /* Units left: the channel is still on (CHCR2 DE 1, TE 0), and KOS's next dma_transfer would wait for its end, for ever: in this
             * interrupt with interrupts off, in a thread asleep. */
            if (tcr) dma_transfer_abort(DMA_CHANNEL_2);
        }
    }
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
    if (E->waiters && genwait_wake_cnt((void *)E, 1 << 20, 0) > 0 && irq_inside_int()) thd_schedule(true);
}

static const pvr_dma_type_t pvr_kind[4] = { PVR_DMA_TA, PVR_DMA_VRAM64, PVR_DMA_VRAM32, PVR_DMA_YUV };

/* Channel 2 is started here and its end taken here, without KOS's pvr_dma_transfer -> dma_transfer (a handler installed anew for
 * every transfer, for a DMAC interrupt that is off; checks that submit has made) and pvr_dma_irq_hnd (irq_done looks at the
 * channel itself). The same registers with the same values in the same order. KOS's own path stays for
 * a channel found still on. Nobody else starts a PVR DMA. */
#define CH2_SAR  (*(volatile uint32_t *)0xFFA00020u)
#define CH2_DAR  (*(volatile uint32_t *)0xFFA00024u)
#define CH2_TCR  (*(volatile uint32_t *)0xFFA00028u)
#define CH2_CHCR (*(volatile uint32_t *)0xFFA0002Cu)     /* TE bit 1, DE bit 0 */
#define C2DSTAT  (*(volatile uint32_t *)0xA05F6800u)
#define C2DLEN   (*(volatile uint32_t *)0xA05F6804u)
#define C2DST    (*(volatile uint32_t *)0xA05F6808u)
#define CH2_START 0x12C1u   /* 32 bytes a unit, burst, source counts up, external request memory -> device, no interrupt, DE */
static asic_evt_handler_entry_t kos_c2d;
static volatile int own_c2d;                             /* the running transfer: 1 started here, 2 by KOS for us, 0 none */
static void c2d_irq(uint32_t code, void *data) {
    (void)data;
    const int k = own_c2d;
    if (k == 1) {
        /* An end is one only when C2DST has fallen. Still set after some reads (a few us): the event was not this transfer's (one reported
         * twice, the next request running already). Taken for an end it stopped the channel in the middle, with C2DST left on: no start ever after. */
        int i = 16;
        while (C2DST && --i) ;
        if (!i) { dc_dma_stats.end_early++; dc_perf_vf[DCV_DMA]++; return; }
    }
    own_c2d = 0;
    if (k == 1) irq_done((void *)DC_DMA_PVR);
    else if (k) kos_c2d.hdl(code, kos_c2d.data);         /* (an end without a start is dropped: KOS would read a configuration it never got) */
}
/* The end of a transfer interrupts only if somebody needs it at once: another request waits behind it, a thread sleeps, or it has a callback (an interrupt costs about 6 us; 30 to 48 requests
 * an update). Else the event is masked and stays in SB_ISTNRM, which shows it masked or not, until
 *  - whoever next asks for the queue (enqueue, done, busy, wait) finds it: c2d_poll; or
 *  - any other Holly interrupt (a vblank at the latest) finds it: both dispatchers read the status, not the mask, and call c2d_irq.
 * The interrupt line is the level of status AND mask: unmasked after the end came, it interrupts at once. So the order "request queued or waiter counted, then
 * unmask" (c2d_mask, interrupts off) loses no end; if it did, every sleep ends after 10 ms and polls. */
#define C2D_EVT (1u << ASIC_EVT_PVR_DMA)
#define ISTNRM  (*(volatile uint32_t *)0xA05F6900u)
static uint8_t c2d_unmasked = 1;                         /* (pvr_init enabled it) */
static void c2d_mask(void) {                             /* interrupts off */
    const engine_t *const E = &eng[DC_DMA_PVR];
    const uint8_t on = E->tail - E->head > 1u || E->waiters || own_c2d != 1 || E->q[E->head % QN].cb;
    if (on == c2d_unmasked) return;
    c2d_unmasked = on;
    if (on) asic_evt_enable(ASIC_EVT_PVR_DMA, ASIC_IRQ_DEFAULT); else asic_evt_disable(ASIC_EVT_PVR_DMA, ASIC_IRQ_DEFAULT);
}
/* Interrupts off: an end that came and was not taken yet. With a waiter or a callback it is left to the interrupt (unmasked then), which also
 * switches to the thread it wakes. */
static void c2d_poll(void) {
    const engine_t *const E = &eng[DC_DMA_PVR];
    if (!E->busy || E->waiters || own_c2d != 1 || E->q[E->head % QN].cb || !(ISTNRM & C2D_EVT) || C2DST) return;
    ISTNRM = C2D_EVT;
    c2d_irq(ASIC_EVT_PVR_DMA, NULL);
}
/* In the loops of a wait: also an end whose event is gone (not in SB_ISTNRM, no interrupt). Channel off for 5 ms and the request not taken: it is over.
 * irq_done sees by the registers whether all of it was sent. */
static void c2d_wait(void) {                             /* interrupts off */
    static uint32_t head; static uint64_t since;
    const engine_t *const E = &eng[DC_DMA_PVR];
    c2d_poll();
    if (!E->busy || own_c2d != 1 || C2DST) { since = 0; return; }
    const uint64_t now = timer_us_gettime64();
    if (!since || head != E->head) { head = E->head; since = now; return; }
    if (now - since < 5000u) return;
    since = 0;
    dc_dma_stats.end_lost++; dc_perf_vf[DCV_DMA]++;
    ISTNRM = C2D_EVT;
    c2d_irq(ASIC_EVT_PVR_DMA, NULL);
}
static void poll_end(int e) {
    if (e != DC_DMA_PVR || !eng[DC_DMA_PVR].busy) return;
    const irq_mask_t m = irq_disable();
    c2d_poll();
    irq_restore(m);
}
/* asleep until a request of e ends, 10 ms at most; interrupts off, the condition tested */
static void engine_sleep(int e, const char *why) {
    eng[e].waiters++;
    if (e == DC_DMA_PVR) c2d_mask();
    genwait_wait((void *)&eng[e], why, 10);
    eng[e].waiters--;
}
static int c2d_start(const req_t *r) {
    static const uint32_t base[4] = { 0x10000000u, 0x11000000u, 0x13000000u, 0x10800000u };   /* pvr_kind, KOS pvr_dest_addr */
    if (C2DST) return -1;                                /* somebody's DMA runs */
    if ((CH2_CHCR & 3u) == 1u) {
        own_c2d = 2;
        if (!pvr_dma_transfer((const void *)(uintptr_t)(0xA0000000u | r->src_pa), r->dst, r->len, pvr_kind[r->kind], false, irq_done, (void *)DC_DMA_PVR)) return 0;
        own_c2d = 0;
        return -1;
    }
    CH2_CHCR = 0;
    CH2_SAR = r->src_pa; CH2_DAR = 0; CH2_TCR = r->len >> 5;
    CH2_CHCR = CH2_START;
    own_c2d = 1;
    C2DSTAT = base[r->kind] | (r->dst & 0xFFFFFFu); C2DLEN = r->len; C2DST = 1;
    return 0;
}

/* Starts the head request (IRQs disabled by the caller or in IRQ context). The source is passed as its P2 alias:
 * KOS dma_map_src()/g2 masking then do no cache work (done at submit on the caller's own pointer) and yield the
 * physical address. */
static void engine_start(int e) {
    engine_t *E = &eng[e];
    req_t *r = &E->q[E->head % QN];
    int rc;
    DC_CRUMB(e == DC_DMA_PVR ? CR_PVRDMA : CR_AICADMA, r->src_pa | (uint32_t)r->kind << 29, r->dst ^ r->len << 20);
    if (e == DC_DMA_PVR)
        rc = c2d_start(r);
    else
        rc = spu_dma_transfer((void *)(uintptr_t)(0xA0000000u | r->src_pa), r->dst, r->len, 0, irq_done, (void *)(uintptr_t)e);
    if (rc == 0) { E->busy = 1; E->stalled = 0; if (e == DC_DMA_PVR) c2d_mask(); }
    else { E->stalled = 1; dc_dma_stats.start_fail++; }   /* channel held by a foreign user: retried from thread context */
}

/* Hang report line (dc_hwwatch.c): per engine busy, queued, stalled; read only. */
int dc_dma_diag(char *b, int n) {
    int o = 0;
    for (int e = 0; e < DC_DMA_NENGINES && o < n; e++) {
        engine_t *E = &eng[e];
        o += snprintf(b + o, (size_t)(n - o), "%sdma%c b%d q%lu s%d", e ? " " : "", e ? 'A' : 'P', E->busy,
                      (unsigned long)(E->tail - E->head), E->stalled);
    }
    const dc_dma_stats_t *const s = &dc_dma_stats;
    if (o < n) o += snprintf(b + o, (size_t)(n - o), " %s%lx", C2DST ? "run" : ISTNRM & C2D_EVT ? "end" : "-", (unsigned long)eng[DC_DMA_PVR].waiters);
    if (o < n && (s->end_early || s->end_lost || s->start_fail)) o += snprintf(b + o, (size_t)(n - o), " d%lu l%lu f%lu", (unsigned long)s->end_early, (unsigned long)s->end_lost, (unsigned long)s->start_fail);
    if (o < n && (s->end_bad || s->ta_err[0] || s->ta_err[1])) o += snprintf(b + o, (size_t)(n - o), " e%lu:%lx/%lx o%lu i%lu", (unsigned long)s->end_bad,
                      (unsigned long)s->end_sar, (unsigned long)s->end_tcr, (unsigned long)s->ta_err[0], (unsigned long)s->ta_err[1]);
    return o;
}

static __attribute__((noinline)) void run_deferred_(void) {
    while (free_head != free_tail) {
        void *p;
        irq_mask_t m = irq_disable();
        p = freeq[free_head % QN]; free_head++;
        irq_restore(m);
        free(p);
    }
}
static inline void run_deferred(void) { if (free_head != free_tail) run_deferred_(); }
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
    asic_evt_set_handler(ASIC_EVT_PVR_TA_INPUT_OVERFLOW, ta_err, NULL); asic_evt_set_handler(ASIC_EVT_PVR_TA_INPUT_ERR, ta_err, NULL);
    if (!kos_c2d.hdl) kos_c2d = asic_evt_set_handler(ASIC_EVT_PVR_DMA, c2d_irq, NULL);
    inited = 1;
    DC_HW_NAME(&eng[DC_DMA_PVR], "dmaP"); DC_HW_NAME(&eng[DC_DMA_AICA], "dmaA");
    return 0;
}

static dc_dma_ticket next_seq(engine_t *E) { if (!++E->issued_seq) ++E->issued_seq; return E->issued_seq; }   /* IRQs off; 0 is reserved */
/* Who set the store queues last, and to the TA / texture port? Written with KOS's store queue mutex held. */
static kthread_t *volatile sq_thd;
static volatile uint8_t sq_port;
/* The request's ticket (last chunk; else 0), drawn with its place in the queue: two threads use the sound engine (stream worker, bank loads), and with
 * tickets drawn before, one overtaken on the way here was "done" before its data was sent, and done_seq went back. */
static dc_dma_ticket enqueue(int e, uint32_t src_pa, uint32_t dst, uint32_t len, int kind, int last,
                   dc_dma_cb cb, void *arg, void *to_free) {
    engine_t *E = &eng[e];
    int held = 0;
    for (;;) {                                  /* queue full: wait for the running request */
        irq_mask_t m = irq_disable();
        if (e == DC_DMA_PVR && sq_port && sq_thd != thd_get_current() && !held) {
            /* another thread set the store queues to the TA / texture port and may be in its burst: the mutex is free once it
             * is not. Held until the request is queued: the next burst then waits for it (dc_dma_sq). */
            irq_restore(m);
            sq_lock((void *)0x0C000000u);       /* (RAM; nothing is written) */
            held = 1; dc_dma_stats.sq4_hold++;
            continue;
        }
        if (e == DC_DMA_PVR) c2d_wait();
        if (E->tail - E->head < QN) {
            req_t *r = &E->q[E->tail % QN];
            const dc_dma_ticket seq = last ? next_seq(E) : 0;
            r->src_pa = src_pa; r->dst = dst; r->len = len; r->kind = (uint8_t)kind; r->last = (uint8_t)last;
            r->seq = seq; r->cb = cb; r->arg = arg; r->to_free = to_free;
            E->tail++;
            if (!E->busy) engine_start(e);
            else if (e == DC_DMA_PVR) c2d_mask();
            irq_restore(m);
            if (held) sq_unlock();
            dc_dma_stats.chunks[e]++;
            return seq;
        }
        if (E->stalled) { irq_restore(m); kick(e); continue; }
        engine_sleep(e, "dc_dma queue");   /* woken by irq_done (IRQs off: no lost wakeup) */
        irq_restore(m);
    }
}

int dc_dma_busy(int e) { poll_end(e); return eng[e].head != eng[e].tail; }
int dc_dma_ta_busy(void) {
    const engine_t *E = &eng[DC_DMA_PVR];
    int r = 0;
    const irq_mask_t m = irq_disable();
    c2d_poll();
    for (uint32_t i = E->head; i != E->tail; i++) r |= E->q[i % QN].kind == DC_DMA_TA;
    irq_restore(m);
    return r;
}
/* perf line (dc_hud.c); k: cause of a wait for the PVR engine, the request it began with */
static int wait_kind(const engine_t *E) { const uint8_t k = E->q[E->head % QN].kind; return k == DC_DMA_TA ? DCW_TA : DCW_UPL; }
static void wait_add(int e, int k, uint64_t ns) {
    const uint32_t us = ns >> 32 ? 0xFFFFFFFFu / 1000u : (uint32_t)ns / 1000u;
    if (e == DC_DMA_PVR) dc_perf_pvr(k, us); else dc_perf_add(DCP_AICA, us);
}
static void engine_idle(int e) {                /* thread context: until nothing is queued or running */
    engine_t *E = &eng[e];
    if (!dc_dma_busy(e)) return;
    const int k = wait_kind(E);
    uint64_t t0 = timer_ns_gettime64();
    while (E->head != E->tail) {
        if (E->stalled) kick(e);
        irq_mask_t m = irq_disable();
        if (e == DC_DMA_PVR) c2d_wait();
        if (E->head != E->tail && E->busy) engine_sleep(e, "dc_dma idle");   /* every request wakes E (irq_done) */
        irq_restore(m);
    }
    wait_add(e, k, timer_ns_gettime64() - t0);
}
/* The TA / texture port's FIFO: SB_TFREM (free 32-byte entries; 8 = empty) and the SH-4 side's write buffer (FIFO_SH4). A
 * DMA's end interrupt says the last bytes left the DMAC, not that they left the FIFO. Bounded, and given up after 8 such
 * waits: a register that reads otherwise than documented must neither stop nor slow the game. */
#define TA_FREE (*(volatile uint32_t const *)0xA05F6880u & 15u)
void dc_dma_fifo(void) {
    if ((TA_FREE >= 8u && !(FIFO_STATUS & FIFO_SH4)) || dc_dma_stats.sq4_fifo_stuck >= 8u) return;
    dc_dma_stats.sq4_fifo++; dc_perf_fifo++;
    const uint64_t t0 = timer_ns_gettime64();
    while (TA_FREE < 8u || (FIFO_STATUS & FIFO_SH4)) if (timer_ns_gettime64() - t0 > 1000000u) { dc_dma_stats.sq4_fifo_stuck++; break; }
}
void dc_dma_sq(uint32_t pa) {
    const int port = (pa & 0x1C000000u) == 0x10000000u;
    if (!irq_inside_int()) { sq_port = (uint8_t)port; sq_thd = thd_get_current(); }   /* before the look at the queue */
    if (!port) return;
    DC_STAT(dc_dma_stats.sq4++);
    if (dc_dma_busy(DC_DMA_PVR) && !irq_inside_int()) { dc_dma_stats.sq4_wait++; engine_idle(DC_DMA_PVR); }
    DC_STAT(if (!irq_inside_int()) model_wait(eng[DC_DMA_PVR].issued_seq));
    dc_dma_fifo();
}

static dc_dma_ticket submit(int e, const void *src, uint32_t dst, size_t len, int kind, unsigned flags, dc_dma_cb cb, void *arg) {
    if (!inited) dc_dma_init();
    run_deferred();
    if (!len || ((uintptr_t)src & 31u) || (e == DC_DMA_PVR && (len & 31u))) { dc_dma_stats.rejected++; return 0; }
    DC_STAT(uint64_t t0 = timer_ns_gettime64());
    for (size_t o = 0, c; o < len; o += c) if (dc_dma_phys((const uint8_t *)src + o, &c) == 0xFFFFFFFFu || !c) break;   /* pinned first: a page
                                                 * that left and came back after the write-back would have dirty lines again */
    if (!(flags & DC_DMA_CLEAN)) dc_dma_wback(src, len);
    DC_STAT(dc_dma_stats.wback_ns += timer_ns_gettime64() - t0);
    dc_dma_ticket seq = 0;
    const uint8_t *p = (const uint8_t *)src;
    size_t left = len;
    while (left) {
        size_t contig;
        uint32_t pa = dc_dma_phys(p, &contig);
        if (pa == 0xFFFFFFFFu) {                 /* refused half way: what is queued ends first (the caller copies the whole range
                                                  * itself now); no ticket was drawn */
            engine_idle(e);
            dc_dma_stats.rejected++;
            return 0;
        }
        size_t n = left < contig ? left : contig;
        n &= ~(size_t)31;                        /* physical pages are >= 1 KiB: n stays > 0 */
        if (n == 0) n = left;
        seq = enqueue(e, pa, dst, (uint32_t)n, kind, n == left, n == left ? cb : NULL, arg,
                n == left && (flags & DC_DMA_FREE_SRC) ? (void *)src : NULL);
        if (e == DC_DMA_AICA || (kind != DC_DMA_TA && kind != DC_DMA_YUV)) dst += (uint32_t)n;   /* TA/YUV: FIFO, fixed address */
        p += n; left -= n;
    }
    dc_dma_stats.reqs[e]++; dc_dma_stats.bytes[e] += (uint32_t)len;
#ifndef DC_NOSTATS
    if (e == DC_DMA_PVR) { const uint64_t now = timer_ns_gettime64() + model_off; model_end = (model_end > now ? model_end : now) + len * 5ull; model_t[seq & 63] = model_end; }
#endif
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
    irq_mask_t m;
    for (;;) { engine_idle(DC_DMA_AICA); m = irq_disable(); if (E->head == E->tail) break; irq_restore(m); }
    const dc_dma_ticket seq = E->done_seq = next_seq(E);
    irq_restore(m);
    if (cb) cb(arg);
    if (flags & DC_DMA_FREE_SRC) free((void *)src);
    dc_dma_stats.reqs[DC_DMA_AICA]++; dc_dma_stats.bytes[DC_DMA_AICA] += (uint32_t)len;
    return seq;
}

static inline int seq_done(int e, dc_dma_ticket t) { return (int32_t)(eng[e].done_seq - t) >= 0; }
int dc_dma_done(int e, dc_dma_ticket t) { if (seq_done(e, t)) return 1; poll_end(e); return seq_done(e, t); }
dc_dma_ticket dc_dma_last(int e) { return eng[e].issued_seq; }

void dc_dma_wait(int e, dc_dma_ticket t) {
    if (!t || dc_dma_done(e, t)) { DC_STAT(if (e == DC_DMA_PVR) model_wait(t)); run_deferred(); return; }
    const int k = wait_kind(&eng[e]);
    uint64_t t0 = timer_ns_gettime64();
    dc_dma_stats.waits++;
    while (!dc_dma_done(e, t)) {
        if (eng[e].stalled) kick(e);
        irq_mask_t m = irq_disable();
        if (e == DC_DMA_PVR) c2d_wait();
        if (!seq_done(e, t) && eng[e].busy) engine_sleep(e, "dc_dma wait");
        irq_restore(m);
    }
    {   uint64_t w = timer_ns_gettime64() - t0;
        dc_dma_stats.wait_ns += w;
        wait_add(e, k, w);
    }
    DC_STAT(if (e == DC_DMA_PVR) model_wait(t));
    run_deferred();
}
void dc_dma_wait_all(void) { for (int e = 0; e < DC_DMA_NENGINES; e++) dc_dma_wait(e, eng[e].issued_seq); }
