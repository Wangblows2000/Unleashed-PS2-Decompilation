/* func_0051F240 () -- all eight lights to their first state (0x5202F0: what the words are) and off, plain ambient light, then func_005202F0 and
 * func_00536840. The original goes through five setters a light, which store the same constants again.
 * Verification: tests/asm_c/test_lights.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-tree-loop-distribute-patterns")
#include <stdint.h>
typedef uint32_t u32;
extern "C" { void func_005202F0(void); u32 func_00536840(u32, u32); }
extern "C" void func_0051F240(void) {   /* argmask: 0 0 0 - */
    const u32 one = 0x3F800000, neg = 0xBF800000; u32 *l = (u32 *)(uintptr_t)0x89C190;
    for (int n = 8; n; n--) {
        u32 *p = l + 33; l = p; __builtin_prefetch(p + 16); __builtin_prefetch(p + 24);
        *--p = one; *--p = 0; p -= 2; *--p = 0x40000000;   /* + 0x74, + 0x78 stay */
        for (int k = 10; k; k--) *--p = 0;
        *--p = neg; *--p = 0; *--p = 0; *--p = neg; *--p = 0; *--p = 0;
        *--p = one; *--p = 0; *--p = one; *--p = one; *--p = one; *--p = 0; *--p = one; *--p = one; *--p = one;
        *--p = 0; *--p = 1; *--p = 0;
    }
    u32 *a = (u32 *)(uintptr_t)0x89C688, *b = (u32 *)(uintptr_t)0x8A41D0;
    a[0] = a[1] = a[2] = 0x3F000000; a[3] = one; b[0] = b[1] = b[2] = 0x3F000000; b[3] = one;
    func_005202F0(); func_00536840(0x816B60, 0);
}
