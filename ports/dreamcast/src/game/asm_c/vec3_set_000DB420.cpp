/* func_000DB420 (out, d, s): vector assignment d = s; out = d (the object the original returns). Verification: tests/asm_c/test_other.sh. */
#include <stdint.h>
typedef uint32_t u32;
extern "C" u32 func_000DB420(u32 o_, u32 d_, u32 s_) {   /* argmask: 3 0 0 - */
    volatile u32 *o = (volatile u32 *)(uintptr_t)o_, *d = (volatile u32 *)(uintptr_t)d_; const volatile u32 *s = (const volatile u32 *)(uintptr_t)s_;
    const u32 x = s[0], y = s[1], z = s[2];
    d[0] = x; d[1] = y; d[2] = z;
    o[3] = 0x0084A2C0u; o[0] = x; o[1] = y; o[2] = z;
    return 0x0084A2C0u;
}
