/* dc_vmem: software-refilled SH-4 TLB + demand-paged regions. Contract and rules: dc_vmem.h. */
#include "dc_vmem.h"
#include <kos.h>
#include <arch/irq.h>
#include <arch/cache.h>
#include <arch/mmu.h>
#include <arch/timer.h>
#include <string.h>

#define PTEH   (*(volatile uint32_t *)0xFF000000u)
#define PTEL   (*(volatile uint32_t *)0xFF000004u)
#define TEA    (*(volatile uint32_t *)0xFF00000Cu)
#define PTEA   (*(volatile uint32_t *)0xFF000034u)
#define VM_RESUME_TRAP 0xC9
#define NREG   32
#define NFAULT 8
#define NONE   0xFFFFu
enum { K_DIRECT, K_PAGED };

typedef struct {
    uint32_t va, size, pa;
    uint8_t kind, pgsz, prot, cached;
    dc_vm_fill_fn sync_fill, thread_fill;
    void *arg;
    uint16_t *pt;                       /* PAGED: frame index per page, NONE = not resident */
} region_t;
typedef struct { int16_t region; uint8_t ref, busy; uint32_t page; } frame_t;
typedef struct { irq_context_t ctx; uint32_t va; int16_t region; volatile uint8_t used; } fault_t;

static region_t reg[NREG];
static int nreg;
static frame_t *fr;
static uint8_t *pool;
static unsigned nfr, hand;
static fault_t faults[NFAULT] __attribute__((aligned(32)));
static uint32_t pager_fpscr;
static mutex_t pager_mtx = MUTEX_INITIALIZER;
static irq_cb_t prev_r, prev_w;
dc_vm_stats_t dc_vm_stats;
extern void cache_write_ccr(uint32_t clear, uint32_t set);   /* KOS cache.s: CCR write from P2 */

static inline uint32_t pg_bytes(int sz) { return sz == DC_VM_1K ? 1u << 10 : sz == DC_VM_4K ? 4u << 10 : sz == DC_VM_64K ? 64u << 10 : 1u << 20; }

static void ldtlb(uint32_t va_page, uint32_t pa, int sz, int pr, int c) {
    PTEH = (va_page & 0xFFFFFC00u) | (PTEH & 0xFFu);
    PTEL = (pa & 0x1FFFFC00u) | 0x100u | ((uint32_t)(sz & 2) << 6) | ((uint32_t)pr << 5) | ((uint32_t)(sz & 1) << 4)
         | ((uint32_t)c << 3) | 0x4u /* D: no initial-write exception */ | 0x2u /* SH: shared, ASID ignored */;
    PTEA = 0;
    __asm__ volatile("ldtlb\n\tnop" ::: "memory");
}

/* Drop every dynamic translation, keep the wired entries (index >= MMUCR.URB: KOS static maps, SQ): read them,
 * MMUCR.TI (invalidates the whole UTLB + ITLB), write them back. Used on eviction instead of an associative
 * single-entry invalidate because flycast's fast MMU keeps copies of replaced/invalidated entries in a lookup cache
 * that only TI clears (an evicted page would stay reachable there); on hardware both are correct, TI costs a few
 * extra refills of hot DIRECT pages. Memory-mapped TLB arrays and MMUCR must be written from P2. */
static uint32_t wired_a[64], wired_d[64];
static void __attribute__((noinline)) tlb_flush_keep_wired_p2(void) {
    volatile uint32_t *mmucr = (volatile uint32_t *)0xFF000010u;
    uint32_t m = *mmucr, urb = (m >> 18) & 0x3F, i;
    if (!urb) urb = 64;
    for (i = urb; i < 64; i++) { wired_a[i] = *(volatile uint32_t *)(0xF6000000u | (i << 8)); wired_d[i] = *(volatile uint32_t *)(0xF7000000u | (i << 8)); }
    *mmucr = m | 4u;                                     /* TI */
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop" ::: "memory");
    for (i = urb; i < 64; i++) { *(volatile uint32_t *)(0xF7000000u | (i << 8)) = wired_d[i]; *(volatile uint32_t *)(0xF6000000u | (i << 8)) = wired_a[i]; }
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop" ::: "memory");
}
static void tlb_flush_dyn(void) {
    ((void (*)(void))((uintptr_t)tlb_flush_keep_wired_p2 | 0xA0000000u))();
}
void dc_vm_flush(void) {
    int o = irq_disable();
    tlb_flush_dyn();
    irq_restore(o);
}

