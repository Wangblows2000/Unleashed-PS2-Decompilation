/* prottest: restores per cycle of the frame clock with a pool the size of the game's working sets (docs/MEMORY_FIT.md
 * 19.19): a cyclic working set over the pool, the same cycle shifted (the protected set must follow), uniform random
 * touches, and a hot set with a scan past it. Includes dc_vmem.c (VMEM_C = another copy under test, e.g. the plain clock);
 * every page compresses to a few hundred bytes (kept copies, cheap re-evictions), so frames go to pages. Serial: "PROT ..."
 * lines, "TEST <name> PASS|FAIL", "PROTTEST DONE <fails>". FLYCAST_FULLMMU=1. */
#ifndef VMEM_C
#define VMEM_C "../../src/mem/dc_vmem.c"
#endif
#include VMEM_C
#include <stdio.h>
#define PGB DC_VM_FRAME
void dc_prof_dump(const char *tag, int reset) { (void)tag; (void)reset; }
static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define VA    0x10000000u
#define POOLF 40u
#define NPG   64u
static uint32_t rdw(uint32_t a) { uint32_t v = *(volatile uint32_t *)(uintptr_t)a; __asm__ volatile("" ::: "memory"); return v; }
static void wrw(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; __asm__ volatile("" ::: "memory"); }
static uint32_t rnd = 88172645u;
static uint32_t xr(void) { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return rnd; }
static int ok = 1;
static void touch(uint32_t p) { ok &= rdw(VA + p * PGB + 32u) == p * 16u + 1u; }
static uint32_t per10(uint32_t r0, uint32_t n) { return (zs.restored - r0) * 10u / n; }
static void line(const char *what, uint32_t v10, const char *unit) {
    printf("PROT %-34s %lu.%lu restores per %s", what, (unsigned long)(v10 / 10u), (unsigned long)(v10 % 10u), unit);
#ifdef PROT_COLD
    printf(" | protected %lu, admitted %lu swapped %lu rejected %lu cold %lu", (unsigned long)prs.np, (unsigned long)prs.adm,
           (unsigned long)prs.swap, (unsigned long)prs.rej, (unsigned long)prs.cold);
#endif
    printf("\n");
}
int main(void) {
    uint8_t *pool = memalign(PGB, POOLF * PGB);
    CHECK("init", pool && dc_vm_init(NULL, 0) == 0 && dc_vm_anon_pool(pool, POOLF * PGB, DC_VM_64K) == 0, "init");
    int id = dc_vm_add_anon(VA, NPG * PGB);
    for (uint32_t q = 0; id >= 0 && q < NPG; q++) reg[id].spx[q] = 255;   /* full pages: the frame clock is measured */
    for (uint32_t q = 0; id >= 0 && q < NPG; q++) for (uint32_t j = 0; j < 4; j++) wrw(VA + q * PGB + j * 4096u + 32u, q * 16u + j + 1u);
    uint32_t r0, a, b;
    /* cyclic: 48 pages over ~38 frames */
    for (uint32_t c = 0; c < 40; c++) { if (c == 20) r0 = zs.restored; for (uint32_t q = 0; q < 48; q++) touch(q); }
    line("cycle 48 pages", a = per10(r0, 20), "cycle");
    /* the cycle moves: pages 16..63 */
    for (uint32_t c = 0; c < 40; c++) { if (c == 20) r0 = zs.restored; for (uint32_t q = 16; q < 64; q++) touch(q); }
    line("cycle 48 pages, shifted by 16", b = per10(r0, 20), "cycle");
    /* uniform random over 48 pages */
    for (uint32_t k = 0; k < 6000; k++) { if (k == 2000) r0 = zs.restored; touch(8 + xr() % 48u); }
    line("uniform random, 48 pages", per10(r0, 40), "100 touches");
    /* hot set of 24 pages touched every round + a scan of 40 others, 4 per round */
    uint32_t sc = 0;
    for (uint32_t k = 0; k < 200; k++) {
        if (k == 100) r0 = zs.restored;
        for (uint32_t q = 0; q < 24; q++) touch(q);
        for (uint32_t j = 0; j < 4; j++) { touch(24 + sc); sc = sc + 1 == 40 ? 0 : sc + 1; }
    }
    line("hot 24 + scan 40 (4 per round)", per10(r0, 100), "round");
    /* the cycle back: 40 pages (fits once the scan has gone) */
    for (uint32_t c = 0; c < 30; c++) { if (c == 10) r0 = zs.restored; for (uint32_t q = 0; q < 40; q++) touch(q); }
    line("cycle 40 pages", per10(r0, 20), "cycle");
    /* the 48-page cycle with idle time (2 ms per 4 touches): anon_evict stores ahead to keep its reserve; a page it stores
     * that the cycle needs again soon is a store + a restore for nothing */
    uint32_t e0 = 0;
    for (uint32_t c = 0; c < 20; c++) {
        if (c == 8) { r0 = zs.restored; e0 = bg.ev + bg.cheap + bg.sync; }
        for (uint32_t q = 0; q < 48; q++) { touch(q); if ((q & 3) == 3) thd_sleep(2); }
    }
    line("cycle 48 pages, idle 2 ms per 4", per10(r0, 12), "cycle");
    printf("PROT   evictor stores %lu.%lu per cycle\n", (unsigned long)((bg.ev + bg.cheap + bg.sync - e0) / 12u), (unsigned long)((bg.ev + bg.cheap + bg.sync - e0) * 10u / 12u % 10u));
    for (uint32_t q = 0; q < NPG; q++) for (uint32_t j = 0; j < 4; j++) ok &= rdw(VA + q * PGB + j * 4096u + 32u) == q * 16u + j + 1u;
    CHECK("contents", ok, "-");
#ifdef PROT_COLD
    CHECK("cycle_protect", a < 48u * 10u * 3u / 4u && b < 48u * 10u * 3u / 4u, "cycle %lu shifted %lu (x10, of 480)", (unsigned long)a, (unsigned long)b);
#endif
    printf("PROTTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
