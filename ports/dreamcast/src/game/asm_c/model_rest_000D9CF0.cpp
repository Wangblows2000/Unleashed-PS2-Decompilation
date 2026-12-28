/* func_000D9CF0 (place, model o, a2, a3): draws a model without motion. Test: tests/asm_c/test_modeldraw.sh. */
#include "model_draw.h"
extern "C" u32 func_000D9CF0(u32 at, u32 o, u32 a2, u32 a3) {   /* argmask: 4 0 0 - */
    mat m;
    if (out_of_view(o, at, m)) return 0;
    const u32 a = (u32)(uintptr_t)&m;
    func_005325B0(W(o + 0x14), W(o + 4), a, 1);
    if (a3 & ~2u) func_00532F30(W(o + 4), a, W(o + 0x14), a2, a3); else func_00532A40(W(o + 4), a, W(o + 0x14), a2, a3);
    return 0;
}
