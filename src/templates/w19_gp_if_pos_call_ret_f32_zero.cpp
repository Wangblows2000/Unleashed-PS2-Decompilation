// Family template: r = 0.0f; if (a > 0) r = func_@A0@(G, a); return r; G a gp-relative global pointer. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A1@;
extern "C" f32 func_@A0@(u8* g, s32 a);
extern "C" f32 func_@SELF@(s32 a) {
    f32 r = 0.0f;
    if (a > 0) r = func_@A0@(D_@A1@, a);
    return r;
}
