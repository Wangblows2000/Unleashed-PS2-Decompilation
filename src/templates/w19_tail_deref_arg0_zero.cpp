// Family template: return func_@A0@(*(s32*)self, b, 0) tail call. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(s32 a, s32 b, s32 c);
extern "C" void* func_@SELF@(s32* self, s32 b) {
    return func_@A0@(*self, b, 0);
}
