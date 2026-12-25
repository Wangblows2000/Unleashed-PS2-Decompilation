/* func_001EFF10 (phantom unit p, body) -> 1 when the body is in the phantom's list { entries of 16 bytes + 0x74, count + 0x78 }.
 * The original also calls the empty 0x5F4430. Test: tests/asm_c/test_filterkey.sh. */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" u32 func_001EFF10(u32 p, u32 body) {
    const u32 h = W(p + 0x20); const int32_t n = (int32_t)W(h + 0x78);
    if (n <= 0) return 0;
    for (u32 e = W(h + 0x74), end = e + 16 * n; e != end; e += 16) if (W(e) == body) return 1;
    return 0;
}
