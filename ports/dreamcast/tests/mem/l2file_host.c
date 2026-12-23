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
#define DC_VM_FRAME 65536u
#define DC_STAT_NS() 0ull
#define DC_CRUMB(a, b, c) ((void)0)
#define DC_PVRMEM_TOP(n) vm_alloc()
#pragma GCC diagnostic ignored "-Waddress"
#define DC_PVRMEM_CODE(n) vm_alloc()
static uint64_t host_ms;
static uint64_t timer_ms_gettime64(void) { return host_ms += 100; }
static uint32_t dc_pvrmem_other_peak(uint32_t *now) { *now = 0; return 0; }
static void dc_pvrmem_not_code(void *p) { (void)p; }
static int irq_off, fails, depth;
static uint32_t rng = 1;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
#define FAIL(...) do { if (fails++ < 20) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static void preempt(void);
static int irq_disable(void) { int o = irq_off; irq_off = 1; return o; }
static void irq_restore(int o) { irq_off = o; if (!o) preempt(); }
/* fake addresses, never dereferenced: VRAM blocks, the frame pool, the .cold window */
#define NBLK 160u
#define VBASE 0x05000000u
#define VPITCH (DC_VM_FRAME + 64u)
#define FBASE 0x0C000000u
#define NFR 16u
#define PINMAX 11u
static uint32_t cold_lo = 0x20000000u, cold_hi = 0x20000000u + 60u * DC_VM_FRAME;
#define NPG 60u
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
static uint32_t blk(const void *p) { uint32_t a = (uint32_t)(uintptr_t)p - VBASE; if (a % VPITCH || a / VPITCH >= NBLK) { FAIL("bad VRAM address %p", p); return 0; } return a / VPITCH; }
static void pvr_mem_free(void *p) { uint32_t b = blk(p); if (!vused[b]) FAIL("double free"); vused[b] = 0; vtag[b] = 0xF4EE0000u; nblk_used--; }
static uint32_t src_tag(const void *p) {
    uintptr_t a = (uintptr_t)p;
    if (p == &file_src) return file_src;
    if (a >= FBASE && a < FBASE + NFR * DC_VM_FRAME) return ftg[(a - FBASE) / DC_VM_FRAME];
    if (a >= cold_lo && a < cold_hi) {                    /* a virtual address: the page must be pinned in a frame */
        uint32_t pg = (uint32_t)(a - cold_lo) / DC_VM_FRAME;
        for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == pg) { if (!fpinned[k]) FAIL("copy of page %u, not pinned", pg); return ftg[k]; }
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
static void vram_move(void *dst, const void *src) {       /* slot -> slot (l2_move) */
    uint32_t b = blk(src), t = vtag[b], d = blk(dst);
    vtag[d] = 0xBAD00000u;
    preempt();
    if (!vused[b] || vlent[b] || vtag[b] != t) FAIL("the slot changed during its move");
    if (!vused[d] || vlent[d]) FAIL("move into a slot freed / lent");
    vtag[d] = t;
}
static uint32_t sum64k(const void *p) { return src_tag(p); }
static uint32_t *pg_sum, pg_nsum;
static uint32_t l2_copy_sum(void *dst, const void *src) {
    uint32_t b = blk(src), t = vtag[b];
    preempt();
    if (!vused[b] || vlent[b]) FAIL("VRAM read while freed / lent");
    if (vtag[b] != t) FAIL("slot rewritten during a read");
    if ((uintptr_t)dst == (uintptr_t)&file_src) file_src = t;
    else ftg[((uintptr_t)dst - FBASE) / DC_VM_FRAME] = t;
    return t;
}
static int dc_vm_zr_lend(uint32_t a) { preempt(); if (rnd(10) == 0) return 0; uint32_t b = blk((void *)(uintptr_t)a); if (vlent[b]) FAIL("lent twice"); vlent[b] = 1; vtag[b] = 0x2F2F2F2Fu; return 1; }
static int dc_vm_zr_reclaim(uint32_t a) { if (rnd(3) == 0) return 0; uint32_t b = blk((void *)(uintptr_t)a); if (!vlent[b]) FAIL("reclaim of a slot not lent"); vlent[b] = 0; preempt(); return 1; }
static uint32_t cool_rot;
static uint32_t dc_vm_pin_cool(unsigned cool, unsigned skip) {
    for (uint32_t k = 0, n = 0; k < NFR; k++) { uint32_t f = (k + cool_rot) % NFR; if (fpinned[f] && n++ == skip) return cold_lo + fpg[f] * DC_VM_FRAME; }
    return 0;
}
static unsigned npin(void) { unsigned n = 0; for (uint32_t k = 0; k < NFR; k++) n += fpinned[k]; return n; }
static int dc_vm_pin(uint32_t va, uint32_t size, int on) {
    uint32_t pg = (va - cold_lo) / DC_VM_FRAME;
    (void)size;
    for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == pg) {
        if (on && !fpinned[k] && npin() >= PINMAX) return 0;
        int c = fpinned[k] != on; fpinned[k] = (uint8_t)on; return on ? 1 : c;
    }
    return 0;
}
static void play_count(uint32_t pg) { (void)pg; }
static int qprintf(const char *f, ...) { (void)f; return 0; }
#define printf qprintf
#include "l2file_body.inc"
#undef printf
static uint16_t ftag_s[NFR];
static int in_pager, in_rep, in_tex, in_file, in_next, playing, corrupt_on;
static uint32_t n_yield, n_step, n_home, n_trade, n_corrupt, n_spare, n_vic;
#define PTAG(pg) (0x1000u + (pg))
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
        copies += l2_busy[s];
        if (l2_busy[s] > 5) FAIL("%s: slot %u busy %u", w, s, l2_busy[s]);
        if (s >= L2_HEAD) nv += l2s[s] != NULL;
        if (!l2s[s] && (l2_page[s] != 0xFFFF || l2_busy[s])) FAIL("%s: slot %u without a block holds %u busy %u", w, s, l2_page[s], l2_busy[s]);
        if (l2_page[s] == 0xFFFF) continue;
        if (s < L2_HEAD && l2_page[s] != s) FAIL("%s: head slot %u holds %u", w, s, l2_page[s]);
        if (l2_of[l2_page[s]] != s + 1) { n_spare++; if (s < L2_HEAD || !in_pager) FAIL("%s: slot %u holds %u, l2_of names %d (lost)", w, s, l2_page[s], (int)l2_of[l2_page[s]] - 1); }
    }
    if (nv != l2_nv) FAIL("%s: l2_nv %u, %u blocks", w, l2_nv, nv);
    if (copies > 6) FAIL("%s: %u copies running", w, copies);
}
/* the pager: page pg into an unpinned frame */
static int page_in(uint32_t pg) {
    for (uint32_t k = 0; k < NFR; k++) if (fpg[k] == pg) return 1;
    if (in_pager) return 0;
    in_pager = 1;
    uint32_t k, n = 0;
    do k = rnd(NFR); while (fpinned[k] && ++n < 1000);
    if (fpinned[k]) { in_pager = 0; return 0; }
    uint32_t out = fpg[k];
    fpg[k] = 0xFFFFFFFFu;                                 /* unmapped: nobody can pin it any more */
    void *dst = (void *)(uintptr_t)(FBASE + k * DC_VM_FRAME);
    l2_note(pg);
    l2_victim(dst);
    if (out < L2_HEAD && l2_of[out] == out + 1) n_home++;
    if (l2_get(pg, dst)) ftg[k] = PTAG(pg);               /* the disc */
    if (ftg[k] != PTAG(pg)) FAIL("page-in of %u delivered %08x", pg, ftg[k]);
    ftag[k] = (uint16_t)pg; fpg[k] = pg;
    in_pager = 0;
    return 1;
}
static void file_op(void) {
    if (in_file) return;
    in_file = 1;
    uint32_t sa = 1 + rnd(150);
    if (rnd(4) == 0) dc_cold_file_held(sa, 0, (int)rnd(3) - 1);
    if (rnd(2)) { file_src = FTAG(sa); dc_cold_file_put(sa, 0, &file_src); }
    else { file_src = 0; if (!dc_cold_file_get(sa, 0, &file_src) && file_src != FTAG(sa)) FAIL("file page %u delivered %08x", sa, file_src); }
    in_file = 0;
}
static void tex_op(void) {
    if (in_tex) return;
    in_tex = 1;
    switch (rnd(8)) {
    case 0: dc_cold_l2_release_idle(rnd(4) * DC_VM_FRAME); break;
    case 1: dc_cold_l2_release_keep(rnd(4) * DC_VM_FRAME); break;
    case 2: if (rnd(6) == 0) dc_cold_l2_release((1 + rnd(12)) * DC_VM_FRAME); break;
    case 4: if (rnd(4) == 0) {                            /* a slot for the ANON pool (dc_vmem.c rt_last), back to VRAM at once here */
            const uint32_t nv = l2_nv, a = dc_cold_l2_yield();
            if (a) { if (l2_nv != nv - 1) FAIL("yield: %u slots of %u", l2_nv, nv); pvr_mem_free((void *)(uintptr_t)a); n_yield++; }
        }
        break;
    case 3: dc_cold_l2_release_span(1 + rnd(3 * DC_VM_FRAME), (int)rnd(2)); break;
    default: l2_cap[0] = l2_cap[1] = ~0u; dc_cold_l2_grow(rnd(24) * VPITCH);
    }
    in_tex = 0;
}
static void corrupt(void) {                               /* a VRAM word of a filed victim or head slot flips (row F) */
    uint32_t s = rnd(L2_MAX);
    if (l2s[s] && l2_page[s] != 0xFFFF && !l2_busy[s]) { vtag[blk(l2s[s])] = 0xC0220000u; n_corrupt++; }
}
static uint32_t ph_v[PH_MAX], ph_k, stage_n, unl_n;
static void rep_op(void) {                                /* play_watch */
    if (in_rep) return;
    in_rep = 1;
    if (!playing) {
        if (l2_lent) l2_reclaim(held_pg != 0);
        uint32_t keep = lend_pg & l2_lent;
        for (uint32_t back = held_pg & ~keep, p = 0; back; p++, back >>= 1) if (back & 1u) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0);
        held_pg = keep; lend_pg = keep;
        if (rnd(4) == 0) {                                /* a stage: pin a list of head pages, then lend their slots */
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
            else if (ph_trade(va, 4 + rnd(60))) { ph_v[ph_k++] = va; n_trade++; }
        }
    } else {                                              /* play end */
        if (l2_lent) l2_reclaim(1);
        uint32_t keep = lend_pg & l2_lent;
        for (uint32_t p = 0; p < L2_HEAD; p++) if (!(keep >> p & 1u)) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0);
        held_pg = keep;
        for (uint32_t k = 0; k < ph_k; k++) dc_vm_pin(ph_v[k], 1, 0);
        ph_k = 0; lend_pg = keep; playing = 0; stage_n++;
    }
    in_rep = 0;
}
/* next_keep: a page of the next tier read into a frame no thread maps, then filed */
static uint32_t n_next;
static void next_op(void) {
    if (in_next || in_pager) return;
    in_next = 1;
    for (uint32_t pg = next_pg; pg < next_pg + next_n; pg++) {
        uint32_t k = 0;
        while (k < NFR && fpg[k] != pg) k++;
        if (l2_of[pg] || k < NFR) continue;
        if (!l2_room(pg, (int)rnd(2))) continue;
        for (k = 0; k < NFR && (fpinned[k] || fpg[k] == 0xFFFFFFFFu); k++);
        if (k == NFR) break;
        in_pager = 1;                                     /* dc_vm_frame_take: under the pager lock */
        void *dst = (void *)(uintptr_t)(FBASE + k * DC_VM_FRAME);
        fpg[k] = 0xFFFFFFFFu; l2_victim(dst);
        in_pager = 0;
        fpinned[k] = 1;                                   /* busy: no page-in takes it */
        ftg[k] = PTAG(pg); preempt();
        if (l2_file(pg, dst)) n_next++;
        fpinned[k] = 0;
        break;
    }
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
    default: page_in(rnd(3) ? rnd(NPG) : rnd(L2_HEAD));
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
    in_pager = in_rep = in_tex = in_file = in_next = playing = 0; next_pg = 24; next_n = 5; warm_pg = 24; warm_n = 15; play_on = 0;
    memset(play_pi, 0, sizeof play_pi); memset(cd_gen, 0, sizeof cd_gen); for (uint32_t i = 0; i < 6; i++) play_pi[rnd(NPG)] = 1; corrupt_on = seed & 1;
    memset(l2s, 0, sizeof l2s); memset(l2_of, 0, sizeof l2_of); memset(l2_busy, 0, sizeof l2_busy); memset(l2_last, 0, sizeof l2_last);
    memset(l2_per, 0, sizeof l2_per); memset(fkey, 0, sizeof fkey); memset(fk_busy, 0, sizeof fk_busy); memset(fk_in, 0, sizeof fk_in);
    memset(vused, 0, sizeof vused); memset(vlent, 0, sizeof vlent); memset(fpinned, 0, sizeof fpinned);
    nblk_used = 0; l2_nv = 0; l2_lent = lend_pg = held_pg = 0; l2_gfail_flip = 0; l2_flip = 1000; ph_k = 0; vram_cap = L2_HEAD + 4 + rnd(40);
    for (uint32_t i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    for (uint32_t p = 0; p < L2_HEAD; p++) { l2s[p] = vm_alloc(); vtag[blk(l2s[p])] = PTAG(p); l2_sum[p] = PTAG(p); l2_page[p] = (uint16_t)p; l2_of[p] = (uint8_t)(p + 1); }
    l2_head = L2_HEAD; ftag = ftag_s; fpool = (uint8_t *)(uintptr_t)FBASE; nfpool = NFR;
    for (uint32_t k = 0; k < NFR; k++) { fpg[k] = 30 + k; ftag[k] = (uint16_t)(30 + k); ftg[k] = PTAG(30 + k); }
    started = 1;
    for (int i = 0; i < 4000 && !fails; i++) { one(); check("step"); n_step++; }
    /* all threads idle */
    started = 0;
    for (uint32_t s = 0; s < L2_MAX; s++) if (l2_busy[s]) FAIL("seed %u: slot %u left busy %u", seed, s, l2_busy[s]);
    for (uint32_t k = 0; k < FK_N; k++) if (fk_busy[k]) FAIL("seed %u: key %u left busy", seed, k);
    for (int i = 0; i < 200 && (playing || l2_lent || held_pg); i++) { if (playing) { while (playing) rep_op(); } else { l2_reclaim(held_pg != 0); uint32_t keep = lend_pg & l2_lent; for (uint32_t p = 0; p < L2_HEAD; p++) if (!(keep >> p & 1u)) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0); held_pg = lend_pg = keep; } }
    if (l2_lent) FAIL("seed %u: slots still lent %x", seed, l2_lent);
    for (uint32_t k = 0; k < NFR; k++) fpinned[k] = 0;
    for (uint32_t p = 0; p < L2_HEAD; p++) page_in(p);
    for (uint32_t p = 0; p < 3 * NPG; p++) page_in(L2_HEAD + p % (NPG - L2_HEAD));   /* evict them */
    for (uint32_t k = 0; k < NFR; k++) if (fpg[k] < L2_HEAD) { uint32_t q = fpg[k]; fpg[k] = 0xFFFFFFFFu; l2_victim((void *)(uintptr_t)(FBASE + k * DC_VM_FRAME)); (void)q; }
    for (uint32_t p = 0; p < L2_HEAD; p++) if (l2_of[p] != p + 1 || l2_page[p] != p) FAIL("seed %u: head slot %u lost (l2_of %u, holds %u)", seed, p, l2_of[p], l2_page[p]);
    check("end");
    if (fails) printf("seed %u failed\n", seed);
}
/* which slot l2_file takes: 6 victim slots, the frames hold pages 30..45 */
static void policy(void) {
    run(1); started = 0;
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (l2s[s]) { l2_drop(s); pvr_mem_free(l2s[s]); l2s[s] = NULL; l2_nv--; }
    memset(l2_per, 0, sizeof l2_per); memset(l2_last, 0, sizeof l2_last); memset(fkey, 0, sizeof fkey); memset(fk_in, 0, sizeof fk_in); memset(l2_of, 0, sizeof l2_of);
    for (uint32_t s = L2_HEAD; s < L2_HEAD + 6; s++) { l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; }
    for (uint32_t k = 0; k < NFR; k++) ftag[k] = (uint16_t)(30 + k);
    const void *cp = (const void *)(uintptr_t)(cold_lo + 50 * DC_VM_FRAME);
    ftg[0] = PTAG(50); ftag[0] = 0xFFFF; cp = (const void *)(uintptr_t)FBASE;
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
    play_on = 0; next_n = 5;
    for (uint32_t s = L2_HEAD; s < L2_MAX; s++) if (!l2s[s]) { l2s[s] = vm_alloc(); l2_page[s] = 0xFFFF; l2_nv++; break; }
    uint32_t n = 0;
    while (dc_cold_l2_yield()) n++;
    if (n != 6 || l2_nv) FAIL("policy: %u slots yielded, %u left", n, l2_nv);
}
int main(int argc, char **argv) {
    uint32_t n = argc > 1 ? (uint32_t)atoi(argv[1]) : 300;
    for (uint32_t s = 1; s <= n && !fails; s++) run(s);
    if (!fails) policy();
    printf("l2file_host: %u steps, %u stages, %u trades, %u head pages home, slots taken back %u, corrupt %u (caught %u), l2 hits %u, filed %u, refused %u (over spare copies %u), released %u, yielded %u, moved %u, read ahead %u: %s\n",
           n_step, stage_n, n_trade, n_home, unl_n, n_corrupt, l2_bad_r, l2_hits, l2_victims, l2_refused, l2_dupt, l2_released, n_yield, l2_moved, n_next, fails ? "FAILED" : "all pass");
    return fails != 0;
}
