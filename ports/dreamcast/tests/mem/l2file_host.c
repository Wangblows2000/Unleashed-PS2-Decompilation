/* Host test of the L2 slot bookkeeping (src/mem/dc_cold.c).  TEST ONLY.
 * tests/mem/l2policy_host.sh cuts the tables, l2_due, l2_write, l2_lend .. dc_cold_file_put, grow / release / release_span and
 * ph_idle / ph_trade out of dc_cold.c into build-mem/l2file_body.inc.  A 64 KiB page is modelled by one tag word (its
 * identity).  Every page copy and every IRQ unmask is a preemption point where the other threads of the console run (each at
 * most once at a time, as there): the pager (evict, L2 copy, else disc), the reporter (stage start: pins, lend; play_hot trades; play end: take back,
 * unpin), the texture backend (grow, release, span), file pages (put / get), with random corrupt VRAM words.
 * Invariants, checked whenever IRQs are on: an l2_of entry names an existing slot that holds that page, with that page's bytes and not
 * lent; a head slot holding its page is named by l2_of (else the slot is lost); no page in two slots unless one is busy; a busy count never
 * exceeds the running copies; nothing is written to or read from freed or lent VRAM; a page-in never delivers another
 * page's bytes.  At the end of a seed: no busy slot, and after one more eviction every head page is back in its slot. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef void *pvr_ptr_t;
#define DC_OVL_VA 0x60000000u
#define DC_OVL_L2KEY 256u                                  /* src/platform/dc_overlay.h */
#define DC_OVL_MAXPG 32u
#define DC_OVL_VSIZE 0x01000000u
#define DC_VM_FRAME 65536u
#define DC_VM_PART 4096u
#define DC_VM_FILL_PART 1
#define DCP_COLD 0
#define dc_perf_add(a, b) ((void)(b))
#define timer_us_gettime64() 0ull
#define DC_STAT_NS() 0ull
#define DC_CRUMB(a, b, c) ((void)0)
void dc_cold_frame_put(void *dst, uint32_t key);          /* dc_cold.h */
enum { DCV_L2, DCV_L2RD, DCV_N };                         /* src/platform/dc_hwwatch.h */
static uint32_t dc_perf_vf[DCV_N];
#define DC_PVRMEM_TOP(n) vm_alloc()
#pragma GCC diagnostic ignored "-Waddress"
#define DC_PVRMEM_CODE(n) vm_alloc()
static uint64_t host_ms;
static uint64_t timer_ms_gettime64(void) { return host_ms += 100; }
static uint32_t dc_pvrmem_other_peak(uint32_t *now) { *now = 0; return 0; }
static void dc_pvrmem_not_code(void *p) { (void)p; }
static uint32_t n_nowcode, zgive, n_zgive;                /* zgive: the compressed store has so many idle frames */
static void dc_pvrmem_is_code(void *p) { (void)p; n_nowcode++; }
static int irq_off, fails, depth;
static uint32_t rng = 1;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
#define FAIL(...) do { if (fails++ < 20) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static void preempt(void);
static int irq_disable(void) { int o = irq_off; irq_off = 1; return o; }
static void (*on_unmask)(void);                          /* policy(): another thread at the next unmask, once */
static void irq_restore(int o) { irq_off = o; if (!o && on_unmask) { void (*f)(void) = on_unmask; on_unmask = NULL; f(); } if (!o) preempt(); }
/* fake addresses, never dereferenced: VRAM blocks, the frame pool, the .cold window */
#define NBLK 160u
#define VBASE 0x05000000u
#define VPITCH DC_VM_FRAME
#define FBASE 0x0C000000u
#define NFR 16u
#define PINMAX 11u
static uint32_t cold_lo = 0x20000000u, cold_hi = 0x20000000u + 60u * DC_VM_FRAME;
#define NPG 60u
#define NOV 12u                                           /* pages of the enemy overlay: keys DC_OVL_L2KEY .. */
static uint32_t pva(uint32_t pg) { return pg < DC_OVL_L2KEY ? cold_lo + pg * DC_VM_FRAME : DC_OVL_VA + (pg - DC_OVL_L2KEY) * DC_VM_FRAME; }
static uint32_t vpg(uint32_t va) { return va - DC_OVL_VA < DC_OVL_VSIZE ? DC_OVL_L2KEY + (va - DC_OVL_VA) / DC_VM_FRAME : (va - cold_lo) / DC_VM_FRAME; }
static uint16_t fhave[NFR];                               /* the frame's valid 4 KiB parts; ftg counts once it is whole */
static uint32_t vtag[NBLK], ftg[NFR], fpg[NFR];          /* contents; frame -> page (as the pager knows it) */
static uint8_t vused[NBLK], vlent[NBLK], fpinned[NFR];
static uint32_t file_src;                                 /* tag of the file page being put (src = &file_src) */
static uint32_t vram_cap;
static unsigned nblk_used;
static pvr_ptr_t vm_alloc(void) {
    if (nblk_used >= vram_cap) return NULL;
    for (uint32_t i = NBLK; i-- > 0; ) if (!vused[i]) { vused[i] = 1; vtag[i] = 0xDEAD0000u | i; nblk_used++; return (void *)(uintptr_t)(VBASE + i * VPITCH); }
    return NULL;
}
uint32_t dc_zvram_give(void) { if (!zgive) return 0; zgive--; const uint32_t a = (uint32_t)(uintptr_t)vm_alloc(); n_zgive += a != 0; return a; }
static uint32_t blk(const void *p) { uint32_t a = (uint32_t)(uintptr_t)p - VBASE; if (a % VPITCH || a / VPITCH >= NBLK) { FAIL("bad VRAM address %p", p); return 0; } return a / VPITCH; }
static void pvr_mem_free(void *p) { uint32_t b = blk(p); if (!vused[b]) FAIL("double free"); vused[b] = 0; vtag[b] = 0xF4EE0000u; nblk_used--; }
/* the real dc_pvrmem_span on the holes between the blocks in use */
static uint32_t fxa[NBLK], fxn[NBLK]; static unsigned nfx;
#define dc_pvrmem_span pvrspan
#include "pvrspan_body.inc"
#undef dc_pvrmem_span
static unsigned dc_pvrmem_span(uint32_t bytes, uint32_t size, const uint32_t *at, const uint32_t *use, unsigned n, unsigned *first) {
    nfx = 0;
    for (uint32_t i = 0; i < NBLK; i++) if (!vused[i]) { if (i && !vused[i - 1]) fxn[nfx - 1] += VPITCH; else { fxa[nfx] = VBASE + i * VPITCH; fxn[nfx++] = VPITCH; } }
    return pvrspan(bytes, size, at, use, n, first);
}
static uint32_t src_tag(const void *p) {
    uintptr_t a = (uintptr_t)p;
    if (p == &file_src) return file_src;
    if (a >= FBASE && a < FBASE + NFR * DC_VM_FRAME) { const uint32_t k = (uint32_t)(a - FBASE) / DC_VM_FRAME; if (fhave[k] != 0xFFFF) FAIL("copy of frame %u, parts %04x of it", k, fhave[k]); return ftg[k]; }
    if (a >= cold_lo && a < cold_hi) {                    /* a virtual address: the page must be pinned in a frame */
        uint32_t pg = (uint32_t)(a - cold_lo) / DC_VM_FRAME;
        for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == pg) { if (!fpinned[k] || fhave[k] != 0xFFFF) FAIL("copy of page %u, not pinned or not whole (%04x)", pg, fhave[k]); return ftg[k]; }
        FAIL("copy of page %u, not in a frame", pg);
        return 0;
    }
    FAIL("copy from %p", p);
    return 0;
}
static void vram_put(void *dst, const void *src) {
    uint32_t t = src_tag(src), b = blk(dst);
    vtag[b] = 0xBAD00000u;                                /* half written */
    preempt();
    if (!vused[b] || vlent[b]) FAIL("VRAM written while freed / lent");
    if (src_tag(src) != t) FAIL("the source changed during the copy");
    vtag[b] = t;
}
static int misread;                                       /* the next reads of VRAM that come back wrong, the slot itself is good */
static uint32_t rd_tag(uint32_t t) { return misread ? misread--, t ^ 0x40000000u : t; }
static uint32_t vram_move(void *dst, const void *src) {   /* slot -> slot (l2_move); the sum of what was read */
    uint32_t b = blk(src), t = vtag[b], d = blk(dst);
    vtag[d] = 0xBAD00000u;
    preempt();
    if (!vused[b] || vlent[b] || vtag[b] != t) FAIL("the slot changed during its move");
    if (!vused[d] || vlent[d]) FAIL("move into a slot freed / lent");
    return vtag[d] = rd_tag(t);
}
static uint32_t sum64k(const void *p) { return src_tag(p); }
static uint32_t sum_part(const void *p) { return src_tag((const void *)((uintptr_t)p & ~(uintptr_t)(DC_VM_FRAME - 1))); }
static uint32_t sum_join(uint32_t s, uint32_t part) { (void)s; return part; }
#define PTAG(pg) (0x1000u + (pg))
static uint16_t pg_sum[NPG * 16]; static uint32_t pg_nsum;   /* a part's sum is its page's tag; 0 pages: no COLDSUM.BIN, whole copies */
static uint32_t page_sum(uint32_t pg) { return PTAG(pg); }
static uint32_t l2_copy_part(void *dst, const void *src) {
    const uint32_t so = ((uint32_t)(uintptr_t)src - VBASE) % VPITCH, b = blk((const uint8_t *)src - so), t = vtag[b], o = (uint32_t)((uintptr_t)dst - FBASE);
    if (so % DC_VM_PART || so != o % DC_VM_FRAME) FAIL("part at %x copied to %x", so, o);
    preempt();
    if (!vused[b] || vlent[b]) FAIL("VRAM read while freed / lent");
    if (vtag[b] != t) FAIL("slot rewritten during a read of a part");
    ftg[o / DC_VM_FRAME] = rd_tag(t);
    return (ftg[o / DC_VM_FRAME] ^ ftg[o / DC_VM_FRAME] >> 16) & 0xFFFFu;
}
static int cold_part(void *frame, uint32_t va, int last);
static uint32_t n_part, n_fillup, n_orphan, n_gone;
static int fpart(uint32_t k, uint32_t j) {                /* dc_vmem.c part_fill */
    if (fhave[k] >> j & 1u) return 1;
    if (cold_part((void *)(uintptr_t)(FBASE + k * DC_VM_FRAME), pva(fpg[k]) + j * DC_VM_PART, (fhave[k] | 1u << j) == 0xFFFF)) return 0;
    if (ftg[k] != PTAG(fpg[k])) FAIL("part %u of page %u delivered %08x", j, fpg[k], ftg[k]);
    fhave[k] |= (uint16_t)(1u << j); n_part++;
    return 1;
}
static void dc_vm_whole(uint32_t va) {
    for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == vpg(va) && fhave[k] != 0xFFFF) {
        for (uint32_t j = 0; j < 16; j++) { int o = irq_disable(), ok = fpg[k] == vpg(va) && fpart(k, j); irq_restore(o); if (!ok) return; }
        n_fillup++;
        return;
    }
}
static uint32_t l2_copy_sum(void *dst, const void *src) {
    uint32_t b = blk(src), t = vtag[b];
    preempt();
    if (!vused[b] || vlent[b]) FAIL("VRAM read while freed / lent");
    if (vtag[b] != t) FAIL("slot rewritten during a read");
    t = rd_tag(t);
    if ((uintptr_t)dst == (uintptr_t)&file_src) file_src = t;
    else ftg[((uintptr_t)dst - FBASE) / DC_VM_FRAME] = t;
    return t;
}
static int dc_vm_zr_lend(uint32_t a) { preempt(); if (rnd(10) == 0) return 0; uint32_t b = blk((void *)(uintptr_t)a); if (vlent[b]) FAIL("lent twice"); vlent[b] = 1; vtag[b] = 0x2F2F2F2Fu; return 1; }
static int dc_vm_zr_reclaim(uint32_t a) { if (rnd(3) == 0) return 0; uint32_t b = blk((void *)(uintptr_t)a); if (!vlent[b]) FAIL("reclaim of a slot not lent"); vlent[b] = 0; preempt(); return 1; }
#define EP_FLIPS 4u
static uint32_t ps_n, ps_gen, ep_gen[2];
static void dc_vm_flush(void) {}
static uint32_t dc_vm_tlb_gen(void) { return 1; }
static uint32_t cool_rot;
static uint32_t dc_vm_pin_cool(unsigned cool, unsigned skip) {
    for (uint32_t k = 0, n = 0; k < NFR; k++) { uint32_t f = (k + cool_rot) % NFR; if (fpinned[f] && fpg[f] != 0xFFFFFFFFu && n++ == skip) return pva(fpg[f]); }
    return 0;
}
static uint32_t dc_vm_pin_old(uint32_t gen, unsigned skip) { return gen ? dc_vm_pin_cool(0, skip) : 0; }
static unsigned npin(void) { unsigned n = 0; for (uint32_t k = 0; k < NFR; k++) n += fpinned[k]; return n; }
static uint32_t n_vu;                                     /* trades that gave up a page of VU1 microcode */
static int dc_vm_pin(uint32_t va, uint32_t size, int on) {
    uint32_t pg = vpg(va);
    (void)size;
    if (on) dc_vm_whole(va);
    for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == pg) {
        if (on && fhave[k] != 0xFFFF) return 0;
        if (on && !fpinned[k] && npin() >= PINMAX) return 0;
        int c = fpinned[k] != on; fpinned[k] = (uint8_t)on; return on ? 1 : c;
    }
    return 0;
}
static void play_count(uint32_t pg) { (void)pg; }
static void pl_add(uint32_t pg, uint32_t va) { (void)pg; (void)va; }
static int qprintf(const char *f, ...) { (void)f; return 0; }
#define printf qprintf
/* next_keep / next_poll: the frame taken, the read queued, its end */
enum { DC_DISC_REQ_IDLE = 0, DC_DISC_REQ_QUEUED, DC_DISC_REQ_BUSY, DC_DISC_REQ_OK, DC_DISC_REQ_ERR };
typedef struct { volatile int state; } dc_disc_req;
static int cold_file, in_pager;
static uint32_t n_read;
static void *dc_vm_frame_take(void (*out)(void *)) {
    if (in_pager) return NULL;                            /* the pager lock: here the caller gives up instead of waiting */
    uint32_t k = 0;
    while (k < NFR && (fpinned[k] || fpg[k] == 0xFFFFFFFFu)) k++;
    if (k == NFR) return NULL;
    void *f = (void *)(uintptr_t)(FBASE + k * DC_VM_FRAME);
    in_pager = 1; fpg[k] = 0xFFFFFFFFu; out(f); in_pager = 0;
    fpinned[k] = 1;                                       /* busy: no page-in takes it */
    return f;
}
static void dc_vm_frame_give(void *f) { fpinned[((uintptr_t)f - FBASE) / DC_VM_FRAME] = 0; }
static int dc_vm_resident(uint32_t va) { for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == vpg(va)) return 1; return 0; }
static int dc_lzp_page_submit(const int *f, uint32_t pg, void *fr, dc_disc_req *r) { (void)f; (void)pg; (void)fr; r->state = DC_DISC_REQ_QUEUED; n_read++; return 0; }
static void disc_put(uint32_t pg, void *f);
static int dc_lzp_page_finish(uint32_t pg, void *fr) { ftg[((uintptr_t)fr - FBASE) / DC_VM_FRAME] = 0x1000u + pg; disc_put(pg, fr); fhave[((uintptr_t)fr - FBASE) / DC_VM_FRAME] = 0xFFFF; ftg[((uintptr_t)fr - FBASE) / DC_VM_FRAME] = 0x1000u + pg; return 1; }
static uint32_t ov_on, n_ovread, n_ovpk;                  /* the overlay's pages are swept too (run); its reads ahead; page-ins from its packed copies */
static unsigned dc_overlay_pages(uint32_t *key) { *key = DC_OVL_L2KEY; return ov_on; }
static uint32_t dc_overlay_packed(uint32_t k) { const uint32_t p = k - DC_OVL_L2KEY; return p >= NOV || p % 7 == 5 ? 0 : 15 + p * 5 % 15; }
static int dc_overlay_page_submit(uint32_t k, void *d, dc_disc_req *r) { (void)d; if (k - DC_OVL_L2KEY >= NOV) return -1; r->state = DC_DISC_REQ_QUEUED; n_read++; n_ovread++; return 0; }
static int dc_overlay_page_ok(uint32_t k, void *d) { return dc_lzp_page_finish(k, d); }
static int dc_overlay_unpack(uint32_t k, void *d);
static uint32_t listed;                                   /* src/mem/dc_fileorder.c: this entry is in the stage's list */
static int fo_find(uint32_t sa, uint32_t eo) { (void)eo; return sa && sa == listed ? 0 : -1; }
/* packed pages (dc_coldpk.h): every 4 KiB unit of VRAM carries (page, unit of the page) */
static uint32_t utag[NBLK][16], c_tag, n_pkget, n_pkbad;
static uint8_t fbadu[NFR];
static uint32_t dc_lzp_packed(uint32_t pg) { return pg >= NPG || pg % 13 == 5 ? 0 : 15 + pg * 7 % 15; }
static uint32_t psct(uint32_t pg) { return pg < DC_OVL_L2KEY ? dc_lzp_packed(pg) : dc_overlay_packed(pg); }
static uint32_t uat(const void *p, uint32_t *u) { const uint32_t a = (uint32_t)(uintptr_t)p - VBASE; *u = a / 4096 % 16; if (a / VPITCH >= NBLK) { FAIL("bad unit %p", p); return 0; } return a / VPITCH; }
static uint32_t fru(const void *p, uint32_t pg) { return ((uint32_t)((uintptr_t)p - FBASE) % DC_VM_FRAME - (DC_VM_FRAME - psct(pg) * 2048)) / 4096; }
static void vram_put_n(uint8_t *d, const uint8_t *s, uint32_t n) {
    uint32_t u; const uint32_t b = uat(d, &u); const uintptr_t a = (uintptr_t)s;
    (void)n;
    if (!vused[b]) FAIL("packed unit written to a free block");
    if (a >= FBASE && a < FBASE + NFR * DC_VM_FRAME) {
        const uint32_t pg = ftg[(a - FBASE) / DC_VM_FRAME] - 0x1000u;
        utag[b][u] = 0; preempt();
        if (!vused[b]) FAIL("block freed under a put");
        utag[b][u] = pg * 32 + 1 + fru(s, pg);
    } else utag[b][u] = c_tag;
}
static uint32_t rd_pg;
static void dc_vram_rd_lines(void *d, const void *s, uint32_t lines) {
    uint32_t u; const uint32_t b = uat(s, &u); const uintptr_t a = (uintptr_t)d;
    (void)lines;
    if (!vused[b]) FAIL("packed unit read from a free block");
    if (a >= FBASE && a < FBASE + NFR * DC_VM_FRAME) { if (utag[b][u] != rd_pg * 32 + 1 + fru(d, rd_pg)) fbadu[(a - FBASE) / DC_VM_FRAME] = 1; }
    else c_tag = utag[b][u];
}
static int dc_lzp_page_unpack(uint32_t pg, void *f) { const uint32_t k = (uint32_t)((uintptr_t)f - FBASE) / DC_VM_FRAME; ftg[k] = fbadu[k] ? 0xBADu : 0x1000u + pg; return 1; }
static int dc_overlay_unpack(uint32_t k, void *f) { const uint32_t b = fbadu[((uintptr_t)f - FBASE) / DC_VM_FRAME]; dc_lzp_page_unpack(k, f); n_pkbad += b; n_ovpk += !b; return b ? -1 : 0; }
static int dc_vm_resident(uint32_t va);
#include "l2file_body.inc"
static void fk_zero(void) { memset(fkey, 0, sizeof fkey); memset(fk_head, 0, sizeof fk_head); memset(fk_next, 0, sizeof fk_next); }   /* no key has a name (the game never does this) */
static void disc_put(uint32_t pg, void *f) { if ((pg < pg_nsum || pg >= DC_OVL_L2KEY) && pg_nsum && psct(pg)) pk_put(pg, (uint8_t *)f + DC_VM_FRAME - psct(pg) * 2048, psct(pg) * 2048); }
#undef printf
static uint16_t ftag_s[NFR];
static int in_rep, in_tex, in_file, in_next, playing, corrupt_on;
static uint32_t n_out, n_give, n_yield, n_step, n_home, n_trade, n_corrupt, n_spare, n_vic;
#define FTAG(sa) (0x700000u + (sa))
static void check(const char *w) {
    uint32_t nv = 0, copies = 0;
    for (uint32_t pg = 0; pg < FK_BASE + FK_N; pg++) {
        uint32_t s = l2_of[pg];
        if (!s) continue;
        s--;
        if (s >= L2_MAX || !l2s[s]) { FAIL("%s: l2_of[%u] names slot %u: no block", w, pg, s); continue; }
        if (l2_page[s] != pg) FAIL("%s: l2_of[%u] names slot %u, which holds %u", w, pg, s, l2_page[s]);
        uint32_t b = blk(l2s[s]), want = pg < FK_BASE ? PTAG(pg) : FTAG(fkey[pg - FK_BASE].sa);
        if (vlent[b] || (s < 32 && (l2_lent >> s & 1u))) FAIL("%s: l2_of[%u] names lent slot %u", w, pg, s);
        if (vtag[b] != want && vtag[b] != 0xC0220000u) FAIL("%s: slot %u for page %u holds %08x", w, s, pg, vtag[b]);
    }
    for (uint32_t s = 0; s < L2_MAX; s++) {
        if (l2_hurt[s] > 1) { if (l2_busy[s] != 1 || l2_page[s] != 0xFFFF) FAIL("%s: retired slot %u in use", w, s); continue; }
        copies += l2_busy[s];
        if (l2_busy[s] > 5) FAIL("%s: slot %u busy %u", w, s, l2_busy[s]);
        if (s >= L2_HEAD) nv += l2s[s] != NULL;
        if (!l2s[s] && (l2_page[s] != 0xFFFF || l2_busy[s])) FAIL("%s: slot %u without a block holds %u busy %u", w, s, l2_page[s], l2_busy[s]);
        if (l2_page[s] == 0xFFFF) continue;
        if (s < L2_HEAD && l2_page[s] != s) FAIL("%s: head slot %u holds %u", w, s, l2_page[s]);
        if (l2_of[l2_page[s]] != s + 1) { n_spare++; if (s < L2_HEAD || !in_pager) FAIL("%s: slot %u holds %u, l2_of names %d (lost)", w, s, l2_page[s], (int)l2_of[l2_page[s]] - 1); }
    }
    uint32_t own[PK_BLK] = { 0 }, nb = 0;
    for (uint32_t i = 0; i < PK_PG; i++) for (uint32_t k = 0; k < pk_e[i].n; k++) {
        const uint32_t pb = pk_e[i].u[k] / PK_UPB, pu = pk_e[i].u[k] % PK_UPB;
        if (!pk_b[pb]) FAIL("%s: packed page %u has a unit in no block", w, pk_e[i].pg);
        if (own[pb] >> pu & 1u) FAIL("%s: packed unit %u.%u twice", w, pb, pu);
        if (pk_fr[pb] >> pu & 1u) FAIL("%s: packed unit %u.%u of page %u is free", w, pb, pu, pk_e[i].pg);
        own[pb] |= 1u << pu;
        if (!pk_e[i].dead && pk_e[i].busy == 0) { uint32_t u; const uint32_t vb = uat(pk_at(pk_e[i].u[k]), &u); if (utag[vb][u] != pk_e[i].pg * 32u + 1 + k && utag[vb][u] != 0xC0C0u) FAIL("%s: packed page %u unit %u holds %x", w, pk_e[i].pg, k, utag[vb][u]); }
    }
    for (uint32_t b = 0; b < PK_BLK; b++) { nb += pk_b[b] != NULL; if (!pk_b[b] && pk_fr[b]) FAIL("%s: free units without a block", w); if (pk_out == PK_BLK && pk_b[b] && (uint16_t)(own[b] | pk_fr[b]) != 0xFFFF) FAIL("%s: units of block %u lost (%04x free %04x)", w, b, own[b], pk_fr[b]); }
    if (nb != pk_n) FAIL("%s: pk_n %u, %u blocks", w, pk_n, nb);
    if (nv != l2_nv) FAIL("%s: l2_nv %u, %u blocks", w, l2_nv, nv);
    if (copies > 6) FAIL("%s: %u copies running", w, copies);
}
/* the pager: page pg into an unpinned frame */
static int page_in(uint32_t pg) {
    const uint32_t j = rnd(16);                           /* the 4 KiB that run */
    uint32_t k, n = 0, own = NFR;
    for (k = 0; k < NFR; k++) if (fpg[k] == pg) {
        const int o = irq_disable(), ok = fpart(k, j);    /* the TLB-miss exception */
        irq_restore(o);
        if (ok) return 1;
        n_orphan++; own = k; break;
    }
    if (in_pager) return 0;
    in_pager = 1;
    if (own < NFR && fpg[own] == pg) k = own; else
    do k = rnd(NFR); while (fpinned[k] && ++n < 1000);
    if (fpinned[k]) { in_pager = 0; return 0; }
    uint32_t out = fpg[k];
    fpg[k] = 0xFFFFFFFFu;                                 /* unmapped: nobody can pin it any more */
    void *dst = (void *)(uintptr_t)(FBASE + k * DC_VM_FRAME);
    int rc;
    if (pg >= DC_OVL_L2KEY) { fbadu[k] = 0; rd_pg = pg; rc = dc_cold_frame_get(dst, pg, j * DC_VM_PART + 8); }   /* dc_overlay.c ovl_fill */
    else { l2_note(pg); l2_victim(dst); rc = -1; }
    if (out < L2_HEAD && l2_of[out] == out + 1) n_home++;
    if (pg < DC_OVL_L2KEY) rc = l2_page_in(pg, j * DC_VM_PART + 8, dst);
    preempt();
    if (rc == DC_VM_FILL_PART && cold_part(NULL, pva(pg), 0)) { l2_victim(dst); rc = -1; n_gone++; }   /* pager_entry: L2 lost it before the frame was mapped */
    if (rc < 0) {
        fbadu[k] = 0; rd_pg = pg;
        if (pg < pg_nsum && pk_get(pg, dst) == 0) { n_pkget++; if (ftg[k] != PTAG(pg)) { n_pkbad++; if (!corrupt_on) FAIL("packed page %u came out wrong", pg); pk_lose(pg); rc = -2; } }
        else rc = -2;
        if (rc == -2) { ftg[k] = PTAG(pg); disc_put(pg, dst); }
        ftag[k] = (uint16_t)pg;                           /* the disc */
    }
    fhave[k] = rc == DC_VM_FILL_PART ? (uint16_t)(1u << j) : 0xFFFF;
    if (ftg[k] != PTAG(pg)) FAIL("page-in of %u delivered %08x", pg, ftg[k]);
    fpg[k] = pg;
    in_pager = 0;
    return 1;
}
static uint32_t n_ahead;
static void file_op(void) {
    if (in_file) return;
    in_file = 1;
    uint32_t sa = 1 + rnd(150);
    if (rnd(4) == 0) {                                    /* a page read ahead (ra_pass): only a slot that costs nothing is taken for it */
        if (dc_cold_file_ahead(sa, 0, NULL)) {
            if (dc_cold_file_held(sa, 0, -1)) FAIL("file page %u asked for although a slot holds it", sa);
            preempt(); file_src = FTAG(sa); n_ahead += (uint32_t)dc_cold_file_ahead(sa, 0, &file_src);
        }
        in_file = 0;
        return;
    }
    if (corrupt_on && rnd(200) == 0) misread = 1 + (int)rnd(2);
    if (rnd(4) == 0) dc_cold_file_held(sa, 0, (int)rnd(3) - 1);
    if (rnd(2)) { file_src = FTAG(sa); dc_cold_file_put(sa, 0, &file_src); }
    else { file_src = 0; if (!dc_cold_file_get(sa, 0, &file_src, 1) && file_src != FTAG(sa)) FAIL("file page %u delivered %08x", sa, file_src); }
    in_file = 0;
}
static void tex_op(void) {
    if (in_tex) return;
    in_tex = 1;
    switch (rnd(9)) {
    case 8: if (rnd(4) == 0) {                            /* a slot in the compressed store's range (dc_zvram.c), back to VRAM at once here */
            const uint32_t lo = VBASE + rnd(NBLK - 24) * VPITCH, hi = lo + 24 * VPITCH, nv = l2_nv, np = pk_n, a = dc_cold_l2_give(lo, hi);
            if (!a) break;                                /* a block of packed pages may go at any number of slots, a slot only above the floor */
            if (a < lo || a >= hi || (pk_n == np && (nv <= L2_FLOOR || l2_nv < L2_FLOOR))) FAIL("give: %x of %x..%x, slots %u -> %u, packed blocks %u -> %u", a, lo, hi, nv, l2_nv, np, pk_n);
            n_give++; pvr_mem_free((void *)(uintptr_t)a); } break;
    case 0: dc_cold_l2_release_idle(rnd(4) * DC_VM_FRAME); break;
    case 1: dc_cold_l2_release_keep(rnd(4) * DC_VM_FRAME); break;
    case 2: if (rnd(6) == 0) dc_cold_l2_release((1 + rnd(12)) * DC_VM_FRAME); break;
    case 4: if (rnd(4) == 0) {                            /* a slot for the ANON pool (dc_vmem.c rt_last), back to VRAM at once here */
            const uint32_t nv = l2_nv, a = dc_cold_l2_yield();
            if (a) { if (l2_nv != nv - 1) FAIL("yield: %u slots of %u", l2_nv, nv); pvr_mem_free((void *)(uintptr_t)a); n_yield++; }
        }
        break;
    case 3: dc_cold_l2_release_span(1 + rnd(3 * DC_VM_FRAME), (int)rnd(2)); break;
    default: l2_cap[0] = l2_cap[1] = ~0u; zgive = rnd(3) == 0; dc_cold_l2_grow(rnd(24) * VPITCH);
    }
    in_tex = 0;
}
static void corrupt(void) {                               /* a VRAM word of a filed victim or head slot flips (row F) */
    uint32_t s = rnd(L2_MAX);
    if (rnd(3) == 0) { const uint32_t i = rnd(PK_PG); if (pk_e[i].n && !pk_e[i].busy) { uint32_t u; const uint32_t b = uat(pk_at(pk_e[i].u[rnd(pk_e[i].n)]), &u); utag[b][u] = 0xC0C0u; } }
    if (l2s[s] && l2_page[s] != 0xFFFF && !l2_busy[s]) { vtag[blk(l2s[s])] = 0xC0220000u; n_corrupt++; }
}
static unsigned npin_vu(void) { unsigned n = 0; for (uint32_t k = 0; k < NFR; k++) n += fpinned[k] && fpg[k] - vu_pg < vu_n; return n; }
#define ph_v ph_va
#define ph_k ph_n
static uint32_t stage_n, unl_n;
static void rep_op(void) {                                /* play_watch */
    if (in_rep) return;
    in_rep = 1;
    if (!playing) {
        if (l2_lent) l2_reclaim(held_pg != 0);
        uint32_t keep = lend_pg & l2_lent;
        for (uint32_t back = held_pg & ~keep, p = 0; back; p++, back >>= 1) if (back & 1u) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0);
        held_pg = keep; lend_pg = keep;
        if (rnd(4) == 0) {                                /* a stage: pin a list of head pages, then lend their slots */
            vu_pg = NPG - 2; vu_n = 2;                    /* VU1 microcode: pinned first, no head slot */
            for (uint32_t p = 0; p < vu_n; p++) if (page_in(vu_pg + p)) dc_vm_pin(cold_lo + (vu_pg + p) * DC_VM_FRAME, 1, 1);
            playing = 1; unl_n += ph_unlent; ph_unlent = 0; ph_k = 0;
            for (uint32_t t = 0, p = rnd(L2_HEAD); t < L2_HEAD; t++, p = (p + 1) % L2_HEAD) {
                if (held_pg >> p & 1u) { held_pg &= ~(1u << p); lend_pg |= 1u << p; continue; }
                if (page_in(p) && dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 1)) lend_pg |= 1u << p;
            }
            if (rnd(8)) l2_lend();
        }
    } else if (rnd(6)) {                                  /* play_hot: a page that keeps paging */
        uint32_t pg = rnd(NPG), va = cold_lo + pg * DC_VM_FRAME;
        cool_rot = rnd(NFR);
        int pinned = 0;
        for (uint32_t k = 0; k < NFR; k++) pinned |= fpg[k] == pg && fpinned[k];
        if (!pinned && ph_k < PH_MAX && page_in(pg)) {
            if (dc_vm_pin(va, 1, 1)) ph_v[ph_k++] = va;
            else { unsigned v0 = npin_vu(); if (ph_trade(va, 4 + rnd(60), (int)rnd(2))) { ph_v[ph_k++] = va; n_trade++; n_vu += npin_vu() < v0; } }
        }
    } else {                                              /* play end */
        if (l2_lent) l2_reclaim(1);
        uint32_t keep = lend_pg & l2_lent;
        for (uint32_t p = 0; p < L2_HEAD; p++) if (!(keep >> p & 1u)) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0);
        held_pg = keep;
        for (uint32_t k = 0; k < ph_k; k++) dc_vm_pin(ph_v[k], 1, 0);
        for (uint32_t p = 0; p < vu_n; p++) dc_vm_pin(cold_lo + (vu_pg + p) * DC_VM_FRAME, 1, 0);
        ph_k = 0; lend_pg = keep; playing = 0; stage_n++;
    }
    in_rep = 0;
}
/* the read-ahead of the next tier: the disc ends a read some ticks after it was queued */
static uint32_t n_next, n_lost;
static void next_op(void) {
    if (in_next || in_pager) return;
    in_next = 1;
    if (next_f && next_rq.state == DC_DISC_REQ_QUEUED && rnd(2)) next_rq.state = rnd(50) ? DC_DISC_REQ_OK : DC_DISC_REQ_ERR;
    const uint32_t pg = next_rd; const int end = next_f && next_rq.state == DC_DISC_REQ_OK;
    next_poll();
    if (end) { if (l2_of[pg] || pk_has(pg)) n_next++; else n_lost++; }
    if (playing) { if (rnd(8) == 0) { memset(next_try, 0, sizeof next_try); memset(ev_try, 0, sizeof ev_try); } next_keep(); }
    in_next = 0;
}
static void one(void) {
    play_on = (uint32_t)playing;
    switch (rnd(13)) {
    case 12: next_op(); break;
    case 0: case 1: rep_op(); break;
    case 2: case 3: tex_op(); break;
    case 4: case 5: file_op(); break;
    case 6: if (corrupt_on && rnd(20) == 0) corrupt(); break;
    default: page_in(rnd(3) ? (ov_on && rnd(4) == 0 ? DC_OVL_L2KEY + rnd(NOV) : rnd(NPG)) : rnd(L2_HEAD));
    }
}
static int started;
static void preempt(void) {
    if (!started || irq_off || depth >= 4) return;
    check("preempt");
    if (rnd(3)) return;
    depth++; one(); depth--;
}
static void run(uint32_t seed) {
    rng = seed * 2654435761u | 1u; started = 0; irq_off = 0; depth = 0;
    in_pager = in_rep = in_tex = in_file = in_next = playing = 0; next_pg = 24; next_n = 5; warm_pg = 24; warm_n = 15; ev_pg = 39; ev_n = 6; play_on = 0;
    memset(play_pi, 0, sizeof play_pi); memset(cd_gen, 0, sizeof cd_gen); for (uint32_t i = 0; i < 6; i++) play_pi[rnd(NPG)] = 1; corrupt_on = seed & 1;
    memset(pk_e, 0, sizeof pk_e); memset(pk_b, 0, sizeof pk_b); memset(pk_fr, 0, sizeof pk_fr); pk_n = pk_short = 0; pk_out = PK_BLK;
    memset(l2s, 0, sizeof l2s); memset(l2_of, 0, sizeof l2_of); memset(l2_busy, 0, sizeof l2_busy); memset(l2_hurt, 0, sizeof l2_hurt); l2_nout = 0; memset(l2_last, 0, sizeof l2_last);
    memset(fk_ah, 0, sizeof fk_ah); memset(l2_per, 0, sizeof l2_per); fk_zero(); memset(fk_busy, 0, sizeof fk_busy); memset(fk_in, 0, sizeof fk_in);
    memset(vused, 0, sizeof vused); memset(vlent, 0, sizeof vlent); memset(fpinned, 0, sizeof fpinned);
    nblk_used = 0; l2_nv = 0; l2_lent = lend_pg = held_pg = 0; l2_gfail_flip = 0; l2_flip = 1000; ph_k = 0; vram_cap = L2_HEAD + 4 + rnd(40);
    for (uint32_t i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    for (uint32_t p = 0; p < L2_HEAD; p++) { l2s[p] = vm_alloc(); vtag[blk(l2s[p])] = PTAG(p); l2_sum[p] = PTAG(p); l2_page[p] = (uint16_t)p; l2_of[p] = (uint8_t)(p + 1); }
    l2_head = L2_HEAD; ftag = ftag_s; fpool = (uint8_t *)(uintptr_t)FBASE; nfpool = NFR;
    for (uint32_t k = 0; k < NFR; k++) { fpg[k] = 30 + k; ftag[k] = (uint16_t)(30 + k); ftg[k] = PTAG(30 + k); fhave[k] = 0xFFFF; }
    pg_nsum = seed % 5 ? NPG : 0; for (uint32_t i = 0; i < NPG * 16; i++) pg_sum[i] = (uint16_t)PTAG(i / 16);
    memset(ov_key, 0, sizeof ov_key); ov_on = seed % 3 ? NOV : 0;
    next_f = NULL; memset(next_try, 0, sizeof next_try); misread = 0; const uint32_t bad0 = l2_bad_r, vf0 = dc_perf_vf[DCV_L2RD];
    started = 1;
    for (int i = 0; i < 4000 && !fails; i++) { one(); check("step"); n_step++; }
    /* all threads idle */
    started = 0; misread = 0; ov_on = 0;
    if (!corrupt_on && (l2_bad_r != bad0 || dc_perf_vf[DCV_L2RD] != vf0)) FAIL("seed %u: %u copies thrown away, no VRAM word was damaged", seed, l2_bad_r - bad0);
    if (next_f) { next_rq.state = DC_DISC_REQ_OK; next_poll(); }
    for (uint32_t s = 0; s < L2_MAX; s++) if (l2_busy[s] && l2_hurt[s] < 2) FAIL("seed %u: slot %u left busy %u", seed, s, l2_busy[s]);
    for (uint32_t i = 0; i < PK_PG; i++) if (pk_e[i].busy || pk_e[i].dead) FAIL("seed %u: packed entry %u left busy", seed, i);
    for (uint32_t k = 0; k < FK_N; k++) if (fk_busy[k]) FAIL("seed %u: key %u left busy", seed, k);
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2_hurt[s] > 1) { n_out++; l2_busy[s] = 0; pvr_mem_free(l2s[s]); l2s[s] = NULL; }   /* retired: the rest of the test has good memory */
    memset(l2_hurt, 0, sizeof l2_hurt);
    for (int i = 0; i < 200 && (playing || l2_lent || held_pg); i++) { if (playing) { while (playing) rep_op(); } else { l2_reclaim(held_pg != 0); uint32_t keep = lend_pg & l2_lent; for (uint32_t p = 0; p < L2_HEAD; p++) if (!(keep >> p & 1u)) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0); held_pg = lend_pg = keep; } }
    if (l2_lent) FAIL("seed %u: slots still lent %x", seed, l2_lent);
    for (uint32_t k = 0; k < NFR; k++) fpinned[k] = 0;
    for (uint32_t p = 0; p < L2_HEAD; p++) page_in(p);
    for (uint32_t p = 0; p < 3 * NPG; p++) page_in(L2_HEAD + p % (NPG - L2_HEAD));   /* evict them */
    for (uint32_t k = 0; k < NFR; k++) if (fpg[k] < L2_HEAD) { uint32_t q = fpg[k]; fpg[k] = 0xFFFFFFFFu; l2_victim((void *)(uintptr_t)(FBASE + k * DC_VM_FRAME)); (void)q; }
    for (uint32_t p = 0; p < L2_HEAD; p++) if (l2_of[p] != p + 1 || l2_page[p] != p) FAIL("seed %u: head slot %u lost (l2_of %u, holds %u)", seed, p, l2_of[p], l2_page[p]);
    for (uint32_t v = L2_HEAD; v < L2_MAX; v++) if (l2s[v] && !l2_busy[v]) {   /* a head page in a victim slot comes in whole and goes home when it leaves */
        void *f0 = (void *)(uintptr_t)FBASE;
        for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == 3 || !k) { fpg[k] = 0xFFFFFFFFu; ftag[k] = 0xFFFF; }
        l2_drop(v); l2_drop(3);
        l2_page[v] = 3; l2_of[3] = (uint8_t)(v + 1); vtag[blk(l2s[v])] = l2_sum[v] = PTAG(3);
        if (l2_page_in(3, 0, f0) != 0) FAIL("seed %u: page 3, away from its slot, came in parts", seed);
        fhave[0] = 0xFFFF; l2_victim(f0);
        if (l2_of[3] != 4) FAIL("seed %u: page 3 did not go home (l2_of %u)", seed, l2_of[3]);
        break;
    }
    check("end");
    if (fails) printf("seed %u failed\n", seed);
}
/* six victim slots, the one at the lowest address (returned) holds page `keep`, the others `rest`.. */
static uint32_t six(uint32_t keep, uint32_t rest) {
    uint32_t low = L2_HEAD;
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) { if (!l2s[s]) { l2s[s] = vm_alloc(); l2_nv++; } l2_drop(s); l2_busy[s] = 0; l2_hurt[s] = 0; }
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) if (l2s[s] < l2s[low]) low = s;
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) { const uint32_t pg = s == low ? keep : rest++; vtag[blk(l2s[s])] = l2_sum[s] = PTAG(pg); l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); }
    return low;
}
static uint32_t hs;
static void hook_read(void) { l2_busy[hs]++; }            /* a page-in starts to copy slot hs */
static void hook_refile(void) {                           /* a page-in finds slot hs bad and drops it; its page is filed again elsewhere */
    const uint32_t pg = l2_page[hs];
    l2_drop(hs);
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) if (s != hs && !l2_busy[s]) { l2_drop(s); vtag[blk(l2s[s])] = l2_sum[s] = PTAG(pg); l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); return; }
}
static void moves(void) {                                 /* policy() has set play_on, no periods, empty frames */
    uint8_t skip[L2_MAX / 8] = { 0 };
    const uint32_t bad = l2_bad_r;
    /* a page-in starts on the slot while l2_release looks for another place for its page (none: the others are worth as much) */
    play_on = 1; next_n = 8;
    hs = six(24, 25); l2_nv += L2_FLOOR; on_unmask = hook_read;
    dc_cold_l2_release_keep(DC_VM_FRAME);
    l2_nv -= L2_FLOOR;
    if (!l2s[hs]) FAIL("moves: a slot given back while it is read");
    next_n = 5;
    /* dropped and filed elsewhere during the move: the page must not get a second slot */
    hs = six(25, 50); on_unmask = hook_refile;
    if (l2_move(hs, skip)) FAIL("moves: a page dropped meanwhile was moved");
    uint32_t held = 0;
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) if (l2_page[s] == 25) { held++; if (l2_of[25] != s + 1) FAIL("moves: slot %u holds the page, l2_of names %d", s, (int)l2_of[25] - 1); }
    if (held != 1) FAIL("moves: the page is in %u slots", held);
    /* one misread: read again; a damaged slot: not handed on, the slot is empty */
    hs = six(25, 50); misread = 1;
    if (!l2_move(hs, skip) || !l2_of[25] || vtag[blk(l2s[l2_of[25] - 1])] != PTAG(25) || l2_sum[l2_of[25] - 1] != PTAG(25)) FAIL("moves: a misread lost the page");
    hs = six(25, 50); vtag[blk(l2s[hs])] = 0xC0220000u;
    if (l2_move(hs, skip) || l2_of[25] || l2_page[hs] != 0xFFFF || l2_bad_r != bad + 1) FAIL("moves: a damaged page was handed on");
    /* memory that stays wrong: the second page it spoils is its last. Nobody takes, frees or counts the slot any more, and L2 takes another block */
    {
        const uint32_t out0 = l2_nout; l2_nout = 0;
        hs = six(25, 50); vtag[blk(l2s[hs])] = 0xC0220000u;
        uint8_t *const at = l2s[hs]; const uint32_t nv = l2_nv; uint8_t sk[L2_MAX / 8] = { 0 };
        const int g1 = l2_get(25, (void *)(uintptr_t)FBASE);
        if (!g1 || l2_hurt[hs] != 1 || l2_busy[hs] || l2_nv != nv) FAIL("bad slot: gone after one wrong page");
        l2_page[hs] = 25; l2_of[25] = (uint8_t)(hs + 1); l2_sum[hs] = PTAG(25); vtag[blk(at)] = 0xC0220000u;
        if (!l2_get(25, (void *)(uintptr_t)FBASE) || l2_of[25] || l2_page[hs] != 0xFFFF || l2_nv != nv - 1) FAIL("bad slot: still counted, or its page given");
        for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) if (s != hs) { l2_drop(s); }
        uint8_t inf[sizeof l2_of / 8]; uint32_t far; int dup; l2_held(inf);
        for (int k = 0; k < 5; k++) { const uint32_t t = l2_cheapest(inf, sk, &far, &dup); if (t == ~0u || t == hs) FAIL("bad slot: taken again"); else sk[t >> 3] |= (uint8_t)(1u << (t & 7)); }
        dc_cold_l2_release(~0u);
        if (l2s[hs] != at || l2_busy[hs] != 1) FAIL("bad slot: its memory given away");
        l2_hurt[hs] = l2_busy[hs] = 0; l2_nv++; l2_nout = out0;
    }
    /* release_span: the page to keep stands second in the run; the first slot is the cheapest of all, but goes too: not a place for it */
    uint32_t o[12], n = 0, pg = 45;
    six(50, 51);
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 12; s++) { if (!l2s[s]) { l2s[s] = vm_alloc(); l2_nv++; } l2_drop(s); o[n++] = s; }
    for (uint32_t i = 1; i < n; i++) for (uint32_t j = i; j && l2s[o[j - 1]] > l2s[o[j]]; j--) { uint32_t x = o[j]; o[j] = o[j - 1]; o[j - 1] = x; }
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t s = o[i], q = i == 1 ? 25 : pg++;
        vtag[blk(l2s[s])] = l2_sum[s] = PTAG(q); l2_page[s] = (uint16_t)q; l2_of[q] = (uint8_t)(s + 1); l2_use[s] = 1 + i;
    }
    uint8_t was[NBLK];                                    /* no free hole beside the slots: two of them must go */
    memcpy(was, vused, sizeof was); memset(vused, 1, sizeof vused);
    const int spn = dc_cold_l2_release_span(DC_VM_FRAME + 64, 1);
    for (uint32_t i = 0; i < NBLK; i++) vused[i] &= was[i];
    if (!spn || l2s[o[0]] || l2s[o[1]]) FAIL("moves: span not released");
    if (!l2_of[25] || !l2s[l2_of[25] - 1] || vtag[blk(l2s[l2_of[25] - 1])] != PTAG(25)) FAIL("moves: the next page left L2 with the span");
    for (uint32_t s = L2_HEAD + 6; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    six(50, 51);
}
/* the frame taken for a read-ahead holds a page that takes the one slot there was: nothing is read */
static void ahead(void) {
    play_on = 1; six(26, 51); next_pg = 25; next_n = 1; vu_n = 0; memset(next_try, 0, sizeof next_try); next_f = NULL;
    memset(l2_of, 0, sizeof l2_of); memset(play_pi, 0, sizeof play_pi); play_pi[40] = 1;
    for (uint32_t i = 0; i < 5; i++) play_pi[41 + i] = 1;
    for (uint32_t s = L2_HEAD, p = 41; s < L2_HEAD + 6; s++, p++) { const uint32_t pg = p == 46 ? 55 : p; l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); }
    for (uint32_t k = 0; k < NFR; k++) { fpg[k] = 0xFFFFFFFFu; ftag[k] = 0xFFFF; fpinned[k] = 0; }
    fpg[0] = 40; ftag[0] = 40; ftg[0] = PTAG(40);
    const uint32_t r0 = n_read;
    next_keep();
    if (!l2_of[40] || n_read != r0 || next_f || fpinned[0]) FAIL("ahead: read %u, frame %s", n_read - r0, next_f || fpinned[0] ? "held" : "given back");
    l2_drop(L2_HEAD); fpg[0] = 47; ftag[0] = 0xFFFF;   /* an empty slot: read, and kept when the disc is done */
    next_keep(); next_keep(); next_poll();
    const uint32_t rd = next_rd;                          /* the sweep begins at the first page of next + warm that is away */
    if (n_read != r0 + 1 || !next_f || rd != warm_pg || l2_of[rd]) FAIL("ahead: %u reads for one page", n_read - r0);
    next_rq.state = DC_DISC_REQ_OK; next_poll();
    if (next_f || fpinned[0]) FAIL("ahead: the frame was not given back");
    if (!l2_of[rd] || vtag[blk(l2s[l2_of[rd] - 1])] != PTAG(rd)) FAIL("ahead: page %u was not filed", rd);
    next_pg = 24; next_n = 5;
}
/* the ranks of pages without a period, first the one whose loss costs most */
static void ranks(void) {
    const uint32_t play = 50, next = next_pg, warm = next_pg + next_n, old = 58, fa = FK_BASE + 1, fl = FK_BASE + 2;
    memset(play_pi, 0, sizeof play_pi); memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last); memset(cd_gen, 0, sizeof cd_gen);
    fk_now = 7; fk_gen[1] = fk_gen[2] = 7; fk_pl[1] = 2; fk_pl[2] = 0; fk_npl = 1; play_pi[play] = 1; vu_n = 0;
    play_on = 1;                                          /* file page this play asked for, code it ran, next tier, other file pages of the load, head */
    const uint32_t p[] = { fa, play, next, fl, 0, old };
    for (uint32_t i = 0; i + 1 < sizeof p / sizeof *p; i++) if (l2_due(p[i]) >= l2_due(p[i + 1])) FAIL("ranks: in play page %u not before %u", p[i], p[i + 1]);
    if (l2_due(warm) != l2_due(next)) FAIL("ranks: in play the warm tier is not kept like the next one");
    fk_npl = FK_MANY;                                     /* a stage that comes back for its file pages: all of them before the next tier */
    if (l2_due(play) >= l2_due(fl) || l2_due(fl) >= l2_due(next)) FAIL("ranks: the load's file pages in a play that asks for them");
    fk_pl[2] = 1;                                         /* asked for once, no slot held it: nothing says it comes back: its slot is another file page's (l2_file) */
    if (l2_due(fl) <= l2_due(next) || l2_due(fl) >= l2_due(0)) FAIL("ranks: a file page missed once");
    fk_ls[2] = 1;                                         /* .. of the stage's list: asked for once it is as any other; before that after the code in use */
    if (l2_due(fl) <= l2_due(next)) FAIL("ranks: a page of the list, asked for");
    fk_pl[2] = 0; fk_npl = 0;
    if (l2_due(play) >= l2_due(fl) || l2_due(fl) >= l2_due(next)) FAIL("ranks: a page of the list in play");
    play_on = 0; fk_pl[1] = 0;
    if (l2_due(fl) >= l2_due(fa)) FAIL("ranks: a page of the list in the load");
    play_on = 1; fk_pl[1] = 2; fk_ls[2] = 0;
    { listed = 301; const uint32_t k = fk_key(301, 0), k2 = fk_key(302, 0); if (!fk_ls[k] || fk_ls[k2]) FAIL("ranks: the key of a page of the list"); listed = 0; memset(fk_ls, 0, sizeof fk_ls); fk_zero(); }
    fk_npl = 0; l2_per[warm] = 400; l2_last[warm] = (uint16_t)(l2_fc - 1u);
    if (l2_due(warm) >= DUE_LIST_LOAD) FAIL("ranks: a known period does not count");
    l2_phase();
    if (l2_due(warm) != l2_due(next)) FAIL("ranks: a period of the load counts in play");
    play_on = 0;                                          /* the load: its file pages, next tier, then warm and head alike */
    if (l2_due(fl) >= l2_due(next) || l2_due(next) >= l2_due(warm) || l2_due(warm) != l2_due(0) || l2_due(0) >= l2_due(old)) FAIL("ranks: in the load");
    const uint32_t ov = DC_OVL_L2KEY + 2, ovo = DC_OVL_L2KEY + 3;   /* the stage is left: its overlay's pages like warm ones, one of an older stage and rare code last */
    cd_gen[ov] = cd_gen[old] = 7;
    if (l2_due(ov) != ~0u) FAIL("ranks: overlay page in the load");
    left = 1;
    if (l2_due(ov) != l2_due(warm) || l2_due(ovo) != ~0u || l2_due(old) != ~0u) FAIL("ranks: stage left");
    /* a miss is part of the play: the same order as in play, but the plays' microcode, which the restart wants, first of all; then back in play
     * without a load: the code that ran keeps its rank, after a load it does not */
    miss = 1; fk_pl[1] = 2; play_pi[play] = 1; cd_gen[ov] = cd_gen[old] = 0;
    for (uint32_t i = 0; i + 1 < sizeof p / sizeof *p; i++) if (l2_due(p[i]) >= l2_due(p[i + 1])) FAIL("ranks: in a miss page %u not before %u", p[i], p[i + 1]);
    if (l2_due(warm) != l2_due(next)) FAIL("ranks: in a miss the warm tier is not kept like the next one");
    fk_ls[2] = 1; if (l2_due(play) >= l2_due(fl)) FAIL("ranks: in a miss a page of the list before the play's code");
    fk_ls[2] = 0; vu_n = 1; if (l2_due(vu_pg) != 0) FAIL("ranks: in a miss the microcode is not first");
    vu_n = 0; left = miss = 0; play_on = 1;
    fk_now = 9; l2_play_start();                          /* a load, then its first play: all forgotten */
    if (play_pi[play] || fk_pl[1]) FAIL("ranks: a play after a load knows pages of the one before");
    play_pi[play] = 1; fk_pl[1] = 2; l2_per[play] = 400; l2_play_start();   /* the same load again: a restart */
    if (!play_pi[play] || fk_pl[1] != 2 || l2_per[play] != 400) FAIL("ranks: a restart forgets the play");
    l2_per[play] = 0; fk_now = 7; play_on = 0; play_pi[play] = 0; fk_pl[1] = 0;
}
/* pages read ahead: 6 victim slots, 4 hold pages the game asked for or ran (file page, code, next tier, head), one a spare copy, one is empty */
static void readahead(void) {
    run(1); started = 0; memset(pk_e, 0, sizeof pk_e); memset(pk_b, 0, sizeof pk_b); memset(pk_fr, 0, sizeof pk_fr); pk_n = pk_short = 0;   /* these cases are about slots */
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last); fk_zero(); memset(fk_in, 0, sizeof fk_in); memset(fk_ah, 0, sizeof fk_ah);
    memset(fk_pl, 0, sizeof fk_pl); memset(l2_of, 0, sizeof l2_of); memset(play_pi, 0, sizeof play_pi); vu_n = 0; play_on = 1; l2_play_start();
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) { l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; }
    for (uint32_t k = 0; k < NFR; k++) ftag[k] = 0xFFFF;
    const void *cp = (const void *)(uintptr_t)FBASE;
    #define PUT(sa) (file_src = FTAG(sa), dc_cold_file_put(sa, 0, &file_src))
    #define AHEAD(sa) (dc_cold_file_ahead(sa, 0, NULL) && (file_src = FTAG(sa), dc_cold_file_ahead(sa, 0, &file_src)))
    #define GET(sa) (file_src = 0, !dc_cold_file_get(sa, 0, &file_src, 1) && file_src == FTAG(sa))
    #define HELD(sa) dc_cold_file_held(sa, 0, -1)
    PUT(100); PUT(101); PUT(102);
    play_pi[50] = 1; ftg[0] = PTAG(50); l2_file(50, cp); ftg[0] = PTAG(58); l2_file(58, cp);   /* code: of this play, and rare, nothing known about it */
    dc_cold_file_held(102, 0, 1);                         /* 102 is in a frame: a spare copy */
    if (!AHEAD(200) || !AHEAD(201)) FAIL("ahead: no page into the empty slot or over the spare copy");
    if (dc_cold_file_ahead(202, 0, NULL) || AHEAD(202) || !HELD(200) || !HELD(201)) FAIL("ahead: the third page takes the slot of the first, which the game needs next");
    { const uint32_t k = fk_key(202, 0); fk_ah[k] = 1; file_src = FTAG(202); if (l2_file(FK_BASE + k, &file_src) || !HELD(200) || !HELD(201)) FAIL("ahead: filed over a page read ahead"); fk_ah[k] = 0; }
    fk_gen[fk_find(200, 0)]--;                            /* 200 was read ahead in an earlier load: its slot is a spare one */
    if (!AHEAD(202) || HELD(200) || !HELD(201)) FAIL("ahead: a page of an earlier load keeps its slot");
    if (!HELD(100) || !HELD(101) || !l2_of[50] || !l2_of[58]) FAIL("ahead: a page that was asked for went");
    if (dc_cold_file_ahead(202, 0, NULL)) FAIL("ahead: a page a slot holds is read again");
    if (fk_npl) FAIL("ahead: counts as asked for");
    /* the game asks: one ask, and from now on an ordinary page */
    if (!GET(202) || fk_npl != 1 || fk_pl[fk_find(202, 0)] != 1 || fk_ah[fk_find(202, 0)]) FAIL("ahead: the first ask (%u, %u)", fk_npl, fk_pl[fk_find(202, 0)]);
    /* 201 is the one slot free for others: code takes it, then nothing is left for reading ahead */
    ftg[0] = PTAG(51); play_pi[51] = 1;
    if (!l2_file(51, cp) || HELD(201) || !HELD(202) || !HELD(100) || !HELD(101) || !l2_of[50] || !l2_of[58]) FAIL("ahead: a page of the game did not take its slot");
    if (dc_cold_file_ahead(203, 0, NULL)) FAIL("ahead: room although every slot holds a page asked for");
    file_src = FTAG(203); if (dc_cold_file_ahead(203, 0, &file_src) || HELD(203)) FAIL("ahead: filed without room");
    { const uint32_t k = fk_key(203, 0); fk_ah[k] = 1; file_src = FTAG(203); if (l2_file(FK_BASE + k, &file_src)) FAIL("ahead: the room went after it was asked for, and a page of the game with it"); fk_ah[k] = 0; }
    /* texture pressure: before any other page, also where only slots that cost nothing are given (mode 1), and not moved elsewhere */
    l2_drop(l2_of[58] - 1u); if (!AHEAD(204)) FAIL("ahead: the empty slot");
    const uint32_t s204 = l2_of[FK_BASE + fk_find(204, 0)] - 1u, nv = l2_nv; l2_nv += L2_FLOOR;
    if (dc_cold_l2_release_idle(DC_VM_FRAME) != DC_VM_FRAME || l2s[s204] || HELD(204)) FAIL("ahead: its slot is not idle for the textures");
    if (dc_cold_l2_release_idle(DC_VM_FRAME)) FAIL("ahead: a page asked for counts as idle");
    l2_nv -= L2_FLOOR; if (l2_nv != nv - 1) FAIL("ahead: %u slots", l2_nv);
    l2s[s204] = vm_alloc(); l2_page[s204] = 0xFFFF; l2_nv++;
    if (!AHEAD(205)) FAIL("ahead: the empty slot again");
    PUT(205); if (fk_ah[fk_find(205, 0)]) FAIL("ahead: a page the game dropped is still one read ahead");
    if (dc_cold_file_ahead(206, 0, NULL)) FAIL("ahead: the slot of a dropped page offered");
    /* pages of the stage's list, no slot empty or spare: they take those of code not paged in and file pages not asked for since the play began, not the play's code, the next tier or each other's */
    for (uint32_t s = L2_HEAD, n = 0; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); if (++n > 5) { pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; } }
    fk_zero(); memset(fk_ah, 0, sizeof fk_ah); memset(fk_pl, 0, sizeof fk_pl); fk_npl = 0;
    { const uint32_t np = next_pg, nn = next_n;
    next_pg = 60; next_n = 1;
    ftg[0] = PTAG(50); l2_file(50, cp); ftg[0] = PTAG(60); l2_file(60, cp); ftg[0] = PTAG(58); l2_file(58, cp); PUT(100); ftg[0] = PTAG(51); l2_file(51, cp);
    if (!l2_of[50] || !l2_of[51] || !l2_of[58] || !l2_of[60] || !HELD(100)) FAIL("list: five pages in five slots");
    if (AHEAD(399)) FAIL("list: a page not of the list took a slot in use");
    listed = 400; if (!AHEAD(400) || l2_of[58]) FAIL("list: rare code keeps its slot");
    listed = 401; if (!AHEAD(401) || HELD(100) || !HELD(400)) FAIL("list: a file page nobody asked for keeps its slot");
    listed = 402; if (dc_cold_file_ahead(402, 0, NULL) || AHEAD(402) || !HELD(400) || !HELD(401) || !l2_of[50] || !l2_of[51] || !l2_of[60]) FAIL("list: a third one found a slot");
    listed = 0;
    if (dc_cold_l2_release_idle(DC_VM_FRAME)) FAIL("list: its slot counts as idle");
    play_pi[52] = 1; ftg[0] = PTAG(52); if (!l2_file(52, cp) || !l2_of[60] || HELD(400) + HELD(401) != 1) FAIL("list: the play's code takes the next tier's slot, or none");
    listed = HELD(400) ? 400 : 401; if (!GET(listed) || fk_ah[fk_find(listed, 0)]) FAIL("list: the ask"); listed = 0;
    /* .. and a move (the slot goes to the textures): its page may take that of rare code, not that of the only copy of a microcode or head page */
    for (uint32_t s = L2_HEAD, n = 0; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); if (++n > 2) { pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; } }
    fk_zero(); memset(fk_ah, 0, sizeof fk_ah); memset(fk_pl, 0, sizeof fk_pl); fk_npl = 0; next_n = 0;
    { const uint32_t vp = vu_pg, vn = vu_n;
    static const uint32_t in[3] = { 70, 3, 58 };          /* microcode, a head page (its own slot is lent: the copy is in a victim slot), rare code */
    vu_pg = 70; vu_n = 2;
    for (int c = 0; c < 6; c++) {
        const uint32_t q = in[c % 3], hs = l2_of[3]; uint32_t a = ~0u, b = ~0u;
        for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); if (a == ~0u) a = s; else b = s; }
        if (q == 3) { if (hs) l2_drop(hs - 1u); l2_lent |= 1u << 3; }
        if (c < 3) { listed = 410 + (uint32_t)c; if (!AHEAD(listed)) FAIL("list: move %d: no slot", c); listed = 0; }
        else { play_on = 0; PUT(410 + (uint32_t)c); play_on = 1; }   /* .. nor a file page of the load */
        const uint32_t k = fk_find(410 + (uint32_t)c, 0), s = l2_of[FK_BASE + k] - 1u;
        ftg[0] = PTAG(q); if (!l2_file(q, cp) || l2_of[q] < L2_HEAD + 1u || l2_of[q] == s + 1u) FAIL("list: move %d: page %u not in the other slot", c, q);
        const int m = l2_move(s, c & 1 ? (uint8_t[L2_MAX / 8]){ 0 } : NULL);
        if (m != (q == 58) || !l2_of[q] != (q == 58)) FAIL("list: move %d (%d): page %u %s", c, m, q, l2_of[q] ? "stays" : "went");
        l2_lent &= ~(1u << 3); (void)b;
    }
    vu_pg = vp; vu_n = vn; }
    next_pg = np; next_n = nn; }
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    play_on = 0; memset(play_pi, 0, sizeof play_pi); memset(fk_ah, 0, sizeof fk_ah);
}
/* the raw tier of the data pages asks for slots in play (dc_cold_l2_give(0, ~0)): code pages idle for long that the play did not ask for, never a file page of the
 * load; the sweep does not fetch them back over another page. A file page dropped in play takes the slot of one nobody came back for */
