/* dc_vmem: software-refilled SH-4 TLB + demand-paged regions. Contract and rules: dc_vmem.h. */
#include "dc_vmem.h"
#include "dc_zram.h"
#include <kos.h>
#include <arch/irq.h>
#include <arch/cache.h>
#include <arch/mmu.h>
#include <arch/timer.h>
#include <string.h>
#include <errno.h>
#include <malloc.h>
#include <unistd.h>

#define PTEH   (*(volatile uint32_t *)0xFF000000u)
#define PTEL   (*(volatile uint32_t *)0xFF000004u)
#define TEA    (*(volatile uint32_t *)0xFF00000Cu)
#define PTEA   (*(volatile uint32_t *)0xFF000034u)
#define VM_RESUME_TRAP 0xC9
#define NREG   32
#define NFAULT 8
#define NONE   0xFFFFu
enum { K_DIRECT, K_PAGED, K_ANON };
enum { PST_NONE, PST_CLEAN, PST_DIRTIED, PST_TEX };   /* CLEAN: filled by a file read and not stored to since (UTLB D=0); DIRTIED: it was;
                                              * TEX: CLEAN and its bytes were consumed by a VRAM texture upload (dc_vm_note_consumed) */

typedef struct {
    uint32_t va, size, pa;
    uint8_t kind, pgsz, prot, cached, ashift;   /* ANON: page = 1 << ashift bytes (16, or 12 for 4 KiB regions) */
    dc_vm_fill_fn sync_fill, thread_fill;
    void *arg;
    uint16_t *pt;                       /* PAGED: frame index per page, NONE = not resident */
    uint32_t *apt;                      /* ANON: physical address per page, 0 = not backed (shared by aliases) */
    uint8_t *pst;                       /* ANON 64 KiB: page state PST_*, shared by aliases (file-read tracking, section 17) */
    uint16_t *czh;                      /* ANON 64 KiB: compressed-store handle (dc_zram.h), 0 = none; shared by aliases */
    uint32_t *fsa, *fsb, *feo, *fhs;    /* ANON 64 KiB: file record of a CLEAN/TEX page (dc_vm_note_file: source words, offset of
                                         * the page in the file's content, content hash); fsa 0 = none. Not backed + record = DROPPED */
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
/* released 64 KiB frames (dc_vm_anon_release: src/mem/dc_heaprel.c), reused before the bump pointer */
static uint32_t *afree, nafree;
/* Loose carve blocks: runs of adjacent released frames taken out of the free list when the zone above the bump pointer
 * has no room (after a mode switch the bump pointer sits at the title's high water while most frames are free, so a
 * 1 MiB overlay image found no contiguous top: "OVL: BIN/ENM_DAY.SH4: no memory" at 16 MiB). dc_vm_anon_uncarve
 * puts the frames back on the free list. */
#define NLOOSE 16
#define LOOSE_SCAN 1024
static struct { uint32_t f, size; } lb[NLOOSE];   /* f = P1 address of the first frame; size 0 = unused */
static uint32_t lscan[LOOSE_SCAN];
static void anon_used_update(void) {
    dc_vm_stats.anon_frames_used = (aused >> 16) - nafree;
    if (dc_vm_stats.anon_frames_used > dc_vm_stats.anon_frames_hw) dc_vm_stats.anon_frames_hw = dc_vm_stats.anon_frames_used;
}
/* ---- file-backed pages (docs/MEMORY_FIT.md 17.3, 19.2 item 3): a CLEAN page with a file record is evicted by dropping
 * its frame (no compression: the disc is its backing store) and re-read on its next touch, in thread context. */
static dc_vm_refill_fn refill_fn;
static mutex_t refill_mtx = MUTEX_INITIALIZER;
static struct { uint32_t drops, rereads, rr_fail, rr_bad, forgot, prefill, hashmiss; uint64_t rr_ns, rr_max; } fs;
/* last file-page events (printed with a fatal fault): va page | kind (1 drop, 2 re-read, 3 forget dropped, 4 forget resident) */
static uint32_t fev[64], fevn;
#define FEV(r, pg, k) (fev[fevn++ & 63] = ((r)->va + ((uint32_t)(pg) << 16)) | (k))
static inline int fdropped(const region_t *r, uint32_t pg) { return r->fsa && r->fsa[pg] && !r->apt[pg]; }
static inline void fforget(region_t *r, uint32_t pg) {
    if (r->fsa && r->fsa[pg]) { FEV(r, pg, r->apt[pg] ? 4 : 3); r->fsa[pg] = 0; fs.forgot++; }
}
static int file_refill(region_t *r, uint32_t pg);
/* Translated-call globals of the interrupted game code (dc_ps2k_thread.c, dc_xargs.c): a fill that blocks may let
 * another EE thread run game code (a mutex wait, or a preemption applied at a native wait / mutex release), which
 * rewrites them; the faulting code reads its stack arguments through dc_mips_argsp after the resume. Saved and
 * restored around every blocking fill, like dc_ps2k_async_run. */
extern volatile uint32_t dc_mips_argsp __attribute__((weak));
extern volatile uint32_t dc_wide_hi[4] __attribute__((weak));
extern uint32_t dc_ee_sa __attribute__((weak));
typedef struct { uint32_t argsp, hi[4], sa; int e; } tcg_t;
static inline void tcg_save(tcg_t *t) {
    t->argsp = &dc_mips_argsp ? dc_mips_argsp : 0;
    for (int k = 0; k < 4; k++) t->hi[k] = dc_wide_hi ? dc_wide_hi[k] : 0;
    t->sa = &dc_ee_sa ? dc_ee_sa : 0;
    t->e = errno;
}
static inline void tcg_restore(const tcg_t *t) {
    if (&dc_mips_argsp) dc_mips_argsp = t->argsp;
    if (dc_wide_hi) for (int k = 0; k < 4; k++) dc_wide_hi[k] = t->hi[k];
    if (&dc_ee_sa) dc_ee_sa = t->sa;
    errno = t->e;
}
static int can_block(uint32_t sr);
extern uint32_t dc_vm_clean_notes, dc_vm_dirtied;
/* Content hash of a 64 KiB frame (P1): a drop is allowed only while the page still hashes to what the read wrote. The
 * D=0 write detection alone is not enough: flycast's dynarec caches a 4 KiB translation on the first access and later
 * stores through that cache skip the D check (rec_x64 genMmuLookup / mmuAddressLUT), so a page read before it is
 * written is stored to without an initial-page-write exception (census "dirtied 0" in every run). About 0.3 ms per page. */
static uint32_t fhash(uint32_t p1) {
    const uint32_t *w = (const uint32_t *)(uintptr_t)p1;
    uint32_t a = 0, b = 0;
    for (unsigned i = 0; i < DC_VM_FRAME / 4; i += 8) {
        a += w[i]; b += a; a += w[i + 1]; b += a; a += w[i + 2]; b += a; a += w[i + 3]; b += a;
        a += w[i + 4]; b += a; a += w[i + 5]; b += a; a += w[i + 6]; b += a; a += w[i + 7]; b += a;
    }
    return a ^ (b * 0x9E3779B1u);
}
static void *anon_rate(void *a);
/* ---- compressed store state (dc_zram.h): per pool frame owner / reference bit / DMA pin stamp ---- */
#define NOWN 0xFFFFFFFFu
#define PIN_MS 3000u                    /* a page handed to dc_vm_phys (DMA / P1 copy) is not evicted for this long */
static uint32_t *fown;                  /* (region index << 16) | page, NOWN = not an evictable 64 KiB ANON page */
static uint8_t *fref;                   /* FR_REF: UTLB entry loaded since the last sweep; FR_NZ: refused by the codec and not
                                         * stored to since (mapped D=0: the first store clears it), so never re-compressed */
#define FR_REF 1u
#define FR_NZ  2u
#define FR_AGE 0x0Cu                    /* file-backed CLEAN pages: unreferenced passes seen (a re-read costs a disc read and an
                                         * inflate, about 50x a zram restore, so they get FAGE_DROP passes, other pages one) */
#define FR_AGE1 0x04u
#define FR_RR  0x10u                    /* file-backed page re-read since its frame was taken: it proved hot, so its next eviction
                                         * compresses it (store ~4 ms + restore ~1.5 ms) instead of dropping it again (a re-read
                                         * is a disc read + inflate, 200-400 ms in the Dragon Road load); the drop stays for
                                         * pages the codec refuses */
