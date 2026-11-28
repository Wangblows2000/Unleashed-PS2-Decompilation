// Family template: return func_@A0@(a, b, 0, *(s32*)(self+@N0@)) -- here self==a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* a, void* b, s32 c, s32 d);
extern "C" s32 func_@SELF@(u8* self, void* b) {
    return func_@A0@(self, b, 0, *(s32*)(self + @N0@));
}
