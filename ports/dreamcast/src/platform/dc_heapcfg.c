/* Game heap configuration fitter (docs/MEMORY_HEAPS.md).
 *
 * The original func_000D61D0(cfg) lays the 12 game heaps out in the main block (base/size at gp-0x52F4/-0x52F0)
 * from the rodata size table 0x753F90 -> 12 x s32 per config, with no bounds check. PS2 configs need 0.3-10.7 MiB
 * of fixed heaps; the DC block is much smaller, so the original walks past the block end and heaps 10/11 get
 * garbage descriptors (new -> 1). This wrapper (ld --wrap=func_000D61D0) scales the fixed sizes of the selected
 * config so they fit the actual block, leaving TEMP (heap 11, the default `new` heap) a remainder, then runs the
 * ORIGINAL function unchanged. Sizes are data only; allocation logic is untouched. Proportional scaling keeps the
 * original ratios; it is a stopgap until code-size reduction frees RAM (sizes logged so they can be tuned). */
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define HEAP_BLOCK_BASE 0x00872C7Cu   /* gp-0x52F4 */
#define HEAP_BLOCK_SIZE 0x00872C80u   /* gp-0x52F0 */
#define HEAP_CFG_TABLE  0x00753F90u   /* 12 pointers -> s32[12] */
#define HEAP_DESC       0x00877280u   /* 12 x 0x30 descriptors, +4 = size */
#define NHEAP 12
#define NCFG  12
#define W32(a) (*(volatile uint32_t *)(uintptr_t)(a))

extern uint32_t __real_func_000D61D0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                     float, float, float, float, float, float, float, float);

static int32_t orig[NCFG][NHEAP];
static int saved;
static const char *const names[NHEAP] = {"HSM", "STATIC", "MESSAGE", "PLAYER", "CSD", "PARTICLE",
                                         "AREA1", "AREA2", "AREA3", "AREA4", "TEMP_SMALL", "TEMP"};

static int32_t *cfg_row(uint32_t cfg) { return (int32_t *)(uintptr_t)W32(HEAP_CFG_TABLE + cfg * 4); }

static void fit(uint32_t cfg) {
    int32_t *row = cfg_row(cfg), *row0 = cfg_row(0);
    int32_t block = (int32_t)W32(HEAP_BLOCK_SIZE);
    int32_t fixed = 0, scal = 0, keep = 0;
    int i;
    /* sizes of entries that cannot change: persistent heaps (cfg != 0) and F entries (= config 0, already fitted) */
    for (i = 0; i < NHEAP; i++) {
        int32_t v = orig[cfg][i];
        if (v == -2) continue;
        if (v == -1) { int32_t s = i < 2 ? (int32_t)W32(HEAP_DESC + i * 0x30 + 4) : row0[i]; keep += s; fixed += s; continue; }
        fixed += v;
        if (v > 0x400) scal += v; else keep += v;
    }
    int32_t reserve = block / 4 > 0x40000 ? block / 4 : 0x40000;   /* TEMP remainder kept for un-pushed `new` */
    int32_t avail = block - reserve - keep;
    memcpy(row, orig[cfg], sizeof orig[cfg]);
    if (fixed <= block - reserve || scal <= 0) return;
    if (avail < 0) avail = 0;
    float k = (float)avail / (float)scal;
    int32_t nf = keep;
    for (i = 0; i < NHEAP; i++) {
        int32_t v = orig[cfg][i];
        if (v <= 0x400) continue;
        int32_t n = (int32_t)((float)v * k) & ~0xFF;
        if (n < 0x400) n = 0x400;
        row[i] = n; nf += n;
    }
    printf("DC heapcfg %u: block 0x%X fixed 0x%X -> 0x%X (x%.3f), TEMP ~0x%X\n",
           (unsigned)cfg, (unsigned)block, (unsigned)fixed, (unsigned)nf, (double)k, (unsigned)(block - nf));
}

uint32_t __wrap_func_000D61D0(uint32_t cfg, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                              float f17, float f18, float f19) {
    if (!saved) {
        for (int c = 0; c < NCFG; c++) memcpy(orig[c], cfg_row(c), sizeof orig[c]);
        saved = 1;
    }
    if (cfg < NCFG) fit(cfg);
    uint32_t r = __real_func_000D61D0(cfg, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    uint32_t base = W32(HEAP_BLOCK_BASE), end = base + W32(HEAP_BLOCK_SIZE);
    for (int i = 0; i < NHEAP; i++) {
        uint32_t b = W32(HEAP_DESC + i * 0x30), s = W32(HEAP_DESC + i * 0x30 + 4);
        int bad = b < base || b + s > end || (int32_t)s < 0;
        if (bad || cfg == 0) printf("DC heap %-10s 0x%08X +0x%06X%s\n", names[i], (unsigned)b, (unsigned)s, bad ? "  OUT OF BLOCK" : "");
    }
    return r;
}