#define FAGE_DROP 0x08u
static uint32_t *fpin;
/* Retained copies: zr_restore keeps the page's compressed copy (czh stays set while the page is resident) and the
 * frame's content hash in fkh. The next eviction re-hashes the frame (fhash, about 0.3 ms): unchanged = the copy is
 * still the page, the frame is freed without compressing (a store costs 3-4 ms). Changed = the copy is freed and the page
 * compressed as usual. Capped at KEEP_MAX bytes. Dragon Road load: 60% of re-evictions are clean, zram ms per
 * store + restore 3.0 -> 2.4. */
#define KEEP_MAX (512u << 10)
static uint32_t *fkh;
static uint8_t *zscratch;               /* frame taken from the pool at setup: 32 KiB compress output / restore gather, then the
                                         * block store's metadata (dc_zr_init) */
static unsigned zn, zhand;              /* frames tracked, clock hand */
static struct { uint32_t stored, zero, restored, refused, full, bytes, pcur, zcur, hw_pcur, restore_win, store_win, nzskip, nzwrite, nzref, kcur, kbytes, khit, kmiss;
                uint64_t cns, rns, dns, win_ns, win_cpu, max_rest, max_recl; uint32_t kfree_low; } zs;
static inline unsigned fidx(uint32_t f) { return ((f & 0x1FFFFFFFu) - ((uint32_t)(uintptr_t)apool & 0x1FFFFFFFu)) >> 16; }
static uint32_t now_ms(void) { return (uint32_t)(timer_ns_gettime64() / 1000000u); }
static uint32_t zr_reclaim(void);
static int zr_store(unsigned i, int conv);
static uint32_t now_ms(void);
static void zr_drop(uint16_t h) {                        /* free a compressed copy (blocks, or the zero marker) */
    if (h == DC_ZR_ZERO) { zs.zcur--; return; }
    zs.bytes -= dc_zr_len(h); zs.pcur--;
    dc_zr_free(h);
    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
}
static inline uint32_t zr_len(uint16_t h) { return dc_zr_len(h); }
static void zr_unkeep(region_t *r, uint32_t page) {     /* resident page: free its retained compressed copy */
    uint16_t h = r->czh ? r->czh[page] : 0;
    if (!h || !r->apt[page]) return;
    zs.kcur--; zs.kbytes -= zr_len(h);
    zr_drop(h);
    r->czh[page] = 0;
}
static uint32_t anon_frame_raw(void) {                   /* one 64 KiB frame (P1), 0 when the pool is exhausted */
    uint32_t f;
    if (nafree) f = afree[--nafree];
    else {
        if (aused + DC_VM_FRAME > abytes) return 0;
        f = (uint32_t)(uintptr_t)apool + aused;
        aused += DC_VM_FRAME;
    }
    if (fown) fown[fidx(f)] = NOWN;
    return f;
}
static uint32_t anon_frame(void) {                      /* a frame; the coldest ANON page goes to the compressed store when the pool is empty */
    uint32_t f = anon_frame_raw();
    if (!f && fown) f = zr_reclaim();
    return f;
}
dc_vm_stats_t dc_vm_stats;
extern void cache_write_ccr(uint32_t clear, uint32_t set);   /* KOS cache.s: CCR write from P2 */

static inline uint32_t pg_bytes(int sz) { return sz == DC_VM_1K ? 1u << 10 : sz == DC_VM_4K ? 4u << 10 : sz == DC_VM_64K ? 64u << 10 : 1u << 20; }

static void ldtlb_d(uint32_t va_page, uint32_t pa, int sz, int pr, int c, int d) {
    PTEH = (va_page & 0xFFFFFC00u) | (PTEH & 0xFFu);
    PTEL = (pa & 0x1FFFFC00u) | 0x100u | ((uint32_t)(sz & 2) << 6) | ((uint32_t)pr << 5) | ((uint32_t)(sz & 1) << 4)
         | ((uint32_t)c << 3) | ((uint32_t)d << 2) /* D=1: no initial-write exception */ | 0x2u /* SH: shared, ASID ignored */;
    PTEA = 0;
    __asm__ volatile("ldtlb\n\tnop" ::: "memory");
}
static void ldtlb(uint32_t va_page, uint32_t pa, int sz, int pr, int c) { ldtlb_d(va_page, pa, sz, pr, c, 1); }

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
static uint32_t zr_restore(region_t *r, uint32_t off, int purge);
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
            uint32_t fr64;
            if (nsub >= NSUB || !(fr64 = anon_frame())) return 0;
            sub[nsub].f = fr64; sub[nsub].used = 1u << c; f = sub[nsub].f + (c << 12); nsub++;
            anon_used_update();
        }
        zero_lines(f, 4096, purge);
        r->apt[page] = f & 0x1FFFFFFFu;
        dc_vm_stats.anon_4k_pages++;
        dc_vm_stats.anon_zero_ns += timer_ns_gettime64() - t0;
        return r->apt[page];
    }
    uint32_t f;
    if (r->pst) r->pst[page] = PST_NONE;
    fforget(r, page);                                    /* callers re-read DROPPED pages before (fdropped): none left here */
    if (r->czh && r->czh[page]) return zr_restore(r, off, purge);
    if (agrain == DC_VM_FRAME) { if (!(f = anon_frame())) return 0; if (fown) fown[fidx(f)] = ((uint32_t)(r - reg) << 16) | page; }
    else {
        if (aused + agrain > abytes) return 0;
        f = (uint32_t)(uintptr_t)apool + aused;
        aused += agrain;
    }
    zero_lines(f, agrain, purge);
    if (fown) fref[fidx(f)] = 1;
    uint32_t first = agrain == DC_VM_FRAME ? page : (off & ~0xFFFFFu) >> 16, n = agrain >> 16, np = r->size >> 16;
    for (uint32_t k = 0; k < n; k++)                     /* grain 1 MiB: the group's pages inside the region */
        if (first + k < np) { r->apt[first + k] = (f & 0x1FFFFFFFu) + k * DC_VM_FRAME; dc_vm_stats.anon_pages++; }
    anon_used_update();
    dc_vm_stats.anon_zero_ns += timer_ns_gettime64() - t0;
    return r->apt[page];
}

/* ---- compressed store: evict (compress) the coldest page, restore on touch. IRQs off or exception context. ----
 * Victim: clock over the pool frames that back a 64 KiB ANON page. A frame whose reference bit is set (UTLB entry loaded
 * since the last sweep) gets a second chance; the sweep then flushes the UTLB so live pages re-set the bit on their next
 * touch. Never evicted: frames with no owner (carved blocks, the scratch, 4 KiB-region sub frames, zframes), pages that
 * dc_vm_phys handed out in the last PIN_MS (DMA / P1 copies run without the MMU), pages that do not compress to
 * DC_ZR_MAXLEN. */