static region_t *find(uint32_t va) {
    for (int i = 0; i < nreg; i++) if (va - reg[i].va < reg[i].size) return &reg[i];
    return NULL;
}

/* clock replacement; frames being filled by a thread are skipped */
static unsigned pick_victim(void) {
    for (unsigned spins = 0; spins < 4 * nfr; spins++) {
        unsigned i = hand; frame_t *f = &fr[i];
        hand = (hand + 1) % nfr;
        if (f->busy) continue;
        if (f->region < 0) return i;
        if (f->ref) { f->ref = 0; continue; }
        return i;
    }
    return nfr;
}
static void evict(unsigned i) {
    frame_t *f = &fr[i];
    if (f->region < 0) return;
    region_t *r = &reg[f->region];
    r->pt[f->page] = NONE;
    tlb_flush_dyn();
    f->region = -1;
    dc_vm_stats.evictions++;
}
static void frame_publish(unsigned i, region_t *r, uint32_t page) {
    dcache_wback_range((uintptr_t)(pool + i * DC_VM_FRAME), DC_VM_FRAME);
    cache_write_ccr(0, 0x800);                          /* CCR.ICI: invalidate the whole I-cache */
    fr[i].region = (int16_t)(r - reg); fr[i].page = page; fr[i].ref = 1; fr[i].busy = 0;
    r->pt[page] = (uint16_t)i;
}

int (*dc_vm_fatal_hook)(const dc_vm_fatal_t *f, void *irq_ctx);
dc_vm_fatal_t dc_vm_last_fatal;
static char noblock[4][32];
int dc_vm_noblock_thread(const char *label) {
    for (int i = 0; i < 4; i++)
        if (!noblock[i][0] || !strcmp(noblock[i], label)) { strncpy(noblock[i], label, sizeof noblock[i] - 1); return 0; }
    return -1;
}
static int is_noblock(void) {
    kthread_t *t = thd_current;
    if (!t) return 0;
    for (int i = 0; i < 4 && noblock[i][0]; i++) if (!strcmp(t->label, noblock[i])) return 1;
    return 0;
}
int dc_vm_owns(uint32_t va) { return find(va) != NULL; }
/* Physical address of va for DMA engines (they bypass the MMU): DIRECT regions always (the UTLB holds only the
 * recently used part of them, so a UTLB scan is not enough), PAGED pages only while resident. *run = bytes physically
 * contiguous from va (to the region end / frame end). 0xFFFFFFFF = no backing. */
uint32_t dc_vm_phys(uint32_t va, uint32_t *run) {
    region_t *r = find(va);
    if (!r) return 0xFFFFFFFFu;
    if (r->kind == K_DIRECT) {
        if (run) *run = r->size - (va - r->va);
        return (r->pa + (va - r->va)) & 0x1FFFFFFFu;
    }
    uint32_t page = (va - r->va) / DC_VM_FRAME, off = (va - r->va) % DC_VM_FRAME;
    uint16_t i = r->pt[page];
    if (i == NONE) return 0xFFFFFFFFu;
    if (run) *run = DC_VM_FRAME - off;
    return (((uintptr_t)pool + i * DC_VM_FRAME) & 0x1FFFFFFFu) + off;
}
int dc_vm_resident(uint32_t va) {
    region_t *r = find(va);
    return r && r->kind == K_PAGED && r->pt[(va - r->va) / DC_VM_FRAME] != NONE;
}

/* Unserviceable fault: report and stop (or let a test hook repair the context). Returns 1 if the hook repaired it
 * (the caller returns from the exception), never returns otherwise. */
static int fatal_r(int reason, const char *why, uint32_t va, irq_context_t *ctx) {
    dc_vm_stats.fatal++;
    dc_vm_fatal_t *f = &dc_vm_last_fatal;
    f->reason = reason; f->why = why; f->va = va; f->page = va & ~(DC_VM_FRAME - 1);
    f->pc = ctx->pc; f->pr = ctx->pr; f->sr = ctx->sr;
    f->thread = thd_current ? thd_current->label : "?";
    if (dc_vm_fatal_hook && dc_vm_fatal_hook(f, ctx)) return 1;
    dbglog(DBG_DEAD, "dc_vmem: FATAL %s: va %08lx page %08lx pc %08lx pr %08lx sr %08lx thread '%s'\n", why,
           (unsigned long)va, (unsigned long)f->page, (unsigned long)ctx->pc, (unsigned long)ctx->pr,
           (unsigned long)ctx->sr, f->thread);
    dbglog(DBG_DEAD, "dc_vmem: pageins sync %lu thread %lu, evictions %lu, resident reloads %lu\n",
           (unsigned long)dc_vm_stats.pageins_sync, (unsigned long)dc_vm_stats.pageins_thread,
           (unsigned long)dc_vm_stats.evictions, (unsigned long)dc_vm_stats.miss_paged_resident);
    arch_abort();
    return 0;
}
static void fatal(const char *why, uint32_t va, irq_context_t *ctx) { fatal_r(DC_VM_F_FILL, why, va, ctx); }

