// Family template: if (func_@A0@(self, 7) == 0 && func_@A1@(self, 1)) return 1; return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8* self, s32 k);
extern "C" s32 func_@A1@(u8* self, s32 k);
extern "C" s32 func_@SELF@(u8* self) {
    if (func_@A0@(self, 7) == 0 && func_@A1@(self, 1)) return 1;
    return 0;
}
