/* func_0060CA10 (list, lo, hi) -- Havok broadphase, a body's two ends out of an endpoint list {data, n} of {u16 key, u16 id}: the entries
 * between them move down one place, those above two, up to the end mark; n -= 2. An entry moves as one word (the original: two halves).
 * Verification: tests/asm_c/test_sapout.sh (translated original against this, host). */
#include <stdint.h>
typedef uint32_t u32;
#define U32(a) (*(u32 *)(uintptr_t)(a))
static inline __attribute__((always_inline)) void down(u32 *&d, const u32 *s, const u32 *end) {
    while (d < end) {
        if (!((uintptr_t)s & 31)) __builtin_prefetch(s + 8);
        *d++ = *s++;
    }
}
extern "C" void func_0060CA10(u32 list, u32 lo, u32 hi) {   /* argmask: 3 0 0 - */
    const u32 b = U32(list); u32 *d = (u32 *)(uintptr_t)(b + 4 * lo);
    down(d, d + 1, (u32 *)(uintptr_t)(b + 4 * hi - 4));
    const u32 n = U32(list + 4) - 2; U32(list + 4) = n;
    down(d, d + 2, (u32 *)(uintptr_t)(b + 4 * n));
}
