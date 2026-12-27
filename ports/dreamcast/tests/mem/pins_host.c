/* Host test of the pins of stage play (src/mem/dc_cold.c play_hot / play_storm / ph_trade, src/mem/dc_vmem.c frame clock and dc_vm_pin*).
 * TEST ONLY: sh tests/mem/pins_host.sh cuts the functions out of both files.  A page is a number, an update a list of pages run in
 * order; a page not in a frame costs a copy.  The cases are the ones a console run cannot repeat at will. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define DC_VM_FRAME 65536u
#define DC_VM_PIN_SPARE 6u
#define DC_OVL_VA 0x60000000u
#define DC_OVL_L2KEY 256u
#define FK_BASE 512u
#define DC_OVL_MAXPG 32u
#define NONE 0xFFFFu
#define PT_PART 0x8000u
#define K_PAGED 1
#define HEAD 22u
static int irq_disable(void) { return 0; }
static void irq_restore(int o) { (void)o; }
/* --- dc_vmem.c --- */
typedef struct { int16_t region; uint8_t ref, busy; uint16_t page, have; uint32_t ld; } frame_t;
typedef struct { uint32_t va, size; int kind; uint16_t pt[512]; void *part; } region_t;
static region_t reg[2] = { { 0x40000000u, 200u << 16, K_PAGED, {0} }, { DC_OVL_VA, 256u << 16, K_PAGED, {0} } };
static region_t *find(uint32_t va) { for (int i = 0; i < 2; i++) if (va - reg[i].va < reg[i].size) return &reg[i]; return 0; }
static frame_t fr[32];
static unsigned nfr = 25, hand;
static uint32_t tlb_gen = 1;
static struct { uint32_t done, skip; } tfs;
static struct { uint32_t evictions; } dc_vm_stats;
static void tlb_flush_dyn(void) { tlb_gen++; }
static void pg_whole(region_t *r, uint32_t page) { (void)r; (void)page; }   /* every frame here is whole */
/* no mixed frames here (parts_host) */
static uint32_t mx_n, mx_solid; static uint8_t mx_f[4];
static void mx_off(void) { }
static void pg_touch(uint32_t va) { (void)va; }
static int mx_page(uint32_t va, int drop) { (void)va; (void)drop; return 0; }
#include "pins_vm.inc"
/* --- dc_cold.c --- */
static uint32_t cold_lo = 0x40000000u, cold_hi = 0x40000000u + (200u << 16);
static uint32_t l2_head = HEAD, l2_lent, lend_pg, l2_flip, fails, copies;
static uint8_t l2_of[FK_BASE + 1], l2_busy[128], play_win[512];
static uint32_t ps_n, ps_gen;
static void dc_vm_flush(void) { tlb_flush_dyn(); }
static const uint32_t play_on = 1;
static uint32_t n_filed;
static const uint32_t vu_pg = 81, vu_n = 3;
static int l2_file(uint32_t pg, const void *src) { (void)src; n_filed++; if (!l2_of[pg]) l2_of[pg] = 100; return 1; }
static int l2_unlend(uint32_t p, int copy) { (void)copy; l2_lent &= ~(1u << p); return 1; }
static int dc_overlay_contains(uint32_t a) { return a - DC_OVL_VA < 256u << 16; }
static void touch_va(uint32_t va);
#define TOUCH(va) touch_va(va)
static int quiet(const char *f, ...) { (void)f; return 0; }
#define printf quiet
#include "pins_cold.inc"
#undef printf
#define PG(k) ((k) < 256u ? cold_lo + (k) * DC_VM_FRAME : DC_OVL_VA + ((k) - 256u) * DC_VM_FRAME)
static int storm_on = 1;
static void touch_va(uint32_t va) {                       /* the page runs: a UTLB load if no translation since the last flush, a page-in if it has no frame */
    region_t *r = find(va);
    const uint32_t page = (va - r->va) / DC_VM_FRAME;
    unsigned i = r->pt[page];
    if (i == NONE) {
        i = pick_victim();
        evict(i);
        fr[i].region = (int16_t)(r - reg); fr[i].page = (uint16_t)page; fr[i].have = 0xFFFF; r->pt[page] = (uint16_t)i; copies++;
        const uint32_t k = ph_key(va);
        if (play_win[k] < 255) play_win[k]++;
        ps_n++;
        fr[i].ref = 1; fr[i].ld = tlb_gen;
    } else if (fr[i].ld != tlb_gen) { fr[i].ref = 1; fr[i].ld = tlb_gen; }
}
#define KEEP 8u                                           /* the hold time asked for, not dc_cold.c's PH_KEEP */
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static uint32_t t_on[FK_BASE], t_off[FK_BASE]; static uint8_t was[FK_BASE];
static int pinned(uint32_t k);
static void watch(void) {                                 /* every pin that came or went at this look, and how long after its last change */
    for (uint32_t k = 0; k < FK_BASE; k++) {
        if (k >= 200 && k < 256) continue;
        const int p = pinned(k);
        if (p && !was[k]) { CHECK(!t_off[k] || l2_flip - t_off[k] >= KEEP, "page %u pinned again after %u flips", k, l2_flip - t_off[k]); t_on[k] = l2_flip; }
        if (!p && was[k]) { CHECK(!t_on[k] || l2_flip - t_on[k] >= KEEP, "page %u lost its pin after %u flips", k, l2_flip - t_on[k]); t_off[k] = l2_flip; }
        was[k] = (uint8_t)p;
    }
}
static uint32_t late;                                     /* page-ins the woken thread comes late by (its time slice) */
static void run(uint32_t k) {
    touch_va(PG(k));
    if (storm_on && ps_n >= PS_MIN + late) { play_storm(); watch(); }
}
static void flip(void) {                                  /* dc_cold_l2_grow */
#include "pins_flip.inc"
}
static uint32_t update(const uint16_t *p, unsigned n, unsigned rounds) {   /* one game update; the copies it cost */
    const uint32_t c = copies;
    for (unsigned r = 0; r < rounds; r++) for (unsigned i = 0; i < n; i++) run(p[i]);
    flip();
    return copies - c;
}
static unsigned pins(void) { unsigned n = 0; for (unsigned i = 0; i < nfr; i++) n += fr[i].busy == 2; return n; }
static int pinned(uint32_t k) { region_t *r = find(PG(k)); const uint16_t i = r->pt[(PG(k) - r->va) / DC_VM_FRAME]; return i != NONE && fr[i].busy == 2; }
static void start(const uint16_t *list, unsigned n) {     /* play_watch: the stage list is pinned, the head slots of its pages are lent */
    memset(fr, 0, sizeof fr); for (unsigned i = 0; i < 32; i++) fr[i].region = -1;
    memset(reg[0].pt, 0xFF, sizeof reg[0].pt); memset(reg[1].pt, 0xFF, sizeof reg[1].pt);
    memset(l2_of, 0, sizeof l2_of); memset(play_win, 0, sizeof play_win); memset(ph_gone, 0, sizeof ph_gone); memset(pin_use, 0, sizeof pin_use);
    for (uint32_t p = 0; p < HEAD; p++) l2_of[p] = (uint8_t)(p + 1);
    hand = 0; tlb_gen = 1; l2_flip = 1000; ph_n = ph_tot = ph_swaps = ph_unlent = ph_noroom = 0; l2_lent = lend_pg = 0; n_filed = 0; late = 0; storm_on = 1;
    for (unsigned i = 0; i < n; i++) { touch_va(PG(list[i])); dc_vm_pin(PG(list[i]), 1, 1); if (list[i] < HEAD && pinned(list[i])) { l2_lent |= 1u << list[i]; lend_pg |= 1u << list[i]; l2_of[list[i]] = 0; } }
    memset(play_win, 0, sizeof play_win); ps_n = 0; ps_gen = tlb_gen; ep_gen[0] = ep_gen[1] = 0; copies = 0;
    memset(t_on, 0, sizeof t_on); memset(t_off, 0, sizeof t_off); for (uint32_t k = 0; k < FK_BASE; k++) was[k] = (k < 200 || k >= 256) && pinned(k);
}
static void sane(void) {                                  /* after any run */
    for (uint32_t k = 0; k < ph_n; k++) {
        CHECK(pinned(ph_key(ph_va[k])), "page %u is in ph_va without a pin", ph_key(ph_va[k]));
        for (uint32_t j = 0; j < k; j++) CHECK(ph_va[j] != ph_va[k], "page %u is twice in ph_va", ph_key(ph_va[k]));
    }
    for (uint32_t k = 0; k < PH_VA; k++) if (ph_gone[k].va) CHECK(l2_of[ph_key(ph_gone[k].va)], "page %u lost its pin without a copy in VRAM: it comes back from the disc", ph_key(ph_gone[k].va));
}
int main(void) {
    /* mission 102: enemy overlay 256 / 257 and microcode 81-83 are pinned and never run; 23 pages run in every update, in 14 rounds */
    static const uint16_t list[] = { 256, 257, 81, 82, 83, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 };
    static const uint16_t u102[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 22, 23, 26, 256 + 88 };
    static const uint16_t before[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    const unsigned nl = sizeof list / 2, n102 = sizeof u102 / 2, nb = sizeof before / 2;
    uint32_t c[12], idle;
    for (late = 0; late <= 12; late += 6) {
        const uint32_t l = late;
        start(list, nl); late = l;
        CHECK(pins() == 19, "%u pins at the start", pins());
        for (int i = 0; i < 40; i++) idle = update(before, nb, 3);
        CHECK(idle == 0 && ph_swaps == 0, "before the change: %u copies, %u swaps", idle, ph_swaps);
        for (int i = 0; i < 12; i++) c[i] = update(u102, n102, 14);
        printf("late %u: copies per update %u %u %u %u .. %u, %u swaps\n", late, c[0], c[1], c[2], c[3], c[11], ph_swaps);
        CHECK(c[0] <= 2 * (PS_MIN + l) + 8 && c[1] <= 8 && c[11] == 0,   /* two looks */ "the new phase still pages: %u %u .. %u", c[0], c[1], c[11]);
        CHECK(pinned(256 + 88) || find(PG(256u + 88))->pt[88] != NONE, "the boss overlay's page is not in");
        CHECK(pins() == 19, "%u pins", pins());
        sane();
        for (uint32_t k = 0; k < 14; k++) CHECK(pinned(k), "page %u, run in every update, lost its pin", k);
    }
    /* a play of several phases, each with 17 pages of its own (six are common): the pins the last phase gained must go too (review of dd67fd4b0) */
    start(list, nl);
    for (int ph = 0; ph < 4; ph++) {
        uint16_t p[23]; for (int i = 0; i < 23; i++) p[i] = (uint16_t)(i < 6 ? i : 22 + ph * 24 + i);
        for (int u = 0; u < 200; u++) { if (u && !(u % 40)) { play_hot(0); watch(); dc_vm_pin_sample(); } c[ph] = update(p, 23, 14); }
        CHECK(c[ph] == 0, "phase %d still pages: %u copies an update", ph, c[ph]); sane();
    }
    printf("four phases: copies per update at the end %u %u %u %u, %u swaps, %u pages gained and held\n", c[0], c[1], c[2], c[3], ph_swaps, ph_n);
    CHECK(ph_n <= PH_VA, "ph_va overrun: %u", ph_n);
    /* control: without play_storm the same updates go on paging (the 2 s look is not reached here) */
    start(list, nl); storm_on = 0;
    for (int i = 0; i < 40; i++) update(before, nb, 3);
    for (int i = 0; i < 3; i++) c[i] = update(u102, n102, 14);
    printf("without play_storm: %u %u %u\n", c[0], c[1], c[2]);
    CHECK(c[1] >= 100, "control: no storm to cure (%u copies)", c[1]);
    /* more pages in every update than frames: nothing to gain, so no pin may move back and forth */
    uint16_t big[40]; for (unsigned i = 0; i < 40; i++) big[i] = (uint16_t)i;
    start(list, nl);
    for (int i = 0; i < 300; i++) c[0] = update(big, 40, 2);
    printf("40 pages an update: %u copies, %u swaps\n", c[0], ph_swaps);
    CHECK(ph_swaps <= 12, "flutter: %u swaps in 300 updates", ph_swaps);
    /* two scenes in turn every update, every 5 and every 40 updates: swaps bounded by PH_KEEP, copies no worse than without */
    static const uint16_t sa[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 30, 31, 32, 33, 34, 35, 36 }, sb[] = { 0, 1, 2, 3, 4, 5, 6, 7, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49 };
    for (int per = 1; per <= 40; per = per == 1 ? 5 : per == 5 ? 6 : per == 6 ? 40 : 99) {
        uint32_t t[2];
        for (int on = 0; on < 2; on++) {
            start(list, nl); storm_on = on; t[on] = 0;
            for (int i = 0; i < 400; i++) t[on] += (i / per) & 1 ? update(sb, sizeof sb / 2, 3) : update(sa, sizeof sa / 2, 3);
            for (unsigned i = 0; i < nfr; i++) CHECK(fr[i].region < 0 || reg[fr[i].region].pt[fr[i].page] == i, "frame %u and the page table disagree", i);
        }
        sane();
        printf("two scenes, %d updates each: %u copies without, %u with, %u swaps\n", per, t[0], t[1], ph_swaps);
        CHECK(t[1] <= t[0], "more copies: %u -> %u", t[0], t[1]);
        CHECK(ph_swaps <= 400 / KEEP * PH_MAX, "%u swaps", ph_swaps);
    }
    /* random scenes of 1-16 updates on 14-30 of 48 pages, pages coming back soon after they left: the hold time decides here */
    uint32_t rng = 1, sum[2] = { 0, 0 }, sw = 0, nf = 0;
#define RND(n) (rng ^= rng << 13, rng ^= rng >> 17, rng ^= rng << 5, rng % (n))
    for (uint32_t seed = 1; seed <= 60; seed++) for (int on = 0; on < 2; on++) {
        rng = seed * 2654435761u | 1u;
        start(list, nl); storm_on = on;
        for (int sc = 0; sc < 60; sc++) {
            uint16_t p[48]; unsigned n = 0; const unsigned want = 14 + RND(17), len = 1 + RND(16);
            for (unsigned k = 0; k < 48; k++) if (RND(48) < want) p[n++] = (uint16_t)k;
            for (unsigned u = 0; u < len; u++) sum[on] += update(p, n, 2);
        }
        sane(); if (on) sw += ph_swaps, nf += n_filed;
    }
    printf("random scenes: %u copies without, %u with, %u swaps, %u pages filed for them\n", sum[0], sum[1], sw, nf);
    CHECK(sum[1] + nf <= sum[0], "more copies: %u -> %u + %u", sum[0], sum[1], nf);
    /* play end and restart: play_watch unpins its list and ph_va; no pin may be left */
    start(list, nl);
    for (int i = 0; i < 20; i++) update(before, nb, 3);
    for (int i = 0; i < 20; i++) update(u102, n102, 14);
    for (unsigned i = 0; i < nl; i++) dc_vm_pin(PG(list[i]), 1, 0);
    for (uint32_t k = 0; k < ph_n; k++) dc_vm_pin(ph_va[k], 1, 0);
    CHECK(pins() == 0, "%u pins left after the play", pins());
    printf(fails ? "pins_host: %u failures\n" : "pins_host: all pass\n", fails);
    return fails != 0;
}