static uint32_t zr_restore(region_t *r, uint32_t off, int purge) {
    uint32_t page = off >> 16, f = anon_frame();
    if (!f) return 0;
    uint64_t t0 = timer_ns_gettime64();
    uint16_t h = r->czh[page];
    if (h == DC_ZR_ZERO) zero_lines(f, DC_VM_FRAME, purge);
    else {
        uint32_t n = dc_zr_get(h, zscratch);             /* gather the blocks (anon_frame above is done with the scratch) */
        dc_lz_decompress(zscratch, n, (uint8_t *)(uintptr_t)f);
        if (purge) for (uint32_t a = f; a < f + DC_VM_FRAME; a += 32) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
    }
    if (h != DC_ZR_ZERO && fkh && zs.kbytes + zr_len(h) <= KEEP_MAX) {   /* keep the copy: a clean re-eviction is free */
        fkh[fidx(f)] = fhash(f);
        zs.kcur++; zs.kbytes += zr_len(h);
    } else { zr_drop(h); r->czh[page] = 0; }
    r->apt[page] = f & 0x1FFFFFFFu;
    fown[fidx(f)] = ((uint32_t)(r - reg) << 16) | page; fref[fidx(f)] = 1;
    { uint64_t d = timer_ns_gettime64() - t0; zs.dns += d; if (d > zs.max_rest) zs.max_rest = d; }
    zs.restored++; zs.restore_win++;
    dc_vm_stats.anon_pages++;
    anon_used_update();
    return r->apt[page];
}
/* compress frame i into the store; 1 = done (frame freed or turned into a zframe), 0 = page not compressible */
static int zr_store(unsigned i, int conv) {
    uint32_t own = fown[i], page = own & 0xFFFFu;
    region_t *r = &reg[own >> 16];
    uint32_t f = (uint32_t)(uintptr_t)apool + (i << 16);
    const uint32_t *w = (const uint32_t *)f;
    uint64_t t0 = timer_ns_gettime64();
    uint32_t k;
    if (r->czh[page]) {                                      /* retained copy: still the page's content? */
        uint16_t kh = r->czh[page];
        uint32_t kl = zr_len(kh);
        if (fhash(f) == fkh[i]) {                            /* unchanged: the copy is the page, no compression */
            zs.kcur--; zs.kbytes -= kl; zs.khit++;
            fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u;
            if (r->pst) r->pst[page] = PST_NONE;
            fforget(r, page);
            dc_vm_stats.anon_pages--;
            zs.stored++; zs.store_win++; zs.cns += timer_ns_gettime64() - t0;
            return 1;
        }
        zs.kmiss++;
        zr_unkeep(r, page);                                  /* changed: free the stale copy, compress the page anew */
    }
    for (k = 0; k < DC_VM_FRAME / 4; k += 8) if (w[k] | w[k + 1] | w[k + 2] | w[k + 3] | w[k + 4] | w[k + 5] | w[k + 6] | w[k + 7]) break;
    uint16_t h = 0; uint32_t len = 0;
    if (k == DC_VM_FRAME / 4) { h = DC_ZR_ZERO; zs.zcur++; zs.zero++; }
    else {
        len = dc_lz_compress((const uint8_t *)f, zscratch, DC_ZR_MAXLEN);
        if (!len) { zs.refused++; zs.rns += timer_ns_gettime64() - t0; return 0; }
        if (dc_zr_fits(len)) {
            if (!(h = dc_zr_put(zscratch, len))) return -1;  /* no handle left: not the page's fault */
            fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u;
        } else {
            if (!conv) return -1;                             /* caller wants the frame itself back: no room yet */
            fown[i] = NOWN; r->apt[page] = 0;               /* the frame itself becomes a zframe (the data is in the scratch) */
            dc_zr_addframe(f);
            if (!(h = dc_zr_put(zscratch, len))) {          /* no zframe / handle left: undo, not the page's fault */
                uint32_t zf;
                while ((zf = dc_zr_reap()) && zf != f) afree[nafree++] = zf | 0x80000000u;
                fown[i] = ((uint32_t)(r - reg) << 16) | page; r->apt[page] = f & 0x1FFFFFFFu;
                return -1;
            }
        }
        zs.bytes += len; zs.pcur++;
    }
    if (h == DC_ZR_ZERO) { fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u; }
    r->czh[page] = h;
    if (r->pst) r->pst[page] = PST_NONE;
    fforget(r, page);
    dc_vm_stats.anon_pages--;
    zs.stored++; zs.store_win++; zs.cns += timer_ns_gettime64() - t0;
    if (zs.pcur + zs.zcur > zs.hw_pcur) zs.hw_pcur = zs.pcur + zs.zcur;
    return 1;
}
/* frame i holds a CLEAN file-backed page: drop it (frame to the free list, record kept = DROPPED). 1 = dropped. */
static inline int ffile(unsigned i) {                   /* frame i holds a CLEAN page with a file record */
    uint32_t own = fown[i], page = own & 0xFFFFu;
    if (own == NOWN || !refill_fn) return 0;
    region_t *r = &reg[own >> 16];
    return r->fsa && r->fsa[page] && r->pst && (r->pst[page] == PST_CLEAN || r->pst[page] == PST_TEX);
}
static int fdrop(unsigned i) {
    uint32_t own = fown[i], page = own & 0xFFFFu;
    if (!ffile(i)) return 0;
    region_t *r = &reg[own >> 16];
    uint32_t f = (uint32_t)(uintptr_t)apool + (i << 16);
    if (fhash(f) != r->fhs[page]) {                      /* written without a D=0 exception: an ordinary dirty page */
        r->pst[page] = PST_DIRTIED; dc_vm_dirtied++; fs.hashmiss++;
        fforget(r, page);
        return 0;
    }
    zr_unkeep(r, page);
    r->apt[page] = 0; r->pst[page] = PST_NONE;
    fown[i] = NOWN; fref[i] = 0;
    afree[nafree++] = f | 0x80000000u;
    dc_vm_stats.anon_pages--;
    fs.drops++; FEV(r, page, 1);
    return 1;
}
static uint32_t zr_reclaim(void) {
    int o = irq_disable();
    uint64_t rt0 = timer_ns_gettime64();
    uint32_t out = 0, now = now_ms();
    int cleared = 0, changed = 0;
    for (unsigned k = 0; k < zn * 6 && !out; k++) {   /* file pages need up to 4 visits */
        unsigned i = zhand;
        zhand = zhand + 1 == zn ? 0 : zhand + 1;
        if (fown[i] == NOWN) continue;
        if ((uint32_t)(now - fpin[i]) < PIN_MS && fpin[i]) continue;
        if (ffile(i) && (fref[i] & (FR_RR | FR_NZ)) != FR_RR) { /* file-backed: dropped (the disc holds it), not compressed */
            if (fref[i] & FR_REF) { fref[i] &= ~(FR_REF | FR_AGE); cleared = 1; continue; }
            if ((fref[i] & FR_AGE) < FAGE_DROP) { fref[i] += FR_AGE1; continue; }
            if (fdrop(i)) { changed = 1; if (nafree) out = afree[--nafree]; continue; }
            fref[i] &= FR_RR;                                    /* hash changed: dirty, the normal path below */
        }
        if (fref[i] & FR_NZ) {                                   /* refused and unchanged since: compressing it again is waste */
            if (fref[i] & FR_REF) { fref[i] &= ~FR_REF; cleared = 1; zs.nzref++; }   /* census: was it touched since the last pass */
            zs.nzskip++; continue;
        }
        if (fref[i] & (FR_REF | FR_AGE)) { fref[i] &= FR_RR; cleared = 1; continue; }
        int st = zr_store(i, 1);
        if (st == 0) { fref[i] = FR_REF | FR_NZ; cleared = 1; continue; }   /* incompressible: D=0 from the next miss */
        if (st < 0) { fref[i] = FR_REF | (fref[i] & FR_RR); continue; }
        changed = 1;
        if (nafree) out = afree[--nafree];
    }
    if (changed || cleared) tlb_flush_dyn();
    if (out) fown[fidx(out)] = NOWN;
    else { zs.full++; printf("zram: full (pages %lu zero %lu, %lu KiB packed, %lu zframes, %lu refused)\n", (unsigned long)zs.pcur, (unsigned long)zs.zcur,
                             (unsigned long)(zs.bytes >> 10), (unsigned long)dc_zr_frames(), (unsigned long)zs.refused); }
    { uint64_t d = timer_ns_gettime64() - rt0; if (d > zs.max_recl) zs.max_recl = d; }
    irq_restore(o);
    return out;
}
void dc_vm_zram_report(void) {
    if (!fown) return;
    uint64_t now = timer_ns_gettime64();
    uint32_t dt_ms = (uint32_t)((now - zs.win_ns) / 1000000u);
    uint32_t pages = zs.pcur + zs.zcur, ratio = zs.bytes ? (uint32_t)((uint64_t)zs.pcur * 65536u * 100u / zs.bytes) : 0;
    uint64_t cpu = zs.cns + zs.rns + zs.dns, wcpu = cpu - zs.win_cpu;
    unsigned nz = 0;
    for (unsigned i = 0; i < zn; i++) if (fown[i] != NOWN && (fref[i] & FR_NZ)) nz++;
    printf("zram: pages %lu (zero %lu, hw %lu) packed %lu KiB in %lu zframes ratio %lu.%02lux; stored %lu restored %lu (%lu/%lu in last %lu ms) refused %lu full %lu;"
           " compress %lu us avg, refused %lu us avg, decompress %lu us avg; cpu %lu ms/s; nz frames %u skips %lu (touched %lu) cleared %lu\n", (unsigned long)pages, (unsigned long)zs.zcur, (unsigned long)zs.hw_pcur,
           (unsigned long)(zs.bytes >> 10), (unsigned long)dc_zr_frames(), (unsigned long)(ratio / 100), (unsigned long)(ratio % 100),
           (unsigned long)zs.stored, (unsigned long)zs.restored, (unsigned long)zs.store_win, (unsigned long)zs.restore_win, (unsigned long)dt_ms,
           (unsigned long)zs.refused, (unsigned long)zs.full,
           (unsigned long)(zs.stored ? zs.cns / 1000 / zs.stored : 0), (unsigned long)(zs.refused ? zs.rns / 1000 / zs.refused : 0),
           (unsigned long)(zs.restored ? zs.dns / 1000 / zs.restored : 0), (unsigned long)(dt_ms ? wcpu / 1000 / dt_ms : 0),
           nz, (unsigned long)zs.nzskip, (unsigned long)zs.nzref, (unsigned long)zs.nzwrite);
    {   /* KOS side: free = unclaimed sbrk space + malloc free bytes (the SE bounce / IOP staging / stacks are in used) */
        struct mallinfo mi = mallinfo();
        uint32_t kfree = (uint32_t)(_arch_mem_top - ((uintptr_t)sbrk(0) | 0x80000000u)) + (uint32_t)mi.fordblks;
        if (!zs.kfree_low || kfree < zs.kfree_low) zs.kfree_low = kfree;
        printf("zram: frames free %lu of %lu (bump %lu, free list %lu, high water %lu used), max fault service: restore %lu us reclaim %lu us; KOS heap free %lu KiB low %lu KiB used %lu KiB\n",
               (unsigned long)((abytes - aused) / DC_VM_FRAME + nafree), (unsigned long)(dc_vm_stats.anon_frames), (unsigned long)((abytes - aused) / DC_VM_FRAME),
               (unsigned long)nafree, (unsigned long)dc_vm_stats.anon_frames_hw, (unsigned long)(zs.max_rest / 1000), (unsigned long)(zs.max_recl / 1000),
               (unsigned long)(kfree >> 10), (unsigned long)(zs.kfree_low >> 10), (unsigned long)(mi.uordblks >> 10));
    }
    zs.restore_win = 0; zs.store_win = 0; zs.win_ns = now; zs.win_cpu = cpu;
}
/* TLB entry for a backed ANON page: 1 MiB when the region's grain is 1 MiB and the whole group lies inside it */
static void anon_load(region_t *r, uint32_t off) {
    uint32_t g = off & ~0xFFFFFu;
    unsigned fi = fref && r->ashift == 16 ? fidx(r->apt[off >> 16]) : 0;
    if (fref && r->ashift == 16) fref[fi] |= FR_REF;
    if (r->ashift == 12) ldtlb(r->va + (off & ~0xFFFu), r->apt[off >> 12], DC_VM_4K, DC_VM_RW, r->cached);
    else if (agrain == (1u << 20) && g + (1u << 20) <= r->size && !((r->va + g) & 0xFFFFFu))
        ldtlb(r->va + g, r->apt[g >> 16], DC_VM_1M, DC_VM_RW, r->cached);
    else
        ldtlb_d(r->va + (off & ~0xFFFFu), r->apt[off >> 16], DC_VM_64K, DC_VM_RW, r->cached,
               !(r->pst && (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_TEX || (fref && (fref[fi] & FR_NZ)))));
}
/* Give back the frames of the backed 64 KiB pages that lie wholly inside [va, va+size) (64 KiB grain regions only;
 * 4 KiB and 1 MiB-grain regions are left alone). The pages read as zero again on their next touch. Caller: the game
 * heap release (src/mem/dc_heaprel.c) for memory the game's allocator holds as free and no allocated block covers.
 * Cache: a frame and every VA page it backs are 64 KiB aligned, so a line of the old mapping has the same operand
 * cache index and physical tag as the P1 zero fill of the next use (movca.l overwrites it; no synonym). */