static void slot_new(uint32_t pg, uint32_t idle) {
    uint32_t s = L2_HEAD; while (l2s[s]) s++;
    l2s[s] = vm_alloc(); l2_nv++; l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); vtag[blk(l2s[s])] = l2_sum[s] = pg < FK_BASE ? PTAG(pg) : FTAG(fkey[pg - FK_BASE].sa); l2_fl[s] = l2_flip - idle; l2_use[s] = ++l2_clock;
}
static int slot_give(void) { const uint32_t a = dc_cold_l2_give(0, ~0u); if (a) pvr_mem_free((void *)(uintptr_t)a); return a != 0; }
static void sweep(uint32_t n) { while (n--) { if (!next_f) { fpg[0] = 47; ftag[0] = 0xFFFF; } next_keep(); if (next_f) { next_rq.state = DC_DISC_REQ_OK; next_poll(); } } }
static void rawslots(void) {
    const uint32_t np = next_pg, nn = next_n, wp = warm_pg, wn = warm_n, en = ev_n, F = FK_BASE + 1;
    ev_n = 0;                                             /* 39..44 in the random part: a link's tiers do not overlap */
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(l2_of, 0, sizeof l2_of); memset(play_pi, 0, sizeof play_pi); memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last); memset(next_try, 0, sizeof next_try);
    memset(fk_pl, 0, sizeof fk_pl); memset(fk_ls, 0, sizeof fk_ls); memset(fk_ah, 0, sizeof fk_ah); memset(fk_in, 0, sizeof fk_in); fk_zero(); fk_npl = 0; vu_n = 0;
    for (uint32_t i = 1; i < 6; i++) { fk_name(i, 700 + i, 0); fk_gen[i] = (uint8_t)fk_now; }
    for (uint32_t k = 0; k < NFR; k++) { fpg[k] = 0xFFFFFFFFu; ftag[k] = 0xFFFF; fpinned[k] = 0; }
    next_pg = warm_pg = 40; next_n = warm_n = 2; next_f = NULL; play_on = 1; l2_flip += 1000; l2_nv += L2_FLOOR; l2_play_start();
    play_pi[50] = 1; fk_pl[1] = 2;
    slot_new(50, 500); slot_new(F, 500); slot_new(F + 1, 500); slot_new(F + 2, 500); slot_new(40, 500); slot_new(41, 10);   /* code that ran, a file page asked for twice, two not, a next page idle, one in use */
    if (!slot_give() || l2_of[40]) FAIL("raw: the idle page did not go");
    if (slot_give()) FAIL("raw: a page in use, asked for, or a file page given");
    if (!l2_of[50] || !l2_of[41] || !l2_of[F] || !l2_of[F + 1] || !l2_of[F + 2]) FAIL("raw: the wrong page went");
    const uint32_t r0 = n_read;
    sweep(20);
    if (n_read != r0 || !l2_of[F + 1] || !l2_of[F + 2]) FAIL("raw: the sweep fetched the page back over a file page");
    l2_fl[l2_of[41] - 1u] = l2_flip - 500u; fk_npl = FK_MANY;   /* .. also in a play that comes back for its file pages */
    if (!slot_give() || l2_of[41] || slot_give()) FAIL("raw: a file page given, FK_MANY");
    /* dropped in play it would come back from the disc: no slot holds it, none is worth less (dc_vmem.c then compresses it) */
    {   /* slots the play leaves over: less one for each page asked for past the head, and for a file page asked for that is out of RAM */
        uint8_t sp[sizeof play_pi]; memcpy(sp, play_pi, sizeof sp); memset(play_pi, 0, sizeof play_pi); fk_pl[1] = 0;
        const int a = dc_cold_l2_spare(~0u); play_pi[3] = 1; const int b = dc_cold_l2_spare(~0u); play_pi[50] = 9; const int c = dc_cold_l2_spare(~0u);
        fk_pl[1] = 1; const int d = dc_cold_l2_spare(~0u); fk_in[1] = 1; const int e = dc_cold_l2_spare(~0u); fk_in[1] = 0; fk_pl[1] = 2;
        if (a != (int)l2_nv - L2_SPARE || b != a || c != a - 1 || d != a - 2 || e != a - 1) FAIL("spare: %d %d %d %d %d of %u", a, b, c, d, e, l2_nv);
        {   const uint32_t c0 = l2_cap[0], c1 = l2_cap[1];                                /* short, but the code cache could not take one: none comes back */
            memset(play_pi, 1, sizeof play_pi); l2_cap[0] = l2_cap[1] = ~0u; l2_want = 0;
            if (dc_cold_l2_spare(~0u) != 0) FAIL("spare: the count alone asks for raw slots");
            l2_want = 1;
            const int f = dc_cold_l2_spare(l2_keep), g = dc_cold_l2_spare(l2_keep - 1u); l2_cap[1] = l2_nv; const int h = dc_cold_l2_spare(~0u);
            l2_cap[0] = c0; l2_cap[1] = c1; l2_want = 0;
            if (f >= 0 || g != f || h != f) FAIL("spare: %d, VRAM short %d, at the cap %d", f, g, h);   /* the raw tier's block comes over as it is */
        }
        memcpy(play_pi, sp, sizeof sp);
    }
    #define KEEP(sa) dc_cold_file_keep(sa, 0, dc_cold_file_far())
    if (!KEEP(777)) FAIL("keep: no slot, but the page may go");
    if (KEEP(fkey[2].sa)) FAIL("keep: a slot holds it");
    { const uint32_t s0 = l2_of[F + 2] - 1u; l2_drop(s0); if (KEEP(777)) FAIL("keep: an empty slot"); pvr_mem_free(l2s[s0]); l2s[s0] = NULL; l2_nv--; slot_new(F + 2, 500);
      play_on = 0; if (KEEP(777)) FAIL("keep: not in play"); play_on = 1; }
    for (int c = 0; c < 2; c++) {                         /* no slot is worth less by rank (FK_MANY), or as much */
        const uint32_t sa = 777 + (uint32_t)c;
        fk_npl = c ? 0 : FK_MANY;
        file_src = 0; dc_cold_file_get(sa, 0, &file_src, 1); fk_npl = c ? 0 : FK_MANY;   /* asked for once, from the disc */
        file_src = FTAG(sa); dc_cold_file_put(sa, 0, &file_src);
        if (!dc_cold_file_held(sa, 0, -1) || l2_of[F + 1 + (uint32_t)c] || !l2_of[F] || !l2_of[50]) FAIL("drop %d: refused, or over the wrong page", c);
    }
    l2_nv -= L2_FLOOR;
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(fk_pl, 0, sizeof fk_pl); memset(play_pi, 0, sizeof play_pi); memset(next_try, 0, sizeof next_try); fk_zero(); fk_npl = 0;
    next_pg = np; next_n = nn; warm_pg = wp; warm_n = wn; ev_n = en;
}
static int d_busy; int dc_disc_idle(void) { return !d_busy; }
/* the event tier: read last, over file pages nobody asked for only; the raw tier takes its slots back at once, and then the drive comes to rest */
static void ev_slot(uint32_t s, uint32_t pg) { if (l2_page[s] != 0xFFFF) l2_drop(s); l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); vtag[blk(l2s[s])] = l2_sum[s] = PTAG(pg); l2_fl[s] = l2_flip; }
static void ev_poll(uint32_t n) { while (n--) { if (!next_f) { fpg[0] = 47; ftag[0] = 0xFFFF; } next_keep();   /* a frame to read into */ if (next_f) { next_rq.state = DC_DISC_REQ_OK; next_poll(); } } }
/* vm: the first two of the four pages are microcode behind the plays' (vm_pg), the sweep and the ranks treat them alike */
#define EVS(on) (vm_n = (on) && vm ? 2 : 0, vm_pg = 52, ev_pg = 52 + 2 * vm, ev_n = (on) ? 4 - 2 * vm : 0)
static void events(uint32_t vm) {
    fk_zero(); for (uint32_t i = 1; i < 6; i++) { fk_name(i, 700 + i, 0); }
    const uint32_t ep = ev_pg, en = ev_n, wn = warm_n, nn = next_n, L = L2_HEAD, F = FK_BASE + 1;
    play_on = 1; six(26, 51); next_n = 0; warm_n = 0; EVS(1); vu_n = 0; next_f = NULL;
    memset(l2_of, 0, sizeof l2_of); memset(play_pi, 0, sizeof play_pi); memset(ev_try, 0, sizeof ev_try); memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last);
    memset(fk_pl, 0, sizeof fk_pl); memset(fk_ls, 0, sizeof fk_ls); memset(fk_ah, 0, sizeof fk_ah); memset(fk_in, 0, sizeof fk_in); fk_npl = 0;
    for (uint32_t k = 0; k < NFR; k++) { fpg[k] = 0xFFFFFFFFu; ftag[k] = 0xFFFF; fpinned[k] = 0; }
    for (uint32_t i = 0; i < 6; i++) { l2_page[L + i] = 0xFFFF; fk_gen[1 + i] = (uint8_t)fk_now; }
    play_pi[50] = 1; fk_pl[1] = 2; fk_ls[2] = fk_ah[2] = 1;   /* the play's code, a file page it asked for twice, one of the list read ahead, three nobody asked for */
    ev_slot(L, 50); for (uint32_t i = 0; i < 5; i++) ev_slot(L + 1 + i, F + i);
    if (l2_due(F + 1) >= l2_due(52) || l2_due(52) >= l2_due(F + 2) || l2_due(50) >= l2_due(52)) FAIL("events: ranks");
    uint32_t r0 = n_read;
    d_busy = 1; ev_poll(20); d_busy = 0;
    if (n_read != r0) FAIL("events: a read while the drive was busy");
    ev_poll(60);
    if (n_read != r0 + 3 || !l2_of[52] || !l2_of[53] || !l2_of[54] || l2_of[55]) FAIL("events: %u reads for three slots", n_read - r0);
    if (!l2_of[50] || !l2_of[F] || !l2_of[F + 1]) FAIL("events: a page of the play went");
    /* the raw tier: takes them although they were filed just now, and nothing else that is in use */
    r0 = n_read; l2_nv += L2_FLOOR;
    for (uint32_t i = 0; i < 3; i++) { const uint32_t a = dc_cold_l2_give(0, ~0u); if (!a) FAIL("events: slot %u not given", i); else pvr_mem_free((void *)(uintptr_t)a); ev_poll(20); }
    if (dc_cold_l2_give(0, ~0u)) FAIL("events: a page in use given");
    if (l2_of[52] || l2_of[53] || l2_of[54] || !l2_of[50] || !l2_of[F] || !l2_of[F + 1]) FAIL("events: the wrong page went");
    if (n_read != r0) FAIL("events: %u reads without a slot", n_read - r0);
    /* slots come back and go again: two reads a page, then rest */
    for (uint32_t i = 0; i < 40; i++) {
        uint32_t s = L; while (l2s[s]) s++;
        l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_fl[s] = l2_flip; l2_nv++;
        ev_poll(12);
        const uint32_t a = dc_cold_l2_give(0, ~0u); if (a) pvr_mem_free((void *)(uintptr_t)a);
    }
    if (n_read == r0 || n_read - r0 > 5) FAIL("events: %u reads after the first three (four pages, two each)", n_read - r0);
    /* the raw tier takes a next page's idle slot, not a file page nobody asked for; the sweep does not fetch the next page back over a file page */
    { const uint32_t np = next_pg, wp = warm_pg; next_pg = warm_pg = 40; next_n = warm_n = 1; EVS(0);
      for (uint32_t i = 0; i < 2; i++) { uint32_t s = L; while (l2s[s]) s++; l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; ev_slot(s, i ? 40 : F + 3); l2_fl[s] = l2_flip - 100u; }
      const uint32_t a = dc_cold_l2_give(0, ~0u); if (!a || l2_of[40] || !l2_of[F + 3]) FAIL("raw: a file page went, or nothing"); if (a) pvr_mem_free((void *)(uintptr_t)a);
      if (dc_cold_l2_give(0, ~0u)) FAIL("raw: a file page given");
      r0 = n_read; memset(next_try, 0, sizeof next_try); ev_poll(12); if (n_read != r0 || !l2_of[F + 3]) FAIL("raw: the sweep fetched the page back");
      /* a file page dropped in play takes the slot of one nobody asked for */
      play_pi[52] = 1; PUT(777); if (!HELD(777) || l2_of[F + 3] || !l2_of[F]) FAIL("raw: a page dropped now was refused");
      { const uint32_t s = l2_of[FK_BASE + fk_find(777, 0)] - 1u; l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
      play_pi[52] = 0; next_pg = np; warm_pg = wp; next_n = warm_n = 0; EVS(1); }
    /* the game's own code, paged in this play, takes an event page's slot */
    { uint32_t s = L; while (l2s[s]) s++; l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; ev_slot(s, 52); play_pi[51] = 1; ftg[0] = PTAG(51);
      if (!l2_file(51, (const void *)(uintptr_t)FBASE) || l2_of[52]) FAIL("events: the play's code found no slot"); }
    l2_nv -= L2_FLOOR;
    for (uint32_t s = L; s < L2_MAX; s++) if (l2s[s]) { if (l2_page[s] != 0xFFFF) l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(fk_pl, 0, sizeof fk_pl); memset(fk_ls, 0, sizeof fk_ls); memset(fk_ah, 0, sizeof fk_ah); memset(play_pi, 0, sizeof play_pi); memset(ev_try, 0, sizeof ev_try);
    vm_n = 0; ev_pg = ep; ev_n = en; warm_n = wn; next_n = nn;
}
/* a play counts every file page the game asks for once: the ones no slot holds too, not the bases of deltas, not a page twice whose key was given away */
static void asked(void) {
    play_on = 1; fk_npl = 0; fk_zero(); memset(fk_pl, 0, sizeof fk_pl);
    for (uint32_t i = 0; i < 6; i++) { file_src = 0; dc_cold_file_get(900 + i, 0, &file_src, 0); }
    if (fk_npl || fk_find(900, 0) != FK_N) FAIL("asked: the base of a delta counts (%u)", fk_npl);
    for (uint32_t i = 0; i < 6; i++) { file_src = 0; dc_cold_file_get(900 + i % 3, 0, &file_src, 1); }
    if (fk_npl != 3) FAIL("asked: %u pages counted for 3", fk_npl);
    fk_zero(); memset(fk_pl, 0, sizeof fk_pl); file_src = 0; dc_cold_file_get(901, 0, &file_src, 1);
    if (fk_npl != 3) FAIL("asked: a page counted again after its key was given away");
}
/* 12 victim slots hold the next tier and code this play ran once; 24 file pages of the load are asked for once each: none of those goes, before or
 * after FK_MANY; a page that comes back takes a slot */
static void oneshot(void) {
    run(1); started = 0; memset(pk_e, 0, sizeof pk_e); memset(pk_b, 0, sizeof pk_b); memset(pk_fr, 0, sizeof pk_fr); pk_n = pk_short = 0;   /* these cases are about slots */
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last); fk_zero(); memset(fk_in, 0, sizeof fk_in); memset(fk_ah, 0, sizeof fk_ah); memset(l2_of, 0, sizeof l2_of);
    memset(play_pi, 0, sizeof play_pi); vu_n = 0; play_on = 1; l2_play_start();
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 12; s++) { l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; }
    for (uint32_t k = 0; k < NFR; k++) ftag[k] = 0xFFFF;
    const void *cp = (const void *)(uintptr_t)FBASE;
    for (uint32_t i = 0; i < 5; i++) { ftg[0] = PTAG(next_pg + i); l2_file(next_pg + i, cp); }
    for (uint32_t p = 50; p < 54; p++) { play_pi[p] = 1; ftg[0] = PTAG(p); l2_file(p, cp); }
    for (uint32_t i = 0; i < 24; i++) { file_src = 0; dc_cold_file_get(300 + i, 0, &file_src, 1); file_src = FTAG(300 + i); dc_cold_file_put(300 + i, 0, &file_src); }
    for (uint32_t i = 0; i < 5; i++) if (!l2_of[next_pg + i]) FAIL("oneshot: next page %u lost", next_pg + i);
    for (uint32_t p = 50; p < 54; p++) if (!l2_of[p]) FAIL("oneshot: play code page %u lost", p);
    for (uint32_t i = 0; i < 2; i++) { file_src = 0; dc_cold_file_get(323, 0, &file_src, 1); file_src = FTAG(323); dc_cold_file_put(323, 0, &file_src); }
    if (!dc_cold_file_held(323, 0, -1) || l2_due(FK_BASE + fk_find(323, 0)) >= l2_due(50)) FAIL("oneshot: a page asked for again has no slot or a low rank");
    for (uint32_t i = 0; i < 2; i++) dc_cold_file_get(500, 0, &file_src, 1);   /* never held: the second ask counts */
    if (fk_pl[fk_find(500, 0)] != 2) FAIL("oneshot: a second ask not noted");
    fk_pl[fk_find(323, 0)] = 0; file_src = 0; dc_cold_file_get(323, 0, &file_src, 1);   /* held: one hit is enough */
    if (fk_pl[fk_find(323, 0)] != 2) FAIL("oneshot: a hit not noted");
    /* back in play without a load: the periods stay; after a load they go */
    l2_per[50] = 400; l2_last[50] = (uint16_t)(l2_fc - 1u); l2_play_start();
    if (l2_per[50] != 400 || fk_npl) FAIL("play start without a load: period %u, %u pages asked for", l2_per[50], fk_npl);
    fk_now++; l2_play_start();
    if (l2_per[50] || l2_last[50]) FAIL("play start after a load: the period stays");
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    play_on = 0; memset(play_pi, 0, sizeof play_pi);
}
/* which slot l2_file takes: 6 victim slots, the frames hold pages 30..45 */
static void policy(uint32_t vm) {
    run(1); started = 0; memset(pk_e, 0, sizeof pk_e); memset(pk_b, 0, sizeof pk_b); memset(pk_fr, 0, sizeof pk_fr); pk_n = pk_short = 0;   /* these cases are about slots */
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last); fk_zero(); memset(fk_in, 0, sizeof fk_in); memset(fk_ah, 0, sizeof fk_ah); memset(l2_of, 0, sizeof l2_of);
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) { l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; }
    for (uint32_t k = 0; k < NFR; k++) ftag[k] = (uint16_t)(30 + k);
    const void *cp = (const void *)(uintptr_t)(cold_lo + 50 * DC_VM_FRAME);
    ftg[0] = PTAG(50); ftag[0] = 0xFFFF; cp = (const void *)(uintptr_t)FBASE;
    /* a page the game changed (odd offset): filed again with its new bytes; a file page keeps the copy it has */
    for (uint32_t eo = 0; eo < 2; eo++) {
        uint32_t w0, w1;
        file_src = FTAG(9); dc_cold_file_put(9, eo, &file_src); w0 = l2_victims;
        dc_cold_file_put(9, eo, &file_src); w1 = l2_victims - w0;
        if (w1 != eo || !dc_cold_file_held(9, eo, -1)) FAIL("policy: page 9+%u written %u times at its second drop", eo, w1);
    }
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) l2_drop(s);
    for (uint32_t sa = 1; sa <= 6; sa++) { file_src = FTAG(sa); dc_cold_file_put(sa, 0, &file_src); if (!dc_cold_file_held(sa, 0, -1)) FAIL("policy: file page %u not filed", sa); }
    if (l2_file(50, cp)) FAIL("policy: a code page replaced a dropped file page (only copy)");
    dc_cold_file_held(3, 0, 1);                           /* page 3 is back in an ANON frame */
    if (!l2_file(50, cp) || dc_cold_file_held(3, 0, -1)) FAIL("policy: the spare copy of file page 3 was not taken");
    for (uint32_t sa = 1; sa <= 6; sa++) if (sa != 3 && !dc_cold_file_held(sa, 0, -1)) FAIL("policy: file page %u lost", sa);
    dc_cold_file_held(5, 0, 1); file_src = FTAG(5); dc_cold_file_put(5, 0, &file_src);   /* dropped again: the only copy once more */
    ftg[0] = PTAG(51);
    if (!l2_file(51, cp) || l2_of[50] || !dc_cold_file_held(5, 0, -1)) FAIL("policy: 51 did not take the slot of code page 50 (nothing known about it)");
    ftag[1] = 51; ftg[0] = PTAG(52);                      /* 51 in a frame: its slot goes first, though it was used last */
    if (!l2_file(52, cp) || l2_of[51]) FAIL("policy: the slot of code page 51 (in a frame) was not taken");
    /* texture pressure takes the slot at the lowest address; the next tier's page in it moves into the slot of a page worth less */
    play_on = 1; memset(play_pi, 0, sizeof play_pi); memset(l2_per, 0, sizeof l2_per); fk_now++;
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) l2_drop(s);
    for (uint32_t k = 0; k < NFR; k++) ftag[k] = 0xFFFF;
    uint32_t low = L2_HEAD;
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) if (l2s[s] < l2s[low]) low = s;
    for (uint32_t s = L2_HEAD, p = 50; s < L2_HEAD + 6; s++) { const uint32_t pg = s == low ? 25 : p++; vtag[blk(l2s[s])] = l2_sum[s] = PTAG(pg); l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); }
    if (!l2_room(24, 0)) FAIL("policy: no room for a next page beside five unknown ones");
    if (l2_room(24, 1)) FAIL("policy: an only copy taken for a spare slot");
    const uint32_t nv0 = l2_nv; l2_nv += L2_FLOOR;        /* above the floor */
    dc_cold_l2_release_keep(DC_VM_FRAME);
    l2_nv -= L2_FLOOR;
    if (l2_nv != nv0 - 1 || l2s[low]) FAIL("policy: the slot at the lowest address was not released");
    if (!l2_of[25] || vtag[blk(l2s[l2_of[25] - 1])] != PTAG(25)) FAIL("policy: the next page left L2 with its slot");
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) if (l2s[s] && l2_page[s] != 0xFFFF && l2_page[s] != 25) { l2_drop(s); l2_page[s] = (uint16_t)(24 + s - L2_HEAD + (24 + s - L2_HEAD >= 25)); l2_of[l2_page[s]] = (uint8_t)(s + 1); }
    next_n = 8;
    if (l2_room(31, 0)) FAIL("policy: a next page asks for the slot of another one");
    next_n = 5; moves(); ranks(); asked(); ahead(); rawslots(); events(vm); six(50, 51);
    play_on = 0; next_n = 5;
    uint32_t n = 0;
    while (dc_cold_l2_yield()) n++;
    if (n != 6 || l2_nv) FAIL("policy: %u slots yielded, %u left", n, l2_nv);
}
/* pages in use find no slot: the next flip takes an idle frame of the compressed store, however little VRAM is free; not otherwise */
static void shortage(void) {
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(l2_of, 0, sizeof l2_of); memset(play_pi, 0, sizeof play_pi); memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last);
    for (uint32_t k = 0; k < NFR; k++) { fpg[k] = 0xFFFFFFFFu; ftag[k] = 0xFFFF; fpinned[k] = 0; }
    play_on = 1; next_f = NULL; vram_cap = NBLK; l2_gfail_flip = 0; l2_cap[0] = l2_cap[1] = 0; zgive = 0;
    for (uint32_t p = 45; p < 50; p++) { play_pi[p] = 1; slot_new(p, 0); }
    void *const cp = fpool; const uint32_t nv = l2_nv, z0 = n_zgive;
    l2_short = 0; zgive = 1; dc_cold_l2_grow(0);
    if (l2_nv != nv || zgive != 1) FAIL("shortage: a frame taken without one");
    play_pi[52] = 1; ftg[0] = PTAG(52); if (l2_file(52, cp) || !l2_short) FAIL("shortage: a page in use refused, and nobody told");
    dc_cold_l2_grow(0);
    if (l2_nv != nv + 1 || n_zgive != z0 + 1 || l2_short) FAIL("shortage: %u slots of %u", l2_nv, nv + 1);
    if (!l2_file(52, cp) || l2_short) FAIL("shortage: no slot after the flip");
    for (uint32_t p = 45; p < 50; p++) if (!l2_of[p]) FAIL("shortage: page %u went", p);
    l2_drop(l2_of[45] - 1u); play_pi[53] = 1; ftg[0] = PTAG(53); zgive = 1;
    if (!l2_file(53, cp) || l2_short) FAIL("shortage: told although a slot was empty");
    { const uint32_t ep = ev_pg, en = ev_n; ev_pg = 46; ev_n = 1; play_pi[46] = 0; play_pi[54] = 1; ftg[0] = PTAG(54); if (!l2_file(54, cp) || l2_of[46] || l2_short) FAIL("shortage: told although a guess went"); ev_pg = ep; ev_n = en; }
    play_pi[55] = 1; ftg[0] = PTAG(55); (void)l2_file(55, cp); play_on = 0; dc_cold_l2_grow(0);
    if (l2_nv != nv + 1 || l2_want) FAIL("shortage: a frame taken or asked for outside play");
    play_on = 1; l2_short = 1; zgive = 0; dc_cold_l2_grow(0); if (!l2_want) FAIL("shortage: the store had none, and the raw tier is not asked");
    { const uint32_t a = (uint32_t)(uintptr_t)vm_alloc(); if (!dc_cold_l2_take(a) || l2_want || l2_nv != nv + 2) FAIL("shortage: a raw slot's block"); }
    play_pi[56] = 1; ftg[0] = PTAG(56); if (!l2_file(56, cp) || l2_short) FAIL("shortage: the raw slot's block is not used");
    /* a second read ahead: an empty slot, not a spare copy's */
    play_on = 1; ftag[0] = 47; fpg[0] = 47;
    if (l2_room(31, 1)) FAIL("shortage: a spare read without a slot");
    ftag[1] = 47; if (!l2_of[47] || !l2_room(31, 0) || l2_room(31, 1)) FAIL("shortage: a spare copy's slot for a second read");
    l2_drop(l2_of[47] - 1u); if (!l2_room(31, 1)) FAIL("shortage: an empty slot refused");
    zgive = 0; l2_short = 0;
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
}
int main(int argc, char **argv) {
    uint32_t n = argc > 1 ? (uint32_t)atoi(argv[1]) : 300;
    for (uint32_t s = 1; s <= n && !fails; s++) run(s);
    if (!fails) { readahead(); oneshot(); policy(n & 1); shortage(); }
    if (!fails && !n_ahead) FAIL("no page was read ahead");
    printf("l2file_host: %u further parts by their own miss, %u frames filled up, %u parts L2 had lost, %u pages lost before their frame was mapped\n", n_part, n_fillup, n_orphan, n_gone);
    if (!n_part || !n_fillup) FAIL("no part was copied");
    if (n_orphan > n_part / 1000) FAIL("%u parts lost: a slot went before its frame was filled up", n_orphan);   /* damaged slots, a drop during the page-in */
    printf("l2file_host: packed pages: %u put, %u refused, %u gone, %u read (%u of them damaged), %u blocks taken, %u given back\n", pk_puts, pk_ref, pk_drops, pk_hits, n_pkbad, pk_ins, pk_outs);
    if (!pk_puts || !pk_drops || !pk_hits || !n_pkbad || !pk_outs || !n_ovread || !n_ovpk) FAIL("a way of the packed pages was not taken");
    printf("l2file_host: %u slots with bad memory retired\n", n_out);
    printf("l2file_host: overlay pages: %u read ahead, %u from their packed copy\n", n_ovread, n_ovpk);
    printf("l2file_host: %u steps, %u stages, %u trades (%u of microcode pages), %u head pages home, slots taken back %u, corrupt %u (caught %u), l2 hits %u, filed %u, refused %u (over spare copies %u), released %u, yielded %u, given %u, moved %u, read ahead %u of %u (%u not kept): %s\n",
           n_step, stage_n, n_trade, n_vu, n_home, unl_n, n_corrupt, l2_bad_r, l2_hits, l2_victims, l2_refused, l2_dupt, l2_released, n_yield, n_give, l2_moved, n_next, n_read, n_lost, fails || !n_vu || !n_give ? "FAILED" : "all pass");
    return fails != 0;
}
