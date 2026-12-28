/* func_00509850: the smallest id from 1 on that no node of a list has. The original looks for 1, then from the front again for 2, and so on: with 90 nodes
 * thousands of steps. Here one walk marks the ids of a window, and a full window is followed by the next. Test: tests/asm_c/test_freeid.sh. */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
extern "C" u32 func_00509850(u32 s) {   /* argmask: 1 0 0 - */
    if (!W(s + 0x14)) return 1;
    const u32 first = W(s + 0x1C), end = s + 0x18;
    for (u32 base = 1;; base += 256) {
        u32 has[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        for (u32 n = first; n != end; n = W(n + 4)) { const u32 k = W(n + 0x10) - base; if (k < 256) has[k >> 5] |= 1u << (k & 31); }
        for (u32 i = 0; i < 8; i++) if (~has[i]) return base + 32 * i + (u32)__builtin_ctz(~has[i]);
    }
}
