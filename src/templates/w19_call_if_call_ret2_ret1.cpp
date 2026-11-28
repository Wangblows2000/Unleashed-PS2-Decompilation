// Family template: if (!func_@A0@(self)) return 0; return func_@A1@(self) ? 2 : 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8* self);
extern "C" s32 func_@A1@(u8* self);
extern "C" s32 func_@SELF@(u8* self) {
    if (func_@A0@(self) == 0) return 0;
    if (func_@A1@(self)) return 2;
    return 1;
}
