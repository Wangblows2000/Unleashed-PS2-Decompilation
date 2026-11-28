// Family template: return self + b * 16 + a * 4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 a, s32 b) {
    return self + b * 16 + a * 4;
}