int dc_vm_anon_release(uint32_t va, uint32_t size) {
    region_t *r = find(va);
    if (!afree || agrain != DC_VM_FRAME || !r || r->kind != K_ANON || r->ashift != 16 || !size) return 0;
    uint32_t lo = (va - r->va + 0xFFFFu) & ~0xFFFFu, hi = va - r->va + size;
    if (hi > r->size || hi < size) hi = r->size;
    hi &= ~0xFFFFu;
    int n = 0, o = irq_disable();
    for (uint32_t off = lo; off < hi; off += DC_VM_FRAME) {
        uint32_t f = r->apt[off >> 16];
        fforget(r, off >> 16);                           /* free game memory: a DROPPED page reads as zero again */
        if (r->czh && r->czh[off >> 16]) {                /* compressed copy: drop it */
            if (f) zr_unkeep(r, off >> 16);
            else { zr_drop(r->czh[off >> 16]); r->czh[off >> 16] = 0; continue; }
        }
        if (!f) continue;
        r->apt[off >> 16] = 0;
        if (r->pst) r->pst[off >> 16] = PST_NONE;
        if (fown) fown[fidx(f)] = NOWN;
        afree[nafree++] = f | 0x80000000u;
        n++;
    }
    if (n) {
        tlb_flush_dyn();
        dc_vm_stats.anon_pages -= n; dc_vm_stats.anon_released += n;
        anon_used_update();
    }
    irq_restore(o);
    return n;
}
int dc_vm_anon_pool(void *p, uint32_t bytes, int grain) {
    uint32_t g = grain == DC_VM_1M ? 1u << 20 : DC_VM_FRAME;
    if (apool || !p || ((uintptr_t)p & (g - 1)) || !bytes || (bytes & (g - 1))) return -1;
    if (g == DC_VM_FRAME && !(afree = malloc((bytes >> 16) * sizeof *afree))) return -1;
    apool = p; abytes = bytes; atop = bytes; aused = 0; agrain = g; ncv = 0; carved = 0;
    dc_vm_stats.anon_frames = bytes >> 16;
    if (g == DC_VM_FRAME && bytes >= 4 * DC_VM_FRAME && (fown = malloc((bytes >> 16) * 4))) {
        zn = bytes >> 16;
        fref = calloc(zn, 1); fpin = calloc(zn, 4); fkh = calloc(zn, 4);
        if (!fref || !fpin || !fkh) { free(fown); free(fref); free(fpin); free(fkh); fown = NULL; fref = NULL; fpin = NULL; fkh = NULL; }
        else {
            memset(fown, 0xFF, zn * 4);
            zscratch = (uint8_t *)(uintptr_t)anon_frame_raw();       /* 64 KiB: 32 KiB compress output, 32 KiB block store metadata */
            dc_zr_init(zscratch + DC_ZR_MAXLEN, DC_VM_FRAME - DC_ZR_MAXLEN);
            zs.win_ns = timer_ns_gettime64();
            printf("zram: enabled, %u frames tracked, scratch %08lx\n", zn, (unsigned long)(uintptr_t)zscratch);
            static kthread_attr_t at = { .create_detached = true, .stack_size = 6144, .prio = PRIO_DEFAULT, .label = "anonrate" };
            thd_create_ex(&at, anon_rate, NULL);
        }
    }
    return 0;
}
/* A block of at least `bytes` (64 KiB multiple, 64 KiB aligned, P1) from the ANON pool, NULL when the pool has no
 * room. First fit among the zone's free blocks, else the zone grows down by whole grains (abytes, the ANON limit,
 * drops). dc_vm_anon_uncarve gives it back; free blocks merge, and a free lowest block returns to ANON. */
/* Loose carve block of n bytes when neither the zone nor a run of free frames has room (dc_vm_anon_carve, IRQs off): the
 * window of n / 64 KiB adjacent frames below the bump pointer that holds only free frames and pages that can be evicted
 * (not zframes, sub frames, carves, DMA-pinned or incompressible pages) and the fewest pages; its pages are compressed
 * (or dropped, file-backed) and the frames leave the free list. Before, a carve gave up when the frame at the bump top
 * was a zframe or pinned ("Out of memory ... diff 40960", no stage music: aica_ast.c loop buffers, stage 0x12).
 * IRQs are let in after every evicted page (*o = the caller's saved state; TLB flushed first), so the section is one
 * page store long, not k: the slot is reserved meanwhile, the window is re-checked at the end and picked again if
 * another thread took one of its frames. */
