// Family template: if (a > 0) return func_@A0@(G, a); return 1; G a gp-relative global pointer. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A1@;
extern "C" s32 func_@A0@(u8* g, s32 a);
extern "C" s32 func_@SELF@(s32 a) {
    if (a > 0) return func_@A0@(D_@A1@, a);
    return 1;
}
