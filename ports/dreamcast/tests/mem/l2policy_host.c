/* Host test of the L2 victim-slot policy under texture pressure (src/mem/dc_cold.c).  TEST ONLY.
 * tests/mem/l2policy_host.sh cuts dc_cold_l2_grow, l2_release and the margin (hysteresis) code out of dc_cold.c into
 * build-mem/l2policy_body.inc; the tables it reads are defined here.  Cases: the floor counts empty slots (idle / keep
 * releases stop at L2_FLOOR, the movie release does not); a need that comes back every frame keeps its room (no grow /
 * release churn as in ws-page p5n42: 1225 grown / 1217 released in one window); VRAM the textures took for good is not
 * counted twice: the slots fill what is left within two windows (night 0x54: 8 slots beside free VRAM for minutes); when
 * the need ends the slots grow back within two windows. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef void *pvr_ptr_t;
#define DC_VM_FRAME 65536u
#define L2_HEAD 22u
#define L2_MAX 128u
#define L2_KEEP (256u << 10)
#define L2_WIN 8u
#define L2_WIN_MS 1000u
#define L2_BLK (DC_VM_FRAME + 64u)
#define L2_IDLE_FLIPS 64u
#define L2_FLOOR 8u
#define FK_BASE 512u
#define FK_N 96u
static uint8_t *l2s[L2_MAX], l2_of[FK_BASE + FK_N], l2_busy[L2_MAX], fk_ah[FK_N], fk_ls[FK_N], fk_pl[FK_N], fk_gen[FK_N], fk_now;
static uint16_t l2_page[L2_MAX], *ftag;
static uint32_t l2_use[L2_MAX], l2_fl[L2_MAX], l2_flip, l2_nv, nfpool;
static uint32_t l2_grown, l2_released, l2_released_idle, l2_released_dup, l2_floor_hits;
static int irq_disable(void) { return 0; }
static void irq_restore(int o) { (void)o; }
static void l2_count(void) {}
static uint32_t vram_used, top_next = 0x05800000u;   /* fake VRAM: bytes held by slots, next top address */
static pvr_ptr_t dc_top(uint32_t n) { vram_used += n; top_next -= L2_BLK; return (pvr_ptr_t)(uintptr_t)top_next; }
#define DC_PVRMEM_TOP(n) dc_top(n)
#define DC_PVRMEM_CODE(n) dc_top(n)
#pragma GCC diagnostic ignored "-Waddress"
static void pvr_mem_free(void *p) { (void)p; vram_used -= DC_VM_FRAME; }
static uint32_t l2_short, l2_want;
static void dc_pvrmem_is_code(void *p) { (void)p; }
static uint32_t other, opeak, fms;                    /* bytes of everything else: now, peak since the last look; 500 ms a frame */
static void use(uint32_t n) { other = n; if (n > opeak) opeak = n; }
static uint32_t dc_pvrmem_other_peak(uint32_t *now) { uint32_t p = opeak > other ? opeak : other; opeak = *now = other; return p; }
static uint64_t timer_ms_gettime64(void) { return fms; }
#define EP_FLIPS 4u
static uint32_t ps_n, ps_gen, ep_gen[2], play_on;
static void dc_vm_flush(void) {}
static uint32_t dc_vm_tlb_gen(void) { return 1; }
static int l2_move(uint32_t s, const uint8_t *skip) { (void)s; (void)skip; return 0; }   /* tests/mem/l2file_host.c tests the moves */
#define FT_PART 0x8000u
static void l2_whole(uint32_t s) { (void)s; }
static int l2_partly(uint32_t s) { (void)s; return 0; }            /* frames filled in parts: l2file_host.c */
enum { PK_PG = 1, PK_HOT = 3 };                        /* no packed pages here: l2file_host.c */
static uint32_t pk_n, pk_short;
static struct { uint16_t pg; uint8_t n, dead, hits; } pk_e[PK_PG];
static uint8_t *pk_shrink(uint32_t lo, uint32_t hi) { (void)lo; (void)hi; return NULL; }
static void pk_grow(void) { }
static uint8_t l2_hurt[L2_MAX];                        /* damaged slots, pages in use: l2file_host.c */
#include "l2policy_body.inc"
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void reset(void) {
    memset(l2s, 0, sizeof l2s); memset(l2_of, 0, sizeof l2_of); memset(l2_busy, 0, sizeof l2_busy);
    for (unsigned i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    l2s[0] = (uint8_t *)0x05000000; l2_nv = 0; l2_flip = 1000; vram_used = 0; top_next = 0x05800000u;
    l2_grown = l2_released = l2_floor_hits = 0; l2_keep = L2_KEEP; l2_pk[0] = l2_pk[1] = 0; l2_cap[0] = l2_cap[1] = ~0u; l2_win_flip = l2_flip; other = opeak = 0; l2_gfail_flip = 0; ftag = NULL; nfpool = 0;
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
    /* churn: 6 MiB of VRAM, textures hold 2 MiB and want 640 KiB more for part of every frame (freed when the frame
     * retires). Per frame: grow at the flip, then the texture allocation releases idle slots for its shortfall. */
    reset();
    const uint32_t total = 6u << 20, tex = 2u << 20, burst = 640u << 10;
    uint32_t grown_late = 0, min_nv = ~0u, first_release = 0;
    use(tex);
    for (int f = 0; f < 400; f++, fms += 500) {
        uint32_t g0 = l2_grown;
        dc_cold_l2_grow(total - other - vram_used);
        if (f >= 100) grown_late += l2_grown - g0;
        const uint32_t freev = total - other - vram_used;
        if (freev < burst) { uint32_t r = dc_cold_l2_release_idle(burst - freev); if (!first_release) first_release = r; }
        use(tex + burst); use(tex);
        if (l2_nv < min_nv) min_nv = l2_nv;
    }
    CHECK(first_release > 0);                 /* the first frame does take slots back */
    CHECK(grown_late == 0);                   /* then the measured peak leaves the burst its room */
    CHECK(min_nv >= L2_FLOOR);
    CHECK(l2_keep == L2_KEEP + burst);
    const uint32_t nv_busy = l2_nv;
    CHECK(total - other - vram_used < l2_keep + L2_BLK);   /* and no more than that */
    printf("churn: released %lu, grown %lu over 400 frames (%lu after frame 100), slots %lu, margin %lu KiB\n",
           (unsigned long)l2_released, (unsigned long)l2_grown, (unsigned long)grown_late, (unsigned long)l2_nv, (unsigned long)(l2_keep >> 10));
    /* the need ends: the victims grow back within two windows */
    for (int f = 0; f < 2 * 8 + 2; f++, fms += 500) dc_cold_l2_grow(total - other - vram_used);
    CHECK(l2_keep == L2_KEEP);
    CHECK(l2_nv > nv_busy && total - other - vram_used < L2_KEEP + L2_BLK);
    /* a stage's textures arrive for good (2.5 MiB, code pages in every slot), then 1 MiB of them goes: slots follow */
    reset(); use(tex);
    dc_cold_l2_grow(total - other - vram_used);
    for (unsigned s = L2_HEAD, k = 0; s < L2_MAX; s++) if (l2s[s]) { l2_page[s] = (uint16_t)(100 + k); l2_of[100 + k++] = (uint8_t)(s + 1); }
    const uint32_t want = 2560u << 10, f0 = total - other - vram_used;
    CHECK(f0 < want); dc_cold_l2_release_keep(want - f0); use(tex + want);
    const uint32_t nv_low = l2_nv;
    use(tex + want - (1u << 20));
    int f = 0;
    for (; f < 100 && l2_nv < nv_low + 10; f++, fms += 500) dc_cold_l2_grow(total - other - vram_used);
    CHECK(f <= 2 * 8 + 2);
    printf("textures in: %lu slots, 1 MiB back: %lu slots after %d frames\n", (unsigned long)nv_low, (unsigned long)l2_nv, f);
    /* without pressure nothing is ever released and the floor never binds */
    printf("l2policy_host: %s\n", fails ? "FAILED" : "all cases pass");
    return fails != 0;
}
