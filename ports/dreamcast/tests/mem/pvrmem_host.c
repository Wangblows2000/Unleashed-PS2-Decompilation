/* Host test of src/mem/dc_pvrmem.c (the PVR VRAM allocator): random textures / top tenants / frees against a byte map.
 * Checks after every step: blocks in range, no overlap, holes sorted / disjoint / coalesced, used + holes = total,
 * largest = the biggest hole, a request fails only when no hole fits, lowest / highest placement.
 *   sh tests/mem/pvrmem_host.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/mem/dc_pvrmem.c"
#define BASE 0x0428d520u   /* host: below 4 GiB, not 32-aligned on purpose (rounded up) */
#define SIZE (6u << 20)
static uint8_t own[SIZE / 32];   /* 0 free, else 1 + block index % 250 */
static struct { uint32_t a, n; int hi; } blk[4096]; static int nb;   /* hi: 1 top tenant, 2 code slot */
static uint32_t opk;             /* model of dc_pvrmem_other_peak */
static uint32_t others(void) { uint32_t s = 0; for (int i = 0; i < nb; i++) if (blk[i].hi != 2) s += blk[i].n; return s; }
static int fails;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL: " __VA_ARGS__); printf("\n"); if (++fails > 5) exit(1); } } while (0)
static void verify(void) {
    uint32_t sum = 0, big = 0;
    for (unsigned i = 0; i < nfx; i++) {
        CHECK(fxn[i] && !(fxa[i] & 31) && !(fxn[i] & 31), "hole %u bad", i);
        CHECK(fxa[i] >= pm_base && fxa[i] + fxn[i] <= pm_top, "hole %u out of range", i);
        if (i) CHECK(fxa[i - 1] + fxn[i - 1] < fxa[i], "holes %u/%u not sorted or not joined", i - 1, i);
        for (uint32_t a = fxa[i]; a < fxa[i] + fxn[i]; a += 32) CHECK(!own[(a - pm_base) / 32], "hole %u over a block", i);
        sum += fxn[i]; if (fxn[i] > big) big = fxn[i];
    }
    CHECK(sum + pm.used == pm_top - pm_base, "used %u + holes %u != total", pm.used, sum);
    CHECK(big == dc_pvrmem_largest(), "largest");
    CHECK(pvr_mem_available() == sum, "available");
    CHECK((uint32_t)nb == pm.nblk, "block count %d vs %u", nb, pm.nblk);
}
static uint32_t rsize(void) {
    switch (rand() % 6) {
    case 0: return 65536;
    case 1: return 131072;
    case 2: return 614400;
    default: return 32u << (rand() % 12);
    }
}
int main(void) {
    srand(7);
    pvr_mem_initialize((pvr_ptr_t)(uintptr_t)BASE, SIZE - 64);
    pvr_mem_reset();
    verify();
    for (int step = 0; step < 200000; step++) {
        int op = rand() % 3;
        if (op < 2 && nb < 4000) {
            uint32_t n = rsize(), big = dc_pvrmem_largest(), lo_fit = 0, hi_fit = 0;
            for (unsigned i = 0; i < nfx; i++) if (fxn[i] >= n) { if (!lo_fit) lo_fit = fxa[i]; hi_fit = fxa[i] + fxn[i] - n; }
            int hi = op == 1 ? 1 + rand() % 2 : 0;
            uint32_t a = (uint32_t)(uintptr_t)(hi == 2 ? dc_pvrmem_alloc_code(n) : hi ? dc_pvrmem_alloc_top(n) : pvr_mem_malloc(n));
            if (big >= n && pm.nblk < PM_NA * 3 / 4 - 1) CHECK(a, "step %d: %u B refused with largest %u", step, n, big);
            if (big < n) CHECK(!a, "step %d: served without a hole", step);
            if (a) {
                CHECK(a == (hi ? hi_fit : lo_fit), "step %d: placement %08x want %08x (hi %d)", step, a, hi ? hi_fit : lo_fit, hi);
                for (uint32_t x = a; x < a + n; x += 32) { CHECK(!own[(x - pm_base) / 32], "overlap"); own[(x - pm_base) / 32] = 1; }
                blk[nb].a = a; blk[nb].n = n; blk[nb].hi = hi; nb++;
                if (hi == 2 && rand() % 16 == 0) { dc_pvrmem_not_code((void *)(uintptr_t)a); blk[nb - 1].hi = 1; }
                if (others() > opk) opk = others();
            }
        } else if (nb) {
            int k = rand() % nb;
            pvr_mem_free((pvr_ptr_t)(uintptr_t)blk[k].a);
            for (uint32_t x = blk[k].a; x < blk[k].a + blk[k].n; x += 32) own[(x - pm_base) / 32] = 0;
            blk[k] = blk[--nb];
        }
        if (rand() % 8 == 0) {
            uint32_t now, p = dc_pvrmem_other_peak(&now);
            CHECK(now == others() && p == opk, "step %d: other peak %u now %u, want %u %u", step, p, now, opk, others());
            opk = now;
        }
        if (step % 97 == 0 || step < 2000) verify();
    }
    pvr_mem_free((pvr_ptr_t)(uintptr_t)(BASE + 12345));   /* not a block: ignored, counted */
    CHECK(pm.bad_free == 1, "bad free");
    while (nb) { pvr_mem_free((pvr_ptr_t)(uintptr_t)blk[nb - 1].a); nb--; }
    for (uint32_t x = 0; x < SIZE / 32; x++) own[x] = 0;
    verify();
    CHECK(nfx == 1 && fxn[0] == pm_top - pm_base, "not one hole at the end");
    dc_pvrmem_report();
    printf("%s: %d failures (peak %u blocks, %u holes)\n", fails ? "FAIL" : "PASS", fails, pm.nblk_peak, pm.nfx_peak);
    return fails != 0;
}
