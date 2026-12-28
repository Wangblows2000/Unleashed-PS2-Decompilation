/* Host test of dc_cold_l2_release_span's run selection (src/mem/dc_cold.c).  TEST ONLY.
 * tests/mem/l2span_host.sh cuts the function out of dc_cold.c into build-mem/l2span_body.inc; the tables it reads are
 * defined here (dc_pvrmem_span is the real one, with a hole list of the test).  Cases: neighbours, a foreign block between slots, free holes between slots, busy slots, the least recently used run,
 * pages a frame also holds, the L2_FLOOR rule (victim slots, empty ones included), code 0 (no unique page in the run),
 * one-slot requests, no run. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define DC_VM_FRAME 65536u
#define L2_HEAD 22u
#define L2_MAX 128u
#define L2_FLOOR 8u
#define FK_BASE 512u                                     /* file pages: keys 512 + k */
#define FK_N 96u
#define L2_IDLE_FLIPS 64u
static uint8_t *l2s[L2_MAX], l2_of[FK_BASE + FK_N], l2_busy[L2_MAX], fk_ah[FK_N], fk_ls[FK_N], fk_pl[FK_N], fk_gen[FK_N], fk_now, fk_in[FK_N];
#ifndef L2_BIT
#define L2_BIT(m, i) ((m)[(i) >> 3] >> ((i) & 7) & 1)
#endif
static uint16_t l2_page[L2_MAX], *ftag, ftag_[64];
static uint32_t l2_use[L2_MAX], l2_nv, l2_released, l2_span, l2_floor_hits, nfpool;
static int irq_disable(void) { return 0; }
static void irq_restore(int o) { (void)o; }
static uint8_t *freed[L2_MAX]; static uint32_t nfreed;
static uint32_t l2_flip, l2_fl[L2_MAX], l2_released_idle, l2_released_dup;
static void fx_add(uint32_t a);
static void pvr_mem_free(void *p) { freed[nfreed++] = p; fx_add((uint32_t)(uintptr_t)p); }
static void l2_count(void) {}
static uint32_t pressed;
static void l2_pressed(uint32_t got) { pressed += got; }
static int l2_move(uint32_t s, const uint8_t *skip) { (void)s; (void)skip; return 0; }   /* tests/mem/l2file_host.c tests the moves */
#define FT_PART 0x8000u
static void l2_whole(uint32_t s) { (void)s; }
static uint32_t pk_n; enum { PK_PG = 1, PK_HOT = 1 }; static struct { uint8_t n, dead, hits; uint16_t pg; } pk_e[PK_PG];
                                     /* no packed blocks here */
