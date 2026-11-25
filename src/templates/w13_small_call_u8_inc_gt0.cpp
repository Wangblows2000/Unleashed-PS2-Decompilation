// Family template: returns whether func_@A0@((u8)(a + 1)) is positive. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8 a);
extern "C" bool func_@SELF@(s32 a) {
    return func_@A0@((u8)(a + 1)) > 0;
}