static int carve_fit(unsigned i, const uint8_t *isfree) {   /* 2 free, 1 evictable, 0 neither */
    if (isfree[i]) return 2;
    if (fown[i] == NOWN || (fpin[i] && (uint32_t)(now_ms() - fpin[i]) < PIN_MS)) return 0;
    if ((fref[i] & FR_NZ) && !ffile(i)) return 0;
    return 1;
}
static void *carve_evict(uint32_t n, int *o) {
    uint32_t k = n >> 16, nf;
    int slot = -1;
    for (int i = 0; i < NLOOSE && slot < 0; i++) if (!lb[i].size) slot = i;
    if (slot < 0 || !k || k > aused >> 16) return NULL;
    lb[slot].f = 0; lb[slot].size = n;                   /* reserved (f 0 matches no block) */
    uint8_t isfree[256];
    for (int pass = 0; pass < 8; pass++) {
        nf = aused >> 16;
        memset(isfree, 0, sizeof isfree);
        for (uint32_t q = 0; q < nafree; q++) { unsigned i = fidx(afree[q]); if (i < 256) isfree[i] = 1; }
        int best = -1; unsigned bcost = ~0u;
        for (uint32_t s = 0; s + k <= nf && s + k <= 256; s++) {
            unsigned cost = 0, w;
            for (w = 0; w < k; w++) { int c = carve_fit(s + w, isfree); if (!c) break; cost += c == 1; }
            if (w == k && cost < bcost) { bcost = cost; best = (int)s; if (!cost) break; }
        }
        if (best < 0) break;
        int stuck = 0;
        for (uint32_t w = 0; w < k && !stuck; w++) {
            unsigned i = best + w;
            if (isfree[i] || fown[i] == NOWN) continue;
            int rc = fdrop(i) ? 1 : zr_store(i, 0);
            if (rc < 0) {                                /* no room in the store: reclaim elsewhere, then retry */
                uint32_t x = zr_reclaim();
                if (!x) { stuck = 2; break; }
                afree[nafree++] = x | 0x80000000u;
                rc = fown[i] == NOWN ? 1 : zr_store(i, 0);
            }
            if (rc <= 0) { if (!rc) fref[i] = FR_REF | FR_NZ; stuck = 1; }
            tlb_flush_dyn();                             /* IRQ window: no stale translation of the evicted page */
            irq_restore(*o); *o = irq_disable();
        }
        if (stuck == 2) break;
        tlb_flush_dyn();
        if (stuck) continue;                             /* a page refused / the window changed: pick again */
        memset(isfree, 0, sizeof isfree);
        for (uint32_t q = 0; q < nafree; q++) { unsigned i = fidx(afree[q]); if (i < 256) isfree[i] = 1; }
        uint32_t w;
        for (w = 0; w < k && isfree[best + w]; w++) ;
        if (w < k) continue;                             /* a frame of the window became a zframe: pick again */
        uint32_t lo = (uint32_t)(uintptr_t)apool + ((uint32_t)best << 16), q2 = 0;
        for (uint32_t q = 0; q < nafree; q++) { unsigned i = fidx(afree[q]); if (i < (unsigned)best || i >= best + k) afree[q2++] = afree[q]; }
        nafree = q2;
        lb[slot].f = lo;
        anon_used_update();
        return (void *)(uintptr_t)lo;
    }
    lb[slot].size = 0;
    return NULL;
}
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
        for (int k = 0; agrain == DC_VM_FRAME && k < (int)nafree && aused + grow > abytes; k++)   /* released frames at the */
            if ((afree[k] & 0x1FFFFFFFu) == (((uint32_t)(uintptr_t)apool + aused - DC_VM_FRAME) & 0x1FFFFFFFu)) {   /* bump top */
                afree[k] = afree[--nafree]; aused -= DC_VM_FRAME; k = -1;   /* go back below the bump pointer */
            }
        if (fown && agrain == DC_VM_FRAME && aused + grow > abytes) {   /* compressed store: free the frames below the bump pointer */
            int moved = 0;
            for (int guard = 0; aused + grow > abytes && aused >= DC_VM_FRAME && guard < 96; guard++) {
                uint32_t tf = (uint32_t)(uintptr_t)apool + aused - DC_VM_FRAME;
                unsigned ti = fidx(tf), k;
                for (k = 0; k < nafree; k++) if ((afree[k] & 0x1FFFFFFFu) == (tf & 0x1FFFFFFFu)) break;
                if (k < nafree) { afree[k] = afree[--nafree]; aused -= DC_VM_FRAME; continue; }
                if (fown[ti] == NOWN || (fpin[ti] && (uint32_t)(now_ms() - fpin[ti]) < PIN_MS)) break;   /* zframe / sub frame / DMA page */
                if (fdrop(ti)) { moved = 1; continue; }     /* file-backed: dropped, the frame is on the free list */
                int rc = zr_store(ti, 0);
                if (rc < 0) {                                /* no room: another cold page makes a zframe first */
                    uint32_t x = zr_reclaim();
                    if (!x) break;
                    afree[nafree++] = x | 0x80000000u;
                    rc = zr_store(ti, 0);
                }
                if (rc <= 0) break;
                moved = 1;
            }
            if (moved) { tlb_flush_dyn(); anon_used_update(); }
        }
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
    if (!ret && agrain == DC_VM_FRAME && afree && nafree && nafree <= LOOSE_SCAN) {
        uint32_t k = n >> 16, m = nafree;
        int slot = -1;
        for (int i = 0; i < NLOOSE && slot < 0; i++) if (!lb[i].size) slot = i;
        if (slot >= 0 && m >= k) {
            for (uint32_t i = 0; i < m; i++) {            /* insertion sort of the free frames' addresses */
                uint32_t v = afree[i], j = i;
                while (j && lscan[j - 1] > v) { lscan[j] = lscan[j - 1]; j--; }
                lscan[j] = v;
            }
            for (uint32_t i = 0, run = 1; i < m; i++) {
                run = i && lscan[i] == lscan[i - 1] + DC_VM_FRAME ? run + 1 : 1;
                if (run >= k) {
                    uint32_t lo = lscan[i] - (k - 1) * DC_VM_FRAME, w = 0;
                    for (uint32_t q = 0; q < nafree; q++) if (afree[q] < lo || afree[q] >= lo + n) afree[w++] = afree[q];
                    nafree = w;
                    lb[slot].f = lo; lb[slot].size = n;
                    ret = (void *)(uintptr_t)lo; got = n;
                    anon_used_update();
                    break;
                }
            }
        }
    }
    if (!ret && agrain == DC_VM_FRAME && afree && fown)   /* no free run: make one out of evictable pages */
        ret = carve_evict(n, &o), got = ret ? n : 0;
    if (ret) {
        carved += got;
        dc_vm_stats.anon_frames = abytes >> 16;
    }
    irq_restore(o);
    return ret;
}
int dc_vm_anon_uncarve(void *p) {
    for (int i = 0; i < NLOOSE; i++) if (lb[i].size && (uintptr_t)p == lb[i].f) {
        int o = irq_disable();
        for (uint32_t off = 0; off < lb[i].size; off += DC_VM_FRAME) afree[nafree++] = lb[i].f + off;
        carved -= lb[i].size; lb[i].size = 0;
        anon_used_update();
        irq_restore(o);
        return 1;
    }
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
    uint8_t *pst = agrain == DC_VM_FRAME ? calloc(size >> 16, 1) : NULL;   /* NULL = no tracking (1 MiB grain) */
    uint16_t *czh = agrain == DC_VM_FRAME ? calloc(size >> 16, 2) : NULL;
    uint32_t *fsa = agrain == DC_VM_FRAME && fown ? calloc(size >> 16, 16) : NULL;   /* file records: fsa, fsb, feo, fhs */
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->kind = K_ANON; r->pgsz = DC_VM_64K; r->prot = DC_VM_RW; r->cached = 1; r->apt = apt; r->pst = pst; r->czh = czh;
    if (fsa && pst) { r->fsa = fsa; r->fsb = fsa + (size >> 16); r->feo = fsa + 2 * (size >> 16); r->fhs = fsa + 3 * (size >> 16); } else free(fsa);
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
           " zero fill %lu us (%lu us per 64 KiB); misses: anon %lu direct %lu paged-resident %lu; carved %lu KiB in %d blocks;"
           " released %lu, frames high water %lu\n",
           (unsigned long)(p + p4), (unsigned long)kib, (unsigned long)p4, (unsigned long)dc_vm_stats.anon_frames_used,
           (unsigned long)dc_vm_stats.anon_frames, (unsigned long)(agrain >> 10), (unsigned long)dc_vm_stats.anon_dma_backed,
           (unsigned long)(dc_vm_stats.anon_zero_ns / 1000), (unsigned long)(kib ? dc_vm_stats.anon_zero_ns / 1000 * 64 / kib : 0),
           (unsigned long)dc_vm_stats.miss_anon, (unsigned long)dc_vm_stats.miss_direct,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)(carved >> 10), ncv,
           (unsigned long)dc_vm_stats.anon_released, (unsigned long)dc_vm_stats.anon_frames_hw);
    dc_vm_zram_report();
    dc_vm_census("report");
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
        if (sh == 16 && fdropped(r, page)) {             /* DMA source/target is a DROPPED file page: re-read it first */
            uint32_t sr; __asm__ volatile("stc sr, %0" : "=r"(sr));
            int blk = can_block(sr);
            if (blk || file_refill(r, page)) {
                dc_vm_stats.fatal++;
                dbglog(DBG_DEAD, "dc_vmem: FATAL dropped file page %08lx for DMA: %s (thread '%s')\n", (unsigned long)va,
                       blk ? "thread cannot block" : "re-read failed", thd_current ? thd_current->label : "?");
                arch_abort();
            }
        }
        int o = irq_disable();
        uint32_t had = r->apt[page], pa = anon_back(r, off, 1);
        if (!had && pa) dc_vm_stats.anon_dma_backed++;
        if (pa && fpin && sh == 16) fpin[fidx(pa)] = now_ms() | 1u;       /* DMA / P1 copy: not evictable for PIN_MS */
        if (pa && run) {                                 /* extend over following backed, physically adjacent pages */
            uint32_t n = pg - (off & (pg - 1));
            for (uint32_t q = page + 1; q < np && r->apt[q] == pa + (q - page) * pg; q++) { n += pg; if (fpin && sh == 16) fpin[fidx(r->apt[q])] = now_ms() | 1u; }
            *run = n;
        }
        irq_restore(o);
        if (!pa) {
            dc_vm_stats.fatal++;
            dbglog(DBG_DEAD, "dc_vmem: FATAL out of ANON frames (DMA to %08lx, thread '%s')\n", (unsigned long)va,
                   thd_current ? thd_current->label : "?");
            arch_abort();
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
void dc_vm_census(const char *tag);
void dc_vm_zram_report(void);
static int fatal_r(int reason, const char *why, uint32_t va, irq_context_t *ctx) {
    dc_vm_stats.fatal++;
    dc_vm_fatal_t *f = &dc_vm_last_fatal;
    f->reason = reason; f->why = why; f->va = va; f->page = va & ~(DC_VM_FRAME - 1);
    f->pc = ctx->pc; f->pr = ctx->pr; f->sr = ctx->sr;
    f->thread = thd_current ? thd_current->label : "?";
    if (dc_vm_fatal_hook && dc_vm_fatal_hook(f, ctx)) return 1;
    if (reason == DC_VM_F_NOFRAME) { dc_vm_zram_report(); dc_vm_census("fatal"); }
    for (int k = 0; k < 16; k++) {                       /* registers pointing into 64 KiB ANON pages: page state */
        region_t *q = find(ctx->r[k]);
        if (!q || q->kind != K_ANON || q->ashift != 16) continue;
        uint32_t pg = (ctx->r[k] - q->va) >> 16;
        dbglog(DBG_DEAD, "dc_vmem: r%d %08lx: page apt %08lx pst %u czh %u file %08lx/%08lx+%lx hash %08lx now %08lx |", k, (unsigned long)ctx->r[k],
               (unsigned long)q->apt[pg], q->pst ? q->pst[pg] : 9u, q->czh ? q->czh[pg] : 0u, q->fsa ? (unsigned long)q->fsa[pg] : 0ul,
               q->fsb ? (unsigned long)q->fsb[pg] : 0ul, q->feo ? (unsigned long)q->feo[pg] : 0ul, q->fhs ? (unsigned long)q->fhs[pg] : 0ul,
               q->apt[pg] ? (unsigned long)fhash(q->apt[pg] | 0x80000000u) : 0ul);
        if (q->apt[pg]) {                                /* words around the address (P1) */
            uint32_t a = ((ctx->r[k] - q->va) & 0xFFFCu) & ~0x1Fu;
            for (uint32_t w = 0; w < 16 && a + w * 4 < DC_VM_FRAME; w++) dbglog(DBG_DEAD, " %08lx", (unsigned long)*(volatile uint32_t *)(uintptr_t)((q->apt[pg] | 0x80000000u) + a + w * 4));
        }
        dbglog(DBG_DEAD, "\n");
    }
    dbglog(DBG_DEAD, "dc_vmem: file events (%lu, oldest first):", (unsigned long)fevn);
    for (uint32_t k = fevn > 64 ? fevn - 64 : 0; k < fevn; k++) dbglog(DBG_DEAD, " %08lx", (unsigned long)fev[k & 63]);
    dbglog(DBG_DEAD, "\n");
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
#ifdef DC_VM_FAULTLOG
volatile uint32_t dc_vm_fault_va;       /* test builds: faulting address of the thread fill in progress (dc_cold) */
#endif
static void pager_entry(fault_t *f) {
    region_t *r = &reg[f->region];
    uint32_t page = (f->va - r->va) / DC_VM_FRAME;
    tcg_t tg; tcg_save(&tg);
    mutex_lock(&pager_mtx);
#ifdef DC_VM_FAULTLOG
    dc_vm_fault_va = f->va;
#endif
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
    tcg_restore(&tg);
    register fault_t *a4 __asm__("r4") = f;
    __asm__ volatile("trapa %1" :: "r"(a4), "i"(VM_RESUME_TRAP) : "memory");
    for (;;) ;
}
/* ---- re-read of a DROPPED file page (thread context, may block) ----
 * Frames: the page's frame plus up to two scratch frames for the reader (window + inflate context, compressed input),
 * taken from the pool for the re-read only and given back at once. The publish re-checks the record: a page released
 * or rewritten (dc_vm_note_write) meanwhile keeps its new state and the frame goes back. 0 = page backed (or no longer
 * DROPPED), -1 = read failed / no frame. */
static int file_refill(region_t *r, uint32_t pg) {
    int rc = 0;
    tcg_t tg; tcg_save(&tg);
    mutex_lock(&refill_mtx);
    int o = irq_disable();
    if (!fdropped(r, pg)) { irq_restore(o); mutex_unlock(&refill_mtx); tcg_restore(&tg); return 0; }
    uint32_t sa = r->fsa[pg], sb = r->fsb[pg], eo = r->feo[pg];
    uint32_t f = anon_frame(), t1 = f ? anon_frame() : 0, t2 = t1 ? anon_frame() : 0;
    if (f) fown[fidx(f)] = NOWN;
    if (t1) fown[fidx(t1)] = NOWN;
    if (t2) fown[fidx(t2)] = NOWN;
    anon_used_update();
    irq_restore(o);
    uint64_t t0 = timer_ns_gettime64();
    if (!t2) rc = -1;
    else rc = refill_fn((void *)(uintptr_t)f, sa, sb, eo, (void *)(uintptr_t)t1, (void *)(uintptr_t)t2);
    uint32_t hv = rc ? 0 : fhash(f);
    if (!rc) dcache_wback_range(f, DC_VM_FRAME);          /* DMA readers of the page (dc_dma wbacks too) */
    uint64_t d = timer_ns_gettime64() - t0;
    o = irq_disable();
    if (t2) afree[nafree++] = t2 | 0x80000000u;
    if (t1) afree[nafree++] = t1 | 0x80000000u;
    if (!rc && fdropped(r, pg) && r->fsa[pg] == sa && r->feo[pg] == eo) {
        r->apt[pg] = f & 0x1FFFFFFFu;
        r->pst[pg] = PST_CLEAN;                          /* D=0 from the next miss: a store makes it DIRTIED */
        fown[fidx(f)] = ((uint32_t)(r - reg) << 16) | pg;
        fref[fidx(f)] = FR_REF | FR_RR;
        dc_vm_stats.anon_pages++;
        if (hv != r->fhs[pg]) {                          /* the re-read differs from what the read wrote: loader/format bug */
            fs.rr_bad++;
            if (fs.rr_bad <= 8) dbglog(DBG_ERROR, "dc_vmem: re-read MISMATCH page %08lx file %08lx/%08lx+%lx\n", (unsigned long)(r->va + (pg << 16)),
                                       (unsigned long)sa, (unsigned long)sb, (unsigned long)eo);
        }
        fs.rereads++; FEV(r, pg, 2); fs.rr_ns += d; if (d > fs.rr_max) fs.rr_max = d;
    } else {
        if (f) afree[nafree++] = f | 0x80000000u;
        if (rc) fs.rr_fail++;
    }
    anon_used_update();
    irq_restore(o);
    mutex_unlock(&refill_mtx);
    tcg_restore(&tg);
    return rc;
}
/* May the current thread block here (re-read)? Not with SR.BL, not on a no-block thread (the disc reader), not inside
 * an IRQ, and with interrupts masked only on the EE token holder (game DI: its native waits keep the token, so no other
 * game code runs; dc_ps2k_thread.c). */
extern kthread_t *volatile dc_ee_run_k __attribute__((weak));
static int can_block(uint32_t sr) {
    if (sr & 0x10000000u) return DC_VM_F_BL;
    if (is_noblock()) return DC_VM_F_NOBLOCK;
    if ((sr & 0xF0u) && !(&dc_ee_run_k && thd_current && thd_current == dc_ee_run_k)) return DC_VM_F_MASKED;
    return 0;
}
static void anon_pager_entry(fault_t *f) {
    region_t *r = &reg[f->region];
    if (file_refill(r, (f->va - r->va) >> 16)) fatal_r(DC_VM_F_FILL, "re-read of a dropped file page failed", f->va, &f->ctx);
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
        else if (r->ashift == 16 && fdropped(r, off >> 16)) {   /* DROPPED file page: re-read in the thread's context */
            int blk = ctx->sr & 0x10000000u ? DC_VM_F_BL : is_noblock() ? DC_VM_F_NOBLOCK
                    : (ctx->sr & 0xF0u) && !(&dc_ee_run_k && thd_current && thd_current == dc_ee_run_k) ? DC_VM_F_MASKED : 0;
            if (blk) { fatal_r(blk, "dropped file page touched where the thread cannot block", va, ctx); return; }
            fault_t *f = NULL;
            for (int k = 0; k < NFAULT; k++) if (!faults[k].used) { f = &faults[k]; break; }
            if (!f) { fatal_r(DC_VM_F_NFAULT, "too many concurrent page faults", va, ctx); return; }
            memcpy(&f->ctx, ctx, sizeof *ctx);
            f->va = va; f->region = (int16_t)(r - reg); f->used = 1;
            ctx->pc = (uint32_t)(uintptr_t)anon_pager_entry;
            ctx->r[4] = (uint32_t)(uintptr_t)f;
            ctx->pr = 0;
            ctx->r[15] = (ctx->r[15] - 32) & ~7u;
            ctx->fpscr = pager_fpscr;
            return;
        }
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


/* ---- file-read tracking and census (docs/MEMORY_FIT.md sections 17, 19) ----
 * dc_vm_note_file(va, len, sa, sb, eoff): the loader (cri_adxf_dc.c) finished a file read into [va, va+len); byte va + k
 * is byte eoff + k of the file's content. Every backed 64 KiB ANON page wholly inside the range is CLEAN: its UTLB entry
 * is loaded with D=0, so the first store raises an initial-page-write exception (iwrite) that marks it DIRTIED. With
 * sa != 0 the page also gets a file record {sa, sb, offset of the page}: under frame pressure it is dropped instead of
 * compressed and re-read through the registered refill function on its next touch. Partially covered pages lose any
 * record (dc_vm_note_write at the read's start). */
uint32_t dc_vm_clean_notes, dc_vm_dirtied;
void dc_vm_set_refill(dc_vm_refill_fn fn) { refill_fn = fn; }
void dc_vm_note_file(uint32_t va, uint32_t len, uint32_t sa, uint32_t sb, uint32_t eoff) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->pst || r->ashift != 16 || !len) return;
    uint32_t lo = (va - r->va + 0xFFFFu) & ~0xFFFFu, hi = va - r->va + len;
    if (hi > r->size) hi = r->size;
    hi &= ~0xFFFFu;
    int n = 0;
    for (uint32_t off = lo; off < hi; off += DC_VM_FRAME) {   /* IRQs off per page (the hash takes about 0.3 ms) */
        uint32_t pg = off >> 16;
        int o = irq_disable();
        if (r->apt[pg]) {
            zr_unkeep(r, pg);                            /* the read rewrote it: a retained copy is stale */
            if (r->pst[pg] != PST_CLEAN) { r->pst[pg] = PST_CLEAN; n++; }
            if (r->fsa) {
                if (sa && refill_fn) { r->fsa[pg] = sa; r->fsb[pg] = sb; r->feo[pg] = eoff + (off - (va - r->va)); r->fhs[pg] = fhash(r->apt[pg] | 0x80000000u); }
                else fforget(r, pg);
            }
        }
        irq_restore(o);
    }
    if (n) { dc_vm_flush(); dc_vm_clean_notes += n; }
}
/* dc_vm_note_write(va, len): a writer that raises no TLB exception (GD-ROM DMA to physical pages) or a file read will
 * store into [va, va+len). Every page it touches stops being file-backed: a DROPPED page wholly inside is forgotten (its
 * bytes are all rewritten; it reads as zero until then), one partly inside is re-read first (blocking; caller's thread),
 * a resident CLEAN page loses its record and class. Called before the transfer starts. */
void dc_vm_note_write(uint32_t va, uint32_t len) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->fsa || r->ashift != 16 || !len) return;
    uint32_t a = va - r->va, b = a + len;
    if (b > r->size || b < a) b = r->size;
    int flush = 0;
    for (uint32_t off = a & ~0xFFFFu; off < b; off += DC_VM_FRAME) {
        uint32_t pg = off >> 16;
        int whole = off >= a && off + DC_VM_FRAME <= b;
        if (!r->fsa[pg]) continue;
        if (fdropped(r, pg) && !whole) {
            uint32_t sr; __asm__ volatile("stc sr, %0" : "=r"(sr));
            if (can_block(sr) || file_refill(r, pg)) {
                dbglog(DBG_DEAD, "dc_vmem: FATAL dropped file page %08lx partly rewritten by a transfer: %s (thread '%s')\n",
                       (unsigned long)(r->va + off), can_block(sr) ? "thread cannot block" : "re-read failed", thd_current ? thd_current->label : "?");
                dc_vm_stats.fatal++;
                arch_abort();
            }
            fs.prefill++;
        }
        int o = irq_disable();
        if (r->fsa[pg]) {
            fforget(r, pg);
            if (r->apt[pg] && (r->pst[pg] == PST_CLEAN || r->pst[pg] == PST_TEX)) { r->pst[pg] = PST_NONE; flush = 1; }
        }
        irq_restore(o);
    }
    if (flush) dc_vm_flush();
}
/* Always on: one line every 2 s while the ANON store works ("anon: rate ..."): compressed stores / restores, file page
 * drops / re-reads per second and the CPU time they took (cumulative counters, window deltas). */
