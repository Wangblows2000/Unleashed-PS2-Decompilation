/* Faults between the CPU and VRAM on the target (KOS program; needs no disc). On the console it shows what the hardware
 * does, on the emulator that every check sees the fault put in (dc_zv_poke and by hand):
 *   1. dc_zvram_write / _read at every destination offset 0..39, source offset 0..8, lengths 0..299: data exact, the bytes
 *      around it untouched, nothing counted.
 *   2. Boot self-test ok; a damaged line anywhere (first line, a 28-byte copy, the tail) is counted once and repaired; one
 *      that no rewrite repairs is refused; a misread is seen by dc_zvram_read2.
 *   3. Block store in VRAM: misread and damage told apart (dc_zr_data).
 *   4. A store-queue upload right behind a texture DMA, by the same thread and by another one that keeps the store queues
 *      busy meanwhile; no request ends wrong; textures and DMA data exact.
 * Prints "VT ..." lines; the last is "VT done: 0 failures". tests/mem/vramtest.pad (tools/input/run_script.py). */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "mem/dc_zvram.h"
#include "mem/dc_zram.h"
#include "platform/dc_hwwatch.h"
#include "dma/dc_dma.h"
extern volatile uint32_t dc_zv_poke;
uint32_t dc_vm_zv_yield(void) { return 0; }
uint32_t dc_vm_updates(void) { return 0; }
int dc_vm_quiet(uint32_t t, uint32_t u, uint32_t ms) { (void)u; return (uint32_t)timer_ms_gettime64() - t >= ms; }
KOS_INIT_FLAGS(INIT_DEFAULT);
static uint8_t src[70000] __attribute__((aligned(32))), back[70000] __attribute__((aligned(32))), meta[DC_ZR_META] __attribute__((aligned(4)));
static unsigned fails;
#define CHECK(c, ...) do { int ok_ = (c); printf("VT %s: ", ok_ ? "ok" : "FAIL"); printf(__VA_ARGS__); printf("\n"); fails += !ok_; } while (0)
static uint32_t cn(int k) { static uint32_t l[DCV_N]; uint32_t d = dc_perf_vf[k] - l[k]; l[k] = dc_perf_vf[k]; return d; }
static volatile int stop;
static volatile uint32_t sq_n, sq_bad;
static uint8_t *sqv;
static void *sq_user(void *a) {          /* small textures by store queues, as fast as they go */
    (void)a;
    while (!stop) {
        const uint32_t o = (sq_n * 1031u % 60000u) & ~31u;
        pvr_txr_load(src + o, sqv, 2048);
        for (uint32_t i = 0; i < 512; i++) if (((volatile uint32_t *)sqv)[i] != ((uint32_t *)(src + o))[i]) { sq_bad++; break; }
        sq_n++;
        if (!(sq_n & 7)) thd_pass();
    }
    return NULL;
}
int main(void) {
    pvr_init_defaults(); mmu_init_basic();
    if (dc_zvram_init(2 * DC_ZV_FRAME) != 2) printf("VT FAIL: dc_zvram_init\n"), fails++;
    CHECK(dc_perf_vtest == 1, "boot self-test %lu", (unsigned long)dc_perf_vtest);
    dc_dma_init();
    uint8_t *v = pvr_mem_malloc(140000);
    uint32_t bad = 0, n = 0;
    for (int i = 0; i < 70000; i++) src[i] = (uint8_t)(i * 167 + (i >> 8) * 13);
    for (int da = 0; da < 40; da++) for (int sa = 0; sa < 9; sa++) for (int len = 0; len < 300; len += len < 80 ? 1 : 13) {
        for (int k = 0; k < 100; k++) ((volatile uint32_t *)v)[k] = 0x5A5A5A5A;
        dc_zvram_write(v + da, src + sa, len); memset(back, 0xEE, 400); dc_zvram_read(back + (sa ^ 3), v + da, len);
        n++; bad += memcmp(back + (sa ^ 3), src + sa, len) != 0;
        for (int k = 0; k < 400; k++) {
            uint8_t b = (uint8_t)(((volatile uint32_t *)v)[k >> 2] >> ((k & 3) * 8)), w = k >= da && k < da + len ? src[sa + k - da] : 0x5A;
            if (b != w) { bad++; break; }
        }
    }
    CHECK(!bad && !cn(DCV_ANON), "%lu copies, %lu wrong, nothing counted", (unsigned long)n, (unsigned long)bad);
    static const uint32_t ln[] = { 65536, 28, 32, 60 };
    for (int k = 0; k < 4; k++) {
        dc_zv_poke = 1;
        int ok = dc_zvram_write(v, src, ln[k]);
        dc_zvram_read(back, v, ln[k]);
        CHECK(ok && cn(DCV_ANON) == 1 && !dc_zv_poke && !memcmp(back, src, ln[k]), "damaged line in %lu B: counted once, repaired", (unsigned long)ln[k]);
    }
    dc_zv_poke = 2;
    { int ok = dc_zvram_write(v, src, 4096); CHECK(!ok && cn(DCV_ANON) == 1 && cn(DCV_ANSTUCK) == 1, "line that stays damaged: refused"); }
    dc_zvram_write(v, src, 4096); dc_zv_poke = 3; dc_zvram_read2(back, v, 4096);
    CHECK(cn(DCV_ANRD) == 1 && !memcmp(back, src, 4096), "misread without a sum: read again");
    if (dc_zr_init(meta, sizeof meta)) printf("VT FAIL: dc_zr_init\n"), fails++;
    { int b; uint16_t h = dc_zr_put(src, 15004);
      CHECK(h && !memcmp(dc_zr_data(h, back, &b), src, 15004) && !b && !cn(DCV_ANRD), "entry in VRAM");
      dc_zv_poke = 3; CHECK(!memcmp(dc_zr_data(h, back, &b), src, 15004) && !b && cn(DCV_ANRD) == 1 && !cn(DCV_ANBAD), "entry misread: read again");
      dc_zv_poke = 4; dc_zr_data(h, back, &b); CHECK(b && cn(DCV_ANBAD) == 1 && !cn(DCV_ANRD), "entry damaged after its write: seen");
      dc_zr_free(h); }
    dc_dma_ticket t = dc_dma_pvr(src, (uint32_t)(uintptr_t)v, 65536, DC_DMA_VRAM64, 0, NULL, NULL);
    pvr_txr_load(src, v + 65536 + 32, 64);
    CHECK(t && !dc_dma_busy(DC_DMA_PVR), "store queues waited for the DMA (waits %lu, FIFO not empty %lu, stuck %lu)", (unsigned long)dc_dma_stats.sq4_wait,
          (unsigned long)dc_dma_stats.sq4_fifo, (unsigned long)dc_dma_stats.sq4_fifo_stuck);
    sqv = pvr_mem_malloc(2048);
    kthread_t *th = thd_create(false, sq_user, NULL);
    bad = 0;
    for (int i = 0; i < 400; i++) {
        const uint32_t o = (i * 7u % 100u) * 32u;
        t = dc_dma_pvr(src + o, (uint32_t)(uintptr_t)v, 65536, DC_DMA_VRAM64, 0, NULL, NULL);
        dc_dma_wait(DC_DMA_PVR, t);
        for (uint32_t k = i % 61; k < 16384; k += 61) if (((volatile uint32_t *)v)[k] != ((uint32_t *)(src + o))[k]) { bad++; break; }
        if (!(i & 3)) thd_pass();
    }
    stop = 1; thd_join(th, NULL);
    CHECK(!bad && !sq_bad && sq_n > 10, "400 DMAs beside %lu store-queue uploads: %lu / %lu wrong; DMA held for a burst %lu", (unsigned long)sq_n,
          (unsigned long)bad, (unsigned long)sq_bad, (unsigned long)dc_dma_stats.sq4_hold);
    CHECK(!dc_dma_stats.end_bad && !cn(DCV_DMA), "DMAs that ended wrong %lu; at the start %lu of %lu", (unsigned long)dc_dma_stats.end_bad,
          (unsigned long)dc_dma_stats.end_start, (unsigned long)dc_dma_stats.chunks[DC_DMA_PVR]);
    printf("VT done: %u failures\n", fails);
    return 0;
}
