/* PS2 libc (newlib) services replaced at their SDK entry points (src/game/sdk_map.txt).
 *
 * sbrk (0x00658960): identical semantics to the original -- heap pointer at 0x0077BF64 grows by incr inside a
 * DI/EI critical section; if the new end exceeds EndOfHeap() it sets errno = ENOMEM (12) through __errno
 * (0x0067CBF8) and returns -1, else returns the old pointer. The replacement adds measurement only: large
 * requests, the peak, and every failure (with the translated-call trace) are printed on serial, so heap
 * exhaustion is never silent. */
#include <stdint.h>
#include <stdio.h>
#include "dc_psmem.h"

uint32_t ps2_cop0_status(void);
void ps2_di(void);
void ps2_ei(void);
void dc_trace_dump(void);
extern uint32_t func_0067CBF8(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                              float, float, float, float, float, float, float, float);   /* __errno() */

#define PS2_HEAP_PTR ((volatile uint32_t *)0x0077BF64u)
static uint32_t heap_peak, heap_fail;

uint32_t dc_ps2_sbrk(uint32_t incr) {
#ifndef DC_RELEASE
    { extern void dc_stack_check(const char *); dc_stack_check(__func__); }
#endif
    int en = (ps2_cop0_status() & 0x10000u) != 0;
    uint32_t old, nw, end = dc_psheap_end();
    if (en) ps2_di();
    old = *PS2_HEAP_PTR; nw = old + incr;
    if (end < nw) {
        uint32_t e = func_0067CBF8(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        *(volatile uint32_t *)e = 12;   /* ENOMEM */
        heap_fail++;
        if (en) ps2_ei();
        /* rate-limited: a malloc retry loop must not drown the log (first 4, then every 256th) */
        if (heap_fail <= 4 || !(heap_fail & 255) || incr < 0x10000u) {
            if (heap_fail <= 400 || !(heap_fail & 255))
                printf("HEAP: sbrk(+%u) FAILED: brk %08x end %08x (short by %u KiB, failure #%u)\n", (unsigned)incr,
                       (unsigned)old, (unsigned)end, (unsigned)((nw - end) >> 10), (unsigned)heap_fail);
            if (heap_fail <= 2 || incr < 0x10000u) dc_trace_dump();
        }
        return 0xFFFFFFFFu;
    }
    *PS2_HEAP_PTR = nw;
    if (en) ps2_ei();
    if (nw > heap_peak) heap_peak = nw;
    if (incr >= 0x10000u && incr < 0x80000000u)
        printf("HEAP: sbrk(+%u KiB) -> brk %08x, %u KiB left\n", (unsigned)(incr >> 10), (unsigned)nw, (unsigned)((end - nw) >> 10));
    return old;
}

/* EE kernel data-cache maintenance leaves (index loops over all D-cache lines, tag compared against [lo, hi]):
 * 0x00658AB0 = writeback+invalidate range (called by SyncDCache 0x658B58 / 0x658BD8 with 64-byte aligned bounds),
 * 0x00658BF0 = invalidate range. On Dreamcast every PS2 "DMA" is performed by the CPU (dc_ps2hw.c), so memory and
 * cache are already coherent for it; an invalidate must NOT discard lines that software DMA just wrote. Both map
 * to an SH-4 purge (writeback + invalidate) of the same range: data is preserved, real DC DMA (PVR/AICA/G2) that
 * reads the range afterwards sees memory. */
#include <arch/cache.h>
void dc_dcache_purge_range(uintptr_t start, size_t count);   /* dc_ps2k_sys.c: one copy of the KOS purge buffer */
static void dc_dcache_range(uint32_t lo, uint32_t hi) {
    lo &= ~31u;
    if (hi < lo) return;
    dc_dcache_purge_range((uintptr_t)lo, (size_t)(hi - lo + 64u));
}
uint32_t dc_ps2_dcache_wbinv(uint32_t lo, uint32_t hi) { dc_dcache_range(lo, hi); return 0; }
uint32_t dc_ps2_dcache_inv(uint32_t lo, uint32_t hi) { dc_dcache_range(lo, hi); return 0; }
/* `cache 0x18/0x1A/0x1C` (hit writeback-invalidate / invalidate / writeback, one 64-byte EE line) from translated
 * code: purge the two 32-byte SH-4 lines (see above for why invalidate also writes back). */
void dc_mips_cache_line(uint32_t ea) {   /* = dcache_purge_range(ea & ~63, 64): two 32-byte lines, never purge-all */
    dcache_purge_line((void *)(uintptr_t)(ea & ~63u));
    dcache_purge_line((void *)(uintptr_t)((ea & ~63u) + 32u));
}
