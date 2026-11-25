// Family template: returns whether func_@A0@(a, 0, 1) is not negative. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 a, u32 b, s32 c);
extern "C" bool func_@SELF@(s32 a) {
    return !(func_@A0@(a, 0, 1) < 0);
}
