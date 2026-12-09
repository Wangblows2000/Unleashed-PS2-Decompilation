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
enum { K_DIRECT, K_PAGED, K_ANON };

typedef struct {
    uint32_t va, size, pa;
    uint8_t kind, pgsz, prot, cached, ashift;   /* ANON: page = 1 << ashift bytes (16, or 12 for 4 KiB regions) */
    dc_vm_fill_fn sync_fill, thread_fill;
    void *arg;
    uint16_t *pt;                       /* PAGED: frame index per page, NONE = not resident */
    uint32_t *apt;                      /* ANON: physical address per page, 0 = not backed (shared by aliases) */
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
static region_t *last_hit;
static uint8_t *apool;                  /* ANON pool (P1), frames of agrain bytes, handed out in touch order */
static uint32_t abytes, aused, agrain;
#define NSUB 128                        /* 64 KiB pool frames split into 4 KiB pages for 4 KiB ANON regions (8 MiB) */
static struct { uint32_t f; uint16_t used; } sub[NSUB];
static int nsub;
/* Carve zone: platform blocks taken from the top of the pool part that ANON has not reached (dc_vm_anon_carve; the
 * overlay loader's SH-4 images). The zone is [apool + abytes, apool + atop), a list of blocks in address order;
 * ANON frames come from the bump pointer below abytes, so the two never overlap and share the pool. */
#define NCARVE 16
static struct { uint32_t off, size; uint8_t used; } cv[NCARVE];   /* cv[0] lowest; offsets from apool */
static int ncv;
static uint32_t atop, carved;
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
    region_t *l = last_hit;
    if (l && va - l->va < l->size) return l;
    for (int i = 0; i < nreg; i++) if (va - reg[i].va < reg[i].size) { last_hit = &reg[i]; return &reg[i]; }
    return NULL;
}

/* ---- ANON ---- */
/* zero a frame from P1 without reading memory: movca.l allocates each 32-byte line, then ocbwb writes it back (clean,
 * still cached: the faulting CPU access hits) or, for DMA (purge), ocbp writes it back and drops it (no stale zero
 * line in front of what the engine stores). The fill runs in the miss exception, so it touches only P1. */
static void zero_lines(uint32_t p1, uint32_t bytes, int purge) {
    for (uint32_t a = p1, e = p1 + bytes; a < e; a += 32) {
        register uint32_t z __asm__("r0") = 0;
        __asm__ volatile("movca.l r0,@%0" :: "r"(a), "r"(z) : "memory");
        volatile uint32_t *w = (volatile uint32_t *)a;
        w[1] = 0; w[2] = 0; w[3] = 0; w[4] = 0; w[5] = 0; w[6] = 0; w[7] = 0;
        if (purge) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
        else __asm__ volatile("ocbwb @%0" :: "r"(a) : "memory");
    }
}
/* back the page (and, grain 1 MiB, its whole group) holding off = va - r->va; IRQs off or exception context.
 * Returns the physical address of the 64 KiB page, 0 when the pool is exhausted. */
