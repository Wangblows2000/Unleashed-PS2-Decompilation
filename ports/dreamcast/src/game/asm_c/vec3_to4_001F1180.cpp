/* func_001F1180 (d, a): d = (a, 0), four words (0x1F9670 by 1.0 through two temporary objects). Verification: tests/asm_c/test_other.sh. */
#include <stdint.h>
typedef uint32_t u32;
extern "C" u32 func_001F1180(u32 d_, u32 a_) {   /* argmask: 2 0 0 - */
    u32 *d = (u32 *)(uintptr_t)d_; const u32 *a = (const u32 *)(uintptr_t)a_;
    const u32 x = a[0], y = a[1], z = a[2];
    d[0] = x; d[1] = y; d[2] = z; d[3] = 0;
    return 0;
}