static void *anon_rate(void *a) {
    (void)a;
    uint32_t l_st = 0, l_rs = 0, l_dr = 0, l_rr = 0;
    uint64_t l_cpu = 0, l_rns = 0, t0 = timer_ms_gettime64();
    for (;;) {
        thd_sleep(2000);
        uint64_t t1 = timer_ms_gettime64(), cpu = zs.cns + zs.rns + zs.dns, rns = fs.rr_ns;
        uint32_t st = zs.stored, rs = zs.restored, dr = fs.drops, rr = fs.rereads, ms = (uint32_t)(t1 - t0);
        if (ms && (st != l_st || rs != l_rs || dr != l_dr || rr != l_rr)) {
            unsigned fp = 0, fd = 0, nz = 0;
            for (unsigned i = 0; i < zn; i++) if (fown[i] != NOWN && (fref[i] & FR_NZ)) nz++;
            for (int i = 0; i < nreg; i++) {
                region_t *r = &reg[i];
                int dup = 0;
                for (int k = 0; k < i; k++) if (reg[k].fsa == r->fsa) dup = 1;
                if (dup || r->kind != K_ANON || !r->fsa) continue;
                for (uint32_t pg = 0; pg < r->size >> 16; pg++) if (r->fsa[pg]) { if (r->apt[pg]) fp++; else fd++; }
            }
            uint32_t zms = (uint32_t)((cpu - l_cpu) / 1000000u), rms = (uint32_t)((rns - l_rns) / 1000000u);
            printf("anon: rate st %lu rs %lu drop %lu reread %lu /s (%lu/%lu/%lu/%lu in %lu ms) cpu %lu ms/s (zram %lu ms, reread %lu ms,"
                   " max reread %lu ms) | file pages %u resident %u dropped, frames free %lu, reread fail %lu bad %lu, written %lu | kept %lu (%lu KiB) clean re-evictions %lu changed %lu | store %lu pages %lu KiB in %lu zframes, nz %u\n",
                   (unsigned long)((st - l_st) * 1000u / ms), (unsigned long)((rs - l_rs) * 1000u / ms), (unsigned long)((dr - l_dr) * 1000u / ms),
                   (unsigned long)((rr - l_rr) * 1000u / ms), (unsigned long)(st - l_st), (unsigned long)(rs - l_rs), (unsigned long)(dr - l_dr),
                   (unsigned long)(rr - l_rr), (unsigned long)ms, (unsigned long)((zms + rms) * 1000u / ms), (unsigned long)zms, (unsigned long)rms,
                   (unsigned long)(fs.rr_max / 1000000u), fp, fd, (unsigned long)((abytes - aused) / DC_VM_FRAME + nafree), (unsigned long)fs.rr_fail, (unsigned long)fs.rr_bad, (unsigned long)fs.hashmiss,
                   (unsigned long)zs.kcur, (unsigned long)(zs.kbytes >> 10), (unsigned long)zs.khit, (unsigned long)zs.kmiss,
                   (unsigned long)zs.pcur, (unsigned long)(zs.bytes >> 10), (unsigned long)dc_zr_frames(), nz);
            l_st = st; l_rs = rs; l_dr = dr; l_rr = rr;
        }
        l_cpu = cpu; l_rns = rns; t0 = t1;
    }
    return NULL;
}
/* dc_vm_note_consumed(va, len): the GS emulation loaded [va, va+len) into VRAM (native texture leaf) and will not read it
 * again except for the 64-byte fingerprint at its ends; backed pages wholly inside become TEX (D=0 from the next miss on; a later store makes them DIRTIED). Census class only. */