static uint32_t anon_back(region_t *r, uint32_t off, int purge) {
    uint32_t page = off >> r->ashift;
    if (r->apt[page]) return r->apt[page];
    uint64_t t0 = timer_ns_gettime64();
    if (r->ashift == 12) {   /* 4 KiB page: a slot of the same cache colour (PA bits 13:12 = VA bits 13:12, the 16 KiB
                              * operand cache index), so the P1 zero fill and the P0 view share cache lines */
        uint32_t c = ((r->va + off) >> 12) & 3, f = 0;
        for (int i = 0; i < nsub && !f; i++)
            for (uint32_t k = c; k < 16; k += 4) if (!(sub[i].used & (1u << k))) { sub[i].used |= 1u << k; f = sub[i].f + (k << 12); break; }
        if (!f) {
            if (nsub >= NSUB || aused + DC_VM_FRAME > abytes) return 0;
            sub[nsub].f = (uint32_t)(uintptr_t)apool + aused; sub[nsub].used = 1u << c; f = sub[nsub].f + (c << 12); nsub++;
            aused += DC_VM_FRAME;
            dc_vm_stats.anon_frames_used = aused >> 16;
        }
        zero_lines(f, 4096, purge);
        r->apt[page] = f & 0x1FFFFFFFu;
        dc_vm_stats.anon_4k_pages++;
        dc_vm_stats.anon_zero_ns += timer_ns_gettime64() - t0;
        return r->apt[page];
    }
    if (aused + agrain > abytes) return 0;
    uint32_t f = (uint32_t)(uintptr_t)apool + aused;
    aused += agrain;
    zero_lines(f, agrain, purge);
    uint32_t first = agrain == DC_VM_FRAME ? page : (off & ~0xFFFFFu) >> 16, n = agrain >> 16, np = r->size >> 16;
    for (uint32_t k = 0; k < n; k++)                     /* grain 1 MiB: the group's pages inside the region */
        if (first + k < np) { r->apt[first + k] = (f & 0x1FFFFFFFu) + k * DC_VM_FRAME; dc_vm_stats.anon_pages++; }
    dc_vm_stats.anon_frames_used = aused >> 16;
    dc_vm_stats.anon_zero_ns += timer_ns_gettime64() - t0;
    return r->apt[page];
}
/* TLB entry for a backed ANON page: 1 MiB when the region's grain is 1 MiB and the whole group lies inside it */
static void anon_load(region_t *r, uint32_t off) {
    uint32_t g = off & ~0xFFFFFu;
    if (r->ashift == 12) ldtlb(r->va + (off & ~0xFFFu), r->apt[off >> 12], DC_VM_4K, DC_VM_RW, r->cached);
    else if (agrain == (1u << 20) && g + (1u << 20) <= r->size && !((r->va + g) & 0xFFFFFu))
        ldtlb(r->va + g, r->apt[g >> 16], DC_VM_1M, DC_VM_RW, r->cached);
    else
        ldtlb(r->va + (off & ~0xFFFFu), r->apt[off >> 16], DC_VM_64K, DC_VM_RW, r->cached);
}
int dc_vm_anon_pool(void *p, uint32_t bytes, int grain) {
    uint32_t g = grain == DC_VM_1M ? 1u << 20 : DC_VM_FRAME;
    if (apool || !p || ((uintptr_t)p & (g - 1)) || !bytes || (bytes & (g - 1))) return -1;
    apool = p; abytes = bytes; atop = bytes; aused = 0; agrain = g; ncv = 0; carved = 0;
    dc_vm_stats.anon_frames = bytes >> 16;
    return 0;
}
/* A block of at least `bytes` (64 KiB multiple, 64 KiB aligned, P1) from the ANON pool, NULL when the pool has no
 * room. First fit among the zone's free blocks, else the zone grows down by whole grains (abytes, the ANON limit,
 * drops). dc_vm_anon_uncarve gives it back; free blocks merge, and a free lowest block returns to ANON. */
