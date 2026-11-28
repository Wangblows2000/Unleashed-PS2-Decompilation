// Family template: if (a > 0) func_@A0@(G, a, b) with G a gp-relative global pointer. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A1@;
extern "C" void func_@A0@(u8* g, s32 a, s32 b);
extern "C" void func_@SELF@(s32 a, s32 b) {
    if (a > 0) func_@A0@(D_@A1@, a, b);
}