/* thread context: page-in that may block, then resume the original context through a trap */
static void pager_entry(fault_t *f) {
    region_t *r = &reg[f->region];
    uint32_t page = (f->va - r->va) / DC_VM_FRAME;
    mutex_lock(&pager_mtx);
    if (r->pt[page] == NONE) {
        int o = irq_disable();
        unsigned i = pick_victim();
        if (i < nfr) { evict(i); fr[i].busy = 1; }
        irq_restore(o);
        if (i >= nfr) fatal_r(DC_VM_F_NOFRAME, "no frame for thread fill", f->va, &f->ctx);
        uint64_t t0 = timer_ns_gettime64();
        if (r->thread_fill(pool + i * DC_VM_FRAME, r->va + page * DC_VM_FRAME, DC_VM_FRAME, r->arg))
            fatal("thread fill failed", f->va, &f->ctx);
        dc_vm_stats.thread_fill_ns += timer_ns_gettime64() - t0;
        o = irq_disable();
        frame_publish(i, r, page);
        dc_vm_stats.pageins_thread++;
        irq_restore(o);
    }
    mutex_unlock(&pager_mtx);
    register fault_t *a4 __asm__("r4") = f;
    __asm__ volatile("trapa %1" :: "r"(a4), "i"(VM_RESUME_TRAP) : "memory");
    for (;;) ;
}
static void resume_trap(irq_t code, irq_context_t *ctx, void *data) {
    (void)code; (void)data;
    fault_t *f = (fault_t *)ctx->r[4];
    memcpy(ctx, &f->ctx, sizeof *ctx);                  /* complete original state; retries the faulting access */
    f->used = 0;
}

static void miss(irq_t code, irq_context_t *ctx, void *data) {
    (void)data;
    uint32_t va = TEA;
    region_t *r = find(va);
    if (!r) {                                            /* not ours: previous handler (KOS: unhandled exception) */
        irq_cb_t *p = code == EXC_DTLB_MISS_WRITE ? &prev_w : &prev_r;
        if (p->hdl) { p->hdl(code, ctx, p->data); return; }
        fatal_r(DC_VM_F_OUTSIDE, "TLB miss outside dc_vmem regions", va, ctx);
        return;
    }
    if (r->kind == K_DIRECT) {
        uint32_t m = pg_bytes(r->pgsz) - 1, page = va & ~m;
        ldtlb(page, r->pa + (page - r->va), r->pgsz, r->prot, r->cached);
        dc_vm_stats.miss_direct++;
        return;
    }
    if (code == EXC_DTLB_MISS_WRITE) { fatal_r(DC_VM_F_WRITE, "write to a paged (read-only) region", va, ctx); return; }
    uint32_t page = (va - r->va) / DC_VM_FRAME;
    uint16_t i = r->pt[page];
    if (i != NONE) {
        fr[i].ref = 1;
        ldtlb(r->va + page * DC_VM_FRAME, ((uintptr_t)pool + i * DC_VM_FRAME) & 0x1FFFFFFFu, DC_VM_64K, DC_VM_RO, 1);
        dc_vm_stats.miss_paged_resident++;
        return;
    }
    /* a page-in is needed: may this context block? */
    int blk = ctx->sr & 0x10000000u ? DC_VM_F_BL : ctx->sr & 0xF0u ? DC_VM_F_MASKED : is_noblock() ? DC_VM_F_NOBLOCK : 0;
    if (r->thread_fill && !blk) {                        /* redirect the thread to the pager */
        fault_t *f = NULL;
        for (int k = 0; k < NFAULT; k++) if (!faults[k].used) { f = &faults[k]; break; }
        if (!f) { fatal_r(DC_VM_F_NFAULT, "too many concurrent page faults", va, ctx); return; }
        memcpy(&f->ctx, ctx, sizeof *ctx);
        f->va = va; f->region = (int16_t)(r - reg); f->used = 1;
        ctx->pc = (uint32_t)(uintptr_t)pager_entry;
        ctx->r[4] = (uint32_t)(uintptr_t)f;
        ctx->pr = 0;
        ctx->r[15] = (ctx->r[15] - 32) & ~7u;
        ctx->fpscr = pager_fpscr;
        return;
    }
    if (!r->sync_fill) {
        fatal_r(blk, blk == DC_VM_F_BL ? "paged fault with SR.BL set" : blk == DC_VM_F_MASKED
                ? "paged fault with interrupts masked (SR.IMASK), no sync fill" : "paged fault on a no-block thread (disc reader), no sync fill", va, ctx);
        return;
    }
    unsigned v = pick_victim();
    if (v >= nfr) { fatal_r(DC_VM_F_NOFRAME, "no frame", va, ctx); return; }
    evict(v);
    uint64_t t0 = timer_ns_gettime64();
    if (r->sync_fill(pool + v * DC_VM_FRAME, r->va + page * DC_VM_FRAME, DC_VM_FRAME, r->arg)) { fatal("sync fill failed", va, ctx); return; }
    dc_vm_stats.sync_fill_ns += timer_ns_gettime64() - t0;
    frame_publish(v, r, page);
    dc_vm_stats.pageins_sync++;
    ldtlb(r->va + page * DC_VM_FRAME, ((uintptr_t)pool + v * DC_VM_FRAME) & 0x1FFFFFFFu, DC_VM_64K, DC_VM_RO, 1);
}

