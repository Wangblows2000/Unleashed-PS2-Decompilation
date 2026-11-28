// Family template: if (G) { func_@A0@(G, 1); G = 0; } with G a gp-relative global pointer. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A1@;
extern "C" void func_@A0@(u8* g, s32 a);
extern "C" void func_@SELF@(void) {
    if (D_@A1@) {
        func_@A0@(D_@A1@, 1);
        D_@A1@ = 0;
    }
}
