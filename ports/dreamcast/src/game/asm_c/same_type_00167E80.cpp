/* func_00167E80 (any) -- (bin2asm, no decomp source): the value's address (+4) when the holder's type name (virtual +0xC -> type, its name at
 * +0; an empty holder: the type at 0x7A6000) is the name at 0x7AD688's type, else 0. Equal pointers need no string compare.
 * Verification: tests/asm_c/test_other.sh. */
#include "ic.h"
typedef uint32_t u32;
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" u32 func_00681890(u32, u32);
static dc_ic_t ic;
extern "C" u32 func_00167E80(u32 a) {   /* argmask: 8 8 0 - */
    if (!a) return 0;
    const u32 h = W(a);
    const u32 n = W(h ? ((u32 (*)(u32))mips_ic(&ic, W(W(h) + 0xC)))(h) : 0x007A6000u), m = W(0x007AD688u);
    return n == m || !func_00681890(n, m) ? W(a) + 4 : 0;
}
