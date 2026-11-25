// Family template (TENTATIVE): if the u16 global D_@A0@[0] == @N0@ then t = 0.0f; return (u8)func_@A1@(a, t).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern u16 D_@A0@[];
s32 func_@A1@(void* a, f32 t);
}
extern "C" s32 func_@SELF@(void* a, f32 t) {
    if (D_@A0@[0] == @N0@) {
        t = 0.0f;
    }
    return (u8)func_@A1@(a, t);
}