static uint32_t pk_release(uint32_t lo, uint32_t hi) { (void)lo; (void)hi; return 0; }
static int l2_partly(uint32_t s) { (void)s; return 0; }            /* frames filled in parts: l2file_host.c */
#include "l2span_body.inc"
#define P 65536u
static uint8_t *const V = (uint8_t *)0x1000000;
static int holes;                                         /* freed slots are holes for the next request */
static void fx_add(uint32_t a) { if (holes) { fxa[nfx] = a; fxn[nfx++] = P; } }
/* vram_alloc's second pass (src/pvr/gs_pvr.c) for a request no hole is large enough for; nothing but L2 to take from */
typedef void *pvr_ptr_t;
#define ZV_RUN_MIN (256u << 10)
static uint32_t pvr_mem_available(void) { return nfreed * P; }
static pvr_ptr_t vram_try(uint32_t bytes) {               /* adjacent freed slots */
    for (unsigned k = 0; k < nfreed; k++) {
        uint32_t n = 0;
        for (int more = 1; more; ) { more = 0; for (unsigned j = 0; j < nfreed; j++) if (freed[j] == freed[k] + n) { n += P; more = 1; } }
        if (n >= bytes) return freed[k];
    }
    return NULL;
}
static int tex_evict(uint32_t b) { (void)b; return 0; }
static uint32_t none(uint32_t b) { (void)b; return 0; }
static pvr_ptr_t second_pass(uint32_t bytes, int is_tex) {
    uint32_t (*dc_zvram_release_run)(uint32_t) = none, (*dc_vm_vraw_release)(uint32_t) = none;
    pvr_ptr_t p = NULL;
#include "l2span_alloc.inc"
    return p;
}
static void reset(void) {
    memset(l2s, 0, sizeof l2s); memset(l2_of, 0, sizeof l2_of); memset(l2_busy, 0, sizeof l2_busy); memset(l2_use, 0, sizeof l2_use);
    memset(fk_ah, 0, sizeof fk_ah); memset(l2_fl, 0, sizeof l2_fl); l2_flip = 0; holes = 0;
    for (unsigned i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    l2s[0] = V - (1u << 22); l2_nv = 0; nfreed = 0; ftag = ftag_; nfpool = 0; l2_floor_hits = 0; nfx = 0;
}
static void slot(unsigned s, unsigned pos, unsigned pg, unsigned use) {   /* slot s at V + pos * P (+ extra via pos >= 1000: a gap) */
    l2s[s] = V + (pos % 1000) * P + (pos / 1000) * 4096u; l2_page[s] = (uint16_t)pg; l2_use[s] = use; l2_nv++;
    if (pg != 0xFFFF) l2_of[pg] = (uint8_t)(s + 1);
}
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static int was_freed(unsigned pos) { for (unsigned k = 0; k < nfreed; k++) if (freed[k] == V + pos * P) return 1; return 0; }
int main(void) {
    /* 12 neighbours, unique pages, use rising with the address except an old trio at 6..8 */
    reset();
    for (unsigned i = 0; i < 12; i++) slot(30 + i, i, 100 + i, i >= 6 && i <= 8 ? 1 + i : 50 + i);
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 1); CHECK(nfreed == 3); CHECK(was_freed(6) && was_freed(7) && was_freed(8));
    CHECK(l2_nv == 9 && !l2s[36] && !l2s[37] && !l2s[38] && l2_page[36] == 0xFFFF && !l2_of[106]);
    /* after that the trio's slots are gone: runs may not bridge the hole (5 and 9 are not neighbours) */
    nfreed = 0; l2_use[35] = 1; l2_use[39] = 2; l2_use[40] = 60; l2_use[41] = 61;
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 0 || !(was_freed(5) && was_freed(9)));
    /* a foreign 4 KiB block between slots 2 and 3: no run of 3 across it */
    reset();
    for (unsigned i = 0; i < 3; i++) slot(30 + i, i, 100 + i, 1);
    for (unsigned i = 3; i < 5; i++) slot(30 + i, 1000 + i, 100 + i, 1);
    for (unsigned i = 0; i < 9; i++) slot(60 + i, 20 + 2 * i, 200 + i, 99);       /* scattered, keep the floor satisfied */
    CHECK(dc_cold_l2_release_span(4 * 65536, 1) == 0); CHECK(nfreed == 0 && l2_nv == 14);
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 1); CHECK(nfreed == 3 && was_freed(0) && was_freed(1) && was_freed(2));
    /* a busy slot is in no run */
    reset();
    for (unsigned i = 0; i < 12; i++) slot(30 + i, i, 100 + i, 10 + i);
    l2_busy[31] = 1;
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 1); CHECK(was_freed(2) && was_freed(3) && was_freed(4) && !was_freed(1));
    /* pages a frame also holds and empty slots count as never used: the run of them wins over older unique pages */
    reset();
    for (unsigned i = 0; i < 12; i++) slot(30 + i, i, i >= 9 ? 0xFFFF : 100 + i, 5 + i);
    slot(50, 12, 300, 900); slot(51, 13, 301, 901); slot(52, 14, 0xFFFF, 0);
    ftag_[0] = 300; ftag_[1] = 301; nfpool = 2;
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 1); CHECK(nfreed == 3); CHECK(!was_freed(0) && !was_freed(1));
    CHECK((was_freed(9) && was_freed(10) && was_freed(11)) || (was_freed(12) && was_freed(13) && was_freed(14)));
    /* the floor: 9 slots, a run of 3 would leave 6 < 8 -> refused; one slot: 9 - 1 = 8 stays */
    reset();
    for (unsigned i = 0; i < 9; i++) slot(30 + i, i, 100 + i, 5 + i);
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 0); CHECK(nfreed == 0 && l2_floor_hits == 1);
    CHECK(dc_cold_l2_release_span(1000, 1) == 1); CHECK(nfreed == 1 && was_freed(0));
    /* empty slots count for the floor too (p5n42: L2 at 0 slots under texture pressure) */
    reset();
    for (unsigned i = 0; i < 10; i++) slot(30 + i, i, 0xFFFF, 0);
    CHECK(dc_cold_l2_release_span(131072 + 64, 0) == 0); CHECK(nfreed == 0 && l2_nv == 10);
    CHECK(dc_cold_l2_release_span(65536 + 64, 0) == 1); CHECK(nfreed == 2 && l2_nv == 8);
    CHECK(dc_cold_l2_release_span(1000, 0) == 0 && l2_nv == 8);
    /* code 0: a run holding a unique page is not taken; empty / duplicate runs are; code 1 takes the unique run */
    reset();
    for (unsigned i = 0; i < 12; i++) slot(30 + i, i, i == 1 || i == 4 || i == 7 || i == 10 ? 100 + i : 0xFFFF, 1);
    pressed = 0;
    CHECK(dc_cold_l2_release_span(131072 + 64, 0) == 0); CHECK(nfreed == 0);
    CHECK(dc_cold_l2_release_span(65536 + 64, 0) == 1); CHECK(nfreed == 2 && pressed == 2 * 65536);
    CHECK(was_freed(2) && was_freed(3));
    nfreed = 0;
    CHECK(dc_cold_l2_release_span(65536 + 64, 1) == 1); CHECK(nfreed == 2 && l2_nv == 8);
    /* holes between, before and behind the slots count: 12 slots at the even places, the odd ones free: 5 places = 2 slots, the oldest */
    reset();
    for (unsigned i = 0; i < 12; i++) { slot(30 + i, 2 * i, 100 + i, i == 6 || i == 7 ? 1 : 50 + i); fxa[nfx] = (uint32_t)(uintptr_t)V + (2 * i + 1) * P; fxn[nfx++] = P; }
    CHECK(dc_cold_l2_release_span(5 * 65536, 1) == 1); CHECK(nfreed == 2 && was_freed(12) && was_freed(14));
    /* a foreign block in one of the holes: no run across it; fewer unique pages win over older ones */
    reset();
    for (unsigned i = 0; i < 12; i++) { slot(30 + i, 2 * i, i == 9 ? 0xFFFF : 100 + i, i < 3 ? 1 : 50 + i); if (i != 1) { fxa[nfx] = (uint32_t)(uintptr_t)V + (2 * i + 1) * P; fxn[nfx++] = P; } }
    CHECK(dc_cold_l2_release_span(5 * 65536, 1) == 1); CHECK(nfreed == 2 && was_freed(18) && (was_freed(16) || was_freed(20)));
    /* a 600 KiB target, 30 neighbouring slots: every third holds a code page, 8 of the others file pages read ahead (free for the taking, but a
     * disc read each), the rest is empty. One run goes, not every slot that holds nothing unique (30 -> 10 slots, no page read ahead left) */
    reset(); holes = 1;
    for (unsigned i = 0, a = 0; i < 30; i++) {
        const int ah = i % 3 && i >= 18 && a < 8;
        slot(30 + i, i, i % 3 == 0 ? 100 + i : ah ? FK_BASE + a : 0xFFFF, 10 + i);
        if (ah) fk_ah[a++] = 1;
    }
    { uint32_t left = 0; const int ok = second_pass(600u << 10, 0) != NULL;
      for (unsigned i = 0; i < 8; i++) left += l2_of[FK_BASE + i] != 0;
      printf("l2span_host: 600 KiB target: 30 -> %u slots, %u of 8 pages read ahead left\n", (unsigned)l2_nv, (unsigned)left);
      CHECK(ok && l2_nv == 20 && left == 8); }
    /* one slot's worth: an empty one, no code */
    reset(); holes = 1;
    for (unsigned i = 0; i < 12; i++) slot(30 + i, i, i == 5 ? 0xFFFF : 100 + i, 10 + i);
    CHECK(second_pass(P, 1) && nfreed == 1 && was_freed(5));
    /* a file page that a frame holds too is a spare copy: that run goes before older code pages, also with code 0 */
    reset();
    for (unsigned i = 0; i < 12; i++) slot(30 + i, i, i == 5 || i == 6 ? FK_BASE + i : 100 + i, i == 5 || i == 6 ? 90 : 1 + i);
    fk_in[5] = fk_in[6] = 1;
    CHECK(dc_cold_l2_release_span(65536 + 64, 0) == 1); CHECK(nfreed == 2 && was_freed(5) && was_freed(6)); fk_in[5] = fk_in[6] = 0;
    /* too few slots / no L2 */
    reset(); slot(30, 0, 100, 1); slot(31, 1, 101, 1);
    CHECK(dc_cold_l2_release_span(131072 + 64, 1) == 0);
    reset(); l2s[0] = NULL; CHECK(dc_cold_l2_release_span(1000, 1) == 0);
    printf("l2span_host: %s\n", fails ? "FAILED" : "all cases pass");
    return fails != 0;
}
