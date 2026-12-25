/* func_000D9530 (texture set {-, loaded +4, -, texture list +0xC, swap group +0x10} or 0): the set of the next draws; returns the one before.
 * A loaded set without a swap group makes its list the current one: func_000DAB50 and func_0051EDE0 in place (five words). With a swap group:
 * the original func_000DAB50. Verification: tests/asm_c/test_texset.sh (translations of the originals against this, host). */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
extern "C" u32 func_000DAB50(u32);
extern "C" u32 func_000D9530(u32 s) {   /* argmask: 1 0 0 - */
    const u32 was = W(0x00872CB4);
    if (s && W(s + 4)) {
        if (W(s + 0x10) == W(0x00815CA0)) { W(0x0089C964) = ~0u; W(0x00873CC8) = W(s + 0xC); W(0x0089C968) = ~0u; W(0x00873D90) = 1; }
        else func_000DAB50(s);
    }
    W(0x00872CB4) = s;
    return was;
}
