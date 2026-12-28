/* func_000D9DD0 (place, model o, a2, a3): draws a model in motion (one or two). Test: tests/asm_c/test_modeldraw.sh. */
#include "model_draw.h"
extern "C" u32 func_000D9DD0(u32 at, u32 o, u32 a2, u32 a3) {   /* argmask: 4 0 0 - */
    mat m;
    if (out_of_view(o, at, m)) return 0;
    const u32 a = (u32)(uintptr_t)&m, two = W(o + 0x18);
    if (two) func_0051D960(W(o + 0x10), W(o + 0x14), W(o + 4), two, a, 0x0087C190, 1);
    else func_00518E40(W(o + 0x10), W(o + 0x14), W(o + 4), a, 0x0087C190, 1);
    const u32 parts = W(o + 0x1C);
    if (parts) func_005316A0(parts, W(o + 0x10), W(o + 0x14), a2, a3);
    else if (a3 & ~2u) func_0052CA90(W(o + 4), W(o + 0x10), W(o + 0x14), a2, a3);
    else func_005239A0(W(o + 4), W(o + 0x10), W(o + 0x14), a2, a3);
    return 0;
}