void *dc_vm_anon_carve(uint32_t bytes) {
    if (!apool || !bytes) return NULL;
    uint32_t n = (bytes + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    void *ret = NULL;
    uint32_t got = 0;
    int o = irq_disable();
    for (int i = 0; i < ncv && !ret; i++) {
        if (cv[i].used || cv[i].size < n) continue;
        if (cv[i].size > n && ncv < NCARVE) {           /* split: the upper part stays free */
            for (int k = ncv; k > i + 1; k--) cv[k] = cv[k - 1];
            cv[i + 1].off = cv[i].off + n; cv[i + 1].size = cv[i].size - n; cv[i + 1].used = 0; ncv++;
            cv[i].size = n;
        }
        cv[i].used = 1; ret = apool + cv[i].off; got = cv[i].size;
    }
    if (!ret) {
        uint32_t low = ncv && !cv[0].used ? cv[0].size : 0;   /* a free lowest block grows instead of a new one */
        uint32_t grow = (n - low + agrain - 1) & ~(agrain - 1);
        if (aused + grow <= abytes && (low || ncv < NCARVE)) {
            abytes -= grow;
            if (low) { cv[0].off = abytes; cv[0].size = low + grow; }
            else { for (int k = ncv; k > 0; k--) cv[k] = cv[k - 1]; cv[0].off = abytes; cv[0].size = grow; ncv++; }
            if (cv[0].size > n && ncv < NCARVE) {         /* the block takes the top n bytes of cv[0]... */
                for (int k = ncv; k > 1; k--) cv[k] = cv[k - 1];
                cv[1].off = cv[0].off + cv[0].size - n; cv[1].size = n; cv[1].used = 1; ncv++;
                cv[0].size -= n; cv[0].used = 0; ret = apool + cv[1].off; got = n;
            } else { cv[0].used = 1; ret = apool + cv[0].off; got = cv[0].size; }   /* ...or all of it */
        }
    }
    if (ret) {
        carved += got;
        dc_vm_stats.anon_frames = abytes >> 16;
    }
    irq_restore(o);
    return ret;
}
int dc_vm_anon_uncarve(void *p) {
    if (!apool || (uint8_t *)p < apool || (uint8_t *)p >= apool + atop) return 0;
    uint32_t off = (uint32_t)((uint8_t *)p - apool);
    int o = irq_disable(), i;
    for (i = 0; i < ncv && cv[i].off != off; i++) ;
    if (i == ncv || !cv[i].used) { irq_restore(o); return 0; }
    cv[i].used = 0; carved -= cv[i].size;
    if (i + 1 < ncv && !cv[i + 1].used) {               /* merge with the next block */
        cv[i].size += cv[i + 1].size;
        for (int k = i + 1; k < ncv - 1; k++) cv[k] = cv[k + 1];
        ncv--;
    }
    if (i > 0 && !cv[i - 1].used) {                     /* and with the previous one */
        cv[i - 1].size += cv[i].size;
        for (int k = i; k < ncv - 1; k++) cv[k] = cv[k + 1];
        ncv--;
    }
    if (ncv && !cv[0].used) {                           /* free lowest block: whole grains back to ANON */
        uint32_t back = cv[0].size & ~(agrain - 1);
        abytes += back; cv[0].off += back; cv[0].size -= back;
        if (!cv[0].size) { for (int k = 0; k < ncv - 1; k++) cv[k] = cv[k + 1]; ncv--; }
        dc_vm_stats.anon_frames = abytes >> 16;
    }
    irq_restore(o);
    return 1;
}
int dc_vm_add_anon(uint32_t va, uint32_t size) {
    if (nreg >= NREG || !apool || (va & 0xFFFFu) || !size || (size & 0xFFFFu)) return -1;
    uint32_t *apt = calloc(size >> 16, sizeof *apt);
    if (!apt) return -1;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->kind = K_ANON; r->pgsz = DC_VM_64K; r->prot = DC_VM_RW; r->cached = 1; r->apt = apt;
    r->ashift = 16;
    /* test harness (tools/input/input_engine.c in_anon_pa): reads PS2 data through this live page table */
    printf("vmem: anon table va %08lx size %08lx shift %u apt %08lx\n", (unsigned long)va, (unsigned long)size, 16u,
           (unsigned long)(uintptr_t)apt);
    return nreg++;
}
int dc_vm_add_anon4k(uint32_t va, uint32_t size) {
    if (nreg >= NREG || !apool || agrain != DC_VM_FRAME || (va & 0xFFFu) || !size || (size & 0xFFFu)) return -1;
    uint32_t *apt = calloc(size >> 12, sizeof *apt);
    if (!apt) return -1;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->kind = K_ANON; r->pgsz = DC_VM_4K; r->prot = DC_VM_RW; r->cached = 1; r->apt = apt;
    r->ashift = 12;
    /* test harness (tools/input/input_engine.c in_anon_pa): reads PS2 data through this live page table */
    printf("vmem: anon table va %08lx size %08lx shift %u apt %08lx\n", (unsigned long)va, (unsigned long)size, 12u,
           (unsigned long)(uintptr_t)apt);
    return nreg++;
}
int dc_vm_add_alias(uint32_t va, int id) {
    if (nreg >= NREG || id < 0 || id >= nreg || reg[id].kind != K_ANON || (va & ((1u << reg[id].ashift) - 1))) return -1;
    if (reg[id].ashift == 12 && ((va ^ reg[id].va) & 0x3000u)) return -1;    /* same cache colour */
    if (agrain == (1u << 20) && ((va ^ reg[id].va) & 0xFFFFFu)) return -1;   /* same 1 MiB phase as the region */
    reg[nreg] = reg[id];
    reg[nreg].va = va;
    return nreg++;
}
int dc_vm_anon_peek(uint32_t va, uint32_t *pa) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON) return -1;
    uint32_t off = va - r->va, p = r->apt[off >> r->ashift];
    if (!p) return 0;
    if (pa) *pa = p + (off & ((1u << r->ashift) - 1));
    return 1;
}
void dc_vm_anon_report(void) {
    if (!apool) return;
    uint32_t p = dc_vm_stats.anon_pages;
    uint32_t p4 = dc_vm_stats.anon_4k_pages, kib = p * 64 + p4 * 4;
    printf("vmem: anon %lu pages backed (%lu KiB; %lu of them 4 KiB pages) in %lu of %lu frames (grain %lu KiB), dma-backed %lu,"
           " zero fill %lu us (%lu us per 64 KiB); misses: anon %lu direct %lu paged-resident %lu; carved %lu KiB in %d blocks\n",
           (unsigned long)(p + p4), (unsigned long)kib, (unsigned long)p4, (unsigned long)dc_vm_stats.anon_frames_used,
           (unsigned long)dc_vm_stats.anon_frames, (unsigned long)(agrain >> 10), (unsigned long)dc_vm_stats.anon_dma_backed,
           (unsigned long)(dc_vm_stats.anon_zero_ns / 1000), (unsigned long)(kib ? dc_vm_stats.anon_zero_ns / 1000 * 64 / kib : 0),
           (unsigned long)dc_vm_stats.miss_anon, (unsigned long)dc_vm_stats.miss_direct,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)(carved >> 10), ncv);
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
    if (r->kind == K_ANON) {                             /* DMA bypasses the MMU: back an untouched page first */
        uint32_t sh = r->ashift, pg = 1u << sh, off = va - r->va, page = off >> sh, np = r->size >> sh;
        int o = irq_disable();
        uint32_t had = r->apt[page], pa = anon_back(r, off, 1);
        if (!had && pa) dc_vm_stats.anon_dma_backed++;
        irq_restore(o);
        if (!pa) {
            dc_vm_stats.fatal++;
            dbglog(DBG_DEAD, "dc_vmem: FATAL out of ANON frames (DMA to %08lx, thread '%s')\n", (unsigned long)va,
                   thd_current ? thd_current->label : "?");
            arch_abort();
        }
        if (run) {                                       /* extend over following backed, physically adjacent pages */
            uint32_t n = pg - (off & (pg - 1));
            for (uint32_t q = page + 1; q < np && r->apt[q] == pa + (q - page) * pg; q++) n += pg;
            *run = n;
        }
        return pa + (off & (pg - 1));
    }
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
    if (r->kind == K_ANON) {
        uint32_t off = va - r->va;
        if (r->apt[off >> r->ashift]) dc_vm_stats.miss_anon++;
        else if (!anon_back(r, off, 0)) { fatal_r(DC_VM_F_NOFRAME, "out of ANON frames (demand-backed PS2 memory)", va, ctx); return; }
        anon_load(r, off);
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
