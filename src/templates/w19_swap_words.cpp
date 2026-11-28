// Family template: swaps two words. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(s32* a, s32* b) {
    s32 t = *a; *a = *b; *b = t;
}
