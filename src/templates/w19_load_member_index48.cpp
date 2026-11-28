// Family template: return *(u8**)self + a * 48. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8** self, s32 a) {
    return *self + a * 48;
}
