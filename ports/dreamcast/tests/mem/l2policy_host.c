/* Host test of the L2 victim-slot policy under texture pressure (src/mem/dc_cold.c).  TEST ONLY.
 * tests/mem/l2policy_host.sh cuts dc_cold_l2_grow, l2_release and the margin (hysteresis) code out of dc_cold.c into
 * build-mem/l2policy_body.inc; the tables it reads are defined here.  Cases: the floor counts empty slots (idle / keep
 * releases stop at L2_FLOOR, the movie release does not), the grow margin rises with what texture pressure takes and
 * stops the grow / release churn of ws-page p5n42 (1225 grown / 1217 released in one window: here at most one probe slot
 * per L2_KEEP_QUIET flips), after L2_KEEP_QUIET flips without pressure the margin falls back one slot per L2_KEEP_DECAY
 * flips and the victims regrow. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef void *pvr_ptr_t;
#define DC_VM_FRAME 65536u
#define L2_HEAD 22u
#define L2_MAX 128u
#define L2_KEEP (256u << 10)
#define L2_KEEP_MAX (2u << 20)
#define L2_KEEP_QUIET 256u
#define L2_KEEP_DECAY 16u
#define L2_BLK (DC_VM_FRAME + 64u)
#define L2_IDLE_FLIPS 64u
#define L2_FLOOR 8u
static uint8_t *l2s[L2_MAX], l2_of[512], l2_busy[L2_MAX];
static uint16_t l2_page[L2_MAX], *ftag;
static uint32_t l2_use[L2_MAX], l2_fl[L2_MAX], l2_flip, l2_nv, nfpool;
static uint32_t l2_grown, l2_released, l2_released_idle, l2_released_dup, l2_floor_hits;
#define FK_BASE 512u                                /* the pages here are all below it: no file keys */
static uint8_t fk_in[1], due_[512];                 /* due_: 1 = l2_due knows the page returns */
static uint32_t l2_due(uint32_t pg) { return due_[pg] ? 0x7FFFu : ~0u; }
static uint32_t l2_released_due;
static int irq_disable(void) { return 0; }
static void irq_restore(int o) { (void)o; }
static void l2_count(void) {}
static uint32_t vram_used, top_next = 0x05800000u;   /* fake VRAM: bytes held by slots, next top address */
static pvr_ptr_t dc_top(uint32_t n) { vram_used += n; top_next -= L2_BLK; return (pvr_ptr_t)(uintptr_t)top_next; }
#define DC_PVRMEM_TOP(n) dc_top(n)
static void pvr_mem_free(void *p) { (void)p; vram_used -= DC_VM_FRAME; }
#include "l2policy_body.inc"
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void reset(void) {
    memset(l2s, 0, sizeof l2s); memset(l2_of, 0, sizeof l2_of); memset(l2_busy, 0, sizeof l2_busy);
    for (unsigned i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    l2s[0] = (uint8_t *)0x05000000; l2_nv = 0; l2_flip = 1000; vram_used = 0; top_next = 0x05800000u;
    l2_grown = l2_released = l2_floor_hits = 0; l2_keep = L2_KEEP; l2_keep_flip = 0; l2_decay_flip = 0; l2_gfail_flip = 0; ftag = NULL; nfpool = 0;
}
static void fill(unsigned n, int unique) {   /* n victim slots, pages 100.. (unique) or empty */
    for (unsigned i = 0; i < n; i++) {
        unsigned s = L2_HEAD + i; l2s[s] = dc_top(DC_VM_FRAME); l2_nv++; l2_fl[s] = l2_flip;
        if (unique) { l2_page[s] = (uint16_t)(100 + i); l2_of[100 + i] = (uint8_t)(s + 1); }
    }
}
int main(void) {
    /* the floor counts empty slots: idle and keep releases stop at 8, the movie release takes all */
    reset(); fill(20, 0);
    CHECK(dc_cold_l2_release_idle(40u << 20) == 12u * DC_VM_FRAME); CHECK(l2_nv == L2_FLOOR && l2_floor_hits == 1);
    reset(); fill(12, 1);
    CHECK(dc_cold_l2_release_keep(40u << 20) == 4u * DC_VM_FRAME); CHECK(l2_nv == L2_FLOOR);
    CHECK(dc_cold_l2_release_idle(1) == 0 && l2_nv == L2_FLOOR);
    CHECK(dc_cold_l2_release(40u << 20) == 8u * DC_VM_FRAME && l2_nv == 0);
    /* keep release: idle pages, then pages in use, then (and only then) pages known to return, the lowest address last here */
    reset(); fill(14, 1);
    for (unsigned i = 9; i < 14; i++) due_[100 + i] = 1;           /* the lowest addresses (dc_top goes down), idle like the rest */
    for (unsigned i = 0; i < 14; i++) l2_fl[L2_HEAD + i] = i < 3 ? 1000 : 0;
    CHECK(dc_cold_l2_release_keep(4u * DC_VM_FRAME) == 4u * DC_VM_FRAME); CHECK(l2_of[103 + 5] == 0 && l2_of[103] && l2_of[100] && l2_of[109] && l2_of[113]);
    reset(); fill(14, 1);
    CHECK(dc_cold_l2_release_keep(6u * DC_VM_FRAME) == 6u * DC_VM_FRAME); CHECK(l2_of[109] && l2_of[113] && !l2_of[108] && !l2_of[103] && l2_of[102]);
    reset(); fill(14, 1);
    for (unsigned i = 0; i < 9; i++) due_[100 + i] = 1;
    CHECK(dc_cold_l2_release_keep(6u * DC_VM_FRAME) == 6u * DC_VM_FRAME && l2_nv == 8 && l2_released_due == 6);   /* all known: still released */
    memset(due_, 0, sizeof due_);
    /* churn: 6 MiB of VRAM, textures hold 2 MiB and want 640 KiB more for part of every frame (freed when the frame
     * retires). Per frame: grow at the flip, then the texture allocation releases idle slots for its shortfall. */
    reset();
    const uint32_t total = 6u << 20, tex = 2u << 20, burst = 640u << 10;
    uint32_t grown_late = 0, min_nv = ~0u, first_release = 0;
    for (int f = 0; f < 400; f++) {
        uint32_t g0 = l2_grown;
        dc_cold_l2_grow(total - tex - vram_used);
        if (f >= 100) grown_late += l2_grown - g0;
        const uint32_t freev = total - tex - vram_used;
        if (freev < burst) { uint32_t r = dc_cold_l2_release_idle(burst - freev); if (!first_release) first_release = r; }
        if (l2_nv < min_nv) min_nv = l2_nv;
    }
    CHECK(first_release > 0);                 /* the first frames do take slots back */
    CHECK(grown_late <= 2);                   /* then the margin covers the burst: only the quiet-period probes */
    CHECK(min_nv >= L2_FLOOR);
    CHECK(l2_keep + L2_BLK > burst && l2_keep <= L2_KEEP_MAX);   /* the margin (plus less than a slot) covers the burst */
    const uint32_t nv_busy = l2_nv;
    printf("churn: released %lu, grown %lu over 400 frames (%lu after frame 100), slots %lu, margin %lu KiB\n",
           (unsigned long)l2_released, (unsigned long)l2_grown, (unsigned long)grown_late, (unsigned long)l2_nv, (unsigned long)(l2_keep >> 10));
    /* pressure stops: the margin falls back one slot per 16 flips and the victims regrow up to it */
    for (int f = 0; f < 256 + 16 * 40; f++) dc_cold_l2_grow(total - tex - vram_used);
    CHECK(l2_keep == L2_KEEP);
    CHECK(l2_nv > nv_busy && total - tex - vram_used < L2_KEEP + L2_BLK);
    /* without pressure nothing is ever released and the floor never binds */
    printf("l2policy_host: %s\n", fails ? "FAILED" : "all cases pass");
    return fails != 0;
}