uint32_t dc_vm_tex_notes;
void dc_vm_note_consumed(uint32_t va, uint32_t len) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->pst || r->ashift != 16 || !len) return;
    uint32_t lo = (va - r->va + 0xFFFFu) & ~0xFFFFu, hi = va - r->va + len;
    if (hi > r->size) hi = r->size;
    hi &= ~0xFFFFu;
    for (uint32_t off = lo; off < hi; off += DC_VM_FRAME)
        if (r->apt[off >> 16] && (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_NONE)) { r->pst[off >> 16] = PST_TEX; dc_vm_tex_notes++; }
}
static void iwrite(irq_t code, irq_context_t *ctx, void *data) {
    (void)code; (void)data;
    uint32_t va = TEA;
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->pst || r->ashift != 16) { fatal_r(DC_VM_F_OUTSIDE, "initial page write outside tracked ANON", va, ctx); return; }
    uint32_t off = va - r->va;
    if (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_TEX) { r->pst[off >> 16] = PST_DIRTIED; dc_vm_dirtied++; }
    fforget(r, off >> 16);                               /* written: no longer what the file gave */
    if (fref && r->apt[off >> 16] && (fref[fidx(r->apt[off >> 16])] & FR_NZ)) { fref[fidx(r->apt[off >> 16])] &= ~FR_NZ; zs.nzwrite++; }
    tlb_flush_dyn();                                     /* drops the D=0 entry; the retry misses and reloads with D=1 */
}
/* "census <tag>: ..." one line: backed 64 KiB pages by class, and per 1 MiB of PS2 address space: clean/dirtied/other */
void dc_vm_census(const char *tag) {
    unsigned tot[4] = {0, 0, 0, 0}, mb[32][4];
    memset(mb, 0, sizeof mb);
    for (int i = 0; i < nreg; i++) {
        region_t *r = &reg[i];
        if (r->kind != K_ANON || r->ashift != 16 || !r->pst || (r->va >> 20) < 8) continue;
        int dup = 0;
        for (int k = 0; k < i; k++) if (reg[k].apt == r->apt) dup = 1;
        if (dup) continue;
        for (uint32_t pg = 0; pg < r->size >> 16; pg++) if (r->apt[pg]) {
            unsigned c = r->pst[pg], m = ((r->va + (pg << 16)) >> 20) - 8;
            tot[c]++; if (m < 32) mb[m][c]++;
        }
    }
    printf("census %s: backed %u = other %u + clean %u + tex %u + dirtied %u (frames in use %lu, clean notes %lu, dirtied %lu) MiB(o/c/d/t):",
           tag, tot[0] + tot[1] + tot[2] + tot[3], tot[0], tot[1], tot[3], tot[2], (unsigned long)dc_vm_stats.anon_frames_used,
           (unsigned long)dc_vm_clean_notes, (unsigned long)dc_vm_dirtied);
    for (int m = 0; m < 24; m++) if (mb[m][0] + mb[m][1] + mb[m][2] + mb[m][3]) printf(" %d:%u/%u/%u/%u", m + 8, mb[m][0], mb[m][1], mb[m][2], mb[m][3]);
    printf("\n");
    /* per PS2 heap (descriptors D_00877280: +0 base, +4 size), backed pages: other/clean/tex/dirtied, zN pages in the compressed store, nzN resident pages refused by the codec */
    static const char *const hn[12] = { "HSM", "STATIC", "MESSAGE", "PLAYER", "CSD", "PARTICLE", "AREA1", "AREA2", "AREA3", "AREA4", "TEMP_SMALL", "TEMP" };
    printf("census %s heaps:", tag);
    for (int h = 0; h < 12; h++) {
        uint32_t d[2] = {0, 0};
        for (int k = 0; k < 2; k++) { uint32_t pa; if (dc_vm_anon_peek(0x877280u + h * 0x30 + k * 4, &pa) == 1) d[k] = *(volatile uint32_t *)(0x80000000u | pa); }
        unsigned c[4] = {0, 0, 0, 0}, z = 0, nz = 0;
        for (int i = 0; i < nreg && d[1]; i++) {
            region_t *r = &reg[i];
            int dup = 0;
            for (int k = 0; k < i; k++) if (reg[k].apt == r->apt) dup = 1;
            if (dup || r->kind != K_ANON || r->ashift != 16 || !r->pst) continue;
            for (uint32_t pg = 0; pg < r->size >> 16; pg++) {
                uint32_t pv = r->va + (pg << 16);
                if (pv + 0xFFFFu < d[0] || pv >= d[0] + d[1]) continue;
                if (r->apt[pg]) { c[r->pst[pg]]++; if (fref && (fref[fidx(r->apt[pg])] & FR_NZ)) nz++; }
                else if (r->czh && r->czh[pg]) z++;
            }
        }
        if (c[0] + c[1] + c[2] + c[3] + z) printf(" %s %u/%u/%u/%u z%u nz%u", hn[h], c[0], c[1], c[3], c[2], z, nz);
    }
    printf("\n");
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
    irq_set_handler(EXC_INITIAL_PAGE_WRITE, iwrite, NULL);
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