int dc_vm_init(void *frame_pool, unsigned nframes) {
    static frame_t frames[256];
    static int inited;
    if (((uintptr_t)frame_pool & (DC_VM_FRAME - 1)) || nframes > 256 || (nframes && !frame_pool)) return -1;
    if (inited) {                                        /* later call (e.g. dc_cold after dc_psmem): set the pool only */
        for (unsigned i = 0; i < nfr; i++) if (fr[i].region >= 0) return -1;
        pool = frame_pool; nfr = nframes; hand = 0;
        for (unsigned i = 0; i < nframes; i++) { fr[i].region = -1; fr[i].busy = 0; fr[i].ref = 0; }
        return 0;
    }
    inited = 1;
    if (!(*(volatile uint32_t *)0xFF000010u & 1u))      /* MMUCR.AT off: P0 would hit physical memory untranslated */
        mmu_init_basic();                                /* MMU on, SQ entries wired (62-63); once only (resets KOS static map count) */
    pool = frame_pool; nfr = nframes; fr = frames; hand = 0;
    for (unsigned i = 0; i < nframes; i++) { fr[i].region = -1; fr[i].busy = 0; fr[i].ref = 0; }
    pager_fpscr = __builtin_sh_get_fpscr();
    int o = irq_disable();
    prev_r = irq_get_handler(EXC_ITLB_MISS);            /* 0x040: ITLB miss and DTLB read miss */
    prev_w = irq_get_handler(EXC_DTLB_MISS_WRITE);
    irq_set_handler(EXC_ITLB_MISS, miss, NULL);
    irq_set_handler(EXC_DTLB_MISS_WRITE, miss, NULL);
    irq_set_handler(IRQ_TRAP_CODE(VM_RESUME_TRAP), resume_trap, NULL);
    irq_restore(o);
    return 0;
}

int dc_vm_add_direct(uint32_t va, uint32_t phys, uint32_t size, int pgsz, int prot, int cached) {
    uint32_t m = pg_bytes(pgsz) - 1;
    if (nreg >= NREG || (va & m) || (phys & m) || (size & m)) return -1;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->pa = phys & 0x1FFFFFFFu; r->kind = K_DIRECT; r->pgsz = (uint8_t)pgsz;
    r->prot = (uint8_t)prot; r->cached = (uint8_t)(cached != 0);
    nreg++;
    return 0;
}

int dc_vm_add_paged(uint32_t va, uint32_t size, dc_vm_fill_fn sync_fill, dc_vm_fill_fn thread_fill, void *arg) {
    if (nreg >= NREG || (va & (DC_VM_FRAME - 1)) || !size || (!sync_fill && !thread_fill)) return -1;
    uint32_t np = (size + DC_VM_FRAME - 1) / DC_VM_FRAME;
    uint16_t *pt = malloc(np * sizeof *pt);
    if (!pt) return -1;
    for (uint32_t i = 0; i < np; i++) pt[i] = NONE;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = np * DC_VM_FRAME; r->kind = K_PAGED; r->pgsz = DC_VM_64K; r->prot = DC_VM_RO; r->cached = 1;
    r->sync_fill = sync_fill; r->thread_fill = thread_fill; r->arg = arg; r->pt = pt;
    nreg++;
    return 0;
}
