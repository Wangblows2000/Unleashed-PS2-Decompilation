// Family template: return func_@A0@(b, self) == 0 as u8 via xor. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* a, void* b);
extern "C" u8 func_@SELF@(void* a, void* b) {
    return (func_@A0@(b, a) != 0) ^ 1;
}
