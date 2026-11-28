// Family template: for (u32 i = 0; i < 3; i++) a[i] = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(s32* a) {
    u32 i;
    for (i = 0; i < 3; i++) a[i] = 0;
}
