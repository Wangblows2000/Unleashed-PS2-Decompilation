/* COLD=1 game-test instrumentation (build-mem cold link only, ld --wrap=func_000FD190; never in the lead build).
 * func_000FD190 releases a resource handle S: p4 / p8 via func_000D6700, p20 (array, flag +0x24) via
 * __destroy_new_array 0x539630 with element dtor 0x000FD0C0. The probe logs every ARRAY release with the heap that
 * holds the array NOW (descriptor table 0x00877280) and the caller, plus the MIPS trace ring once for the handle at
 * 0xD3BAD8 (docs/MEMORY_FIT.md section 11: config-0 TEMP_SMALL array destroyed after the switch to config 1).
 * The serial log interleaves these lines with dc_heapcfg's "DC heapcfg N" lines, which gives the order.
 * Behaviour: unchanged (reads only, then calls the original). */
#include <stdint.h>
#include <stdio.h>
#include <kos/thread.h>

#define W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define W8(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define HEAP_DESC 0x00877280u
#define NHEAP 12
static const char *const names[NHEAP] = {"HSM", "STATIC", "MESSAGE", "PLAYER", "CSD", "PARTICLE",
                                         "AREA1", "AREA2", "AREA3", "AREA4", "TEMP_SMALL", "TEMP"};
extern uint32_t __real_func_000FD190(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                     float, float, float, float, float, float, float, float);
void dc_trace_dump(void);

static const char *heap_of(uint32_t p) {
    for (int k = 0; k < NHEAP; k++) {
        uint32_t b = W32(HEAP_DESC + k * 0x30), s = W32(HEAP_DESC + k * 0x30 + 4);
        if (p >= b && p - b < s) return names[k];
    }
    return "none";
}

uint32_t __wrap_func_000FD190(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1,
                              uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
                              float f17, float f18, float f19) {
    static unsigned n, nd;
    if (a0 >= 0x00100000u && a0 < 0x02000000u) {
        uint32_t p20 = W32(a0 + 0x20); unsigned b24 = W8(a0 + 0x24);
        int key = a0 == 0x00D3BAD8u;
        if ((p20 && b24 && n < 64) || (key && nd < 8)) {
            n++;
            kthread_t *t = thd_get_current();
            printf("FD190 PROBE: s %08lx (%s) p20 %08lx (%s now) own %u ra %p thread '%s'\n", (unsigned long)a0,
                   heap_of(a0), (unsigned long)p20, p20 ? heap_of(p20) : "-", b24, __builtin_return_address(0),
                   t ? t->label : "?");
            if (key && nd++ == 0) dc_trace_dump();
        }
    }
    return __real_func_000FD190(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
