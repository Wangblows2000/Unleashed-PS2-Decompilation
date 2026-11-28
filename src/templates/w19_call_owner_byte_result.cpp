// Family template: *(u8*)(b+@N2@) = (u8)func_@A0@(*(void**)(self+@N0@), @N1@); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* o, s32 v);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    *(u8*)(b + @N2@) = func_@A0@(*(void**)(self + @N0@), @N1@);
    return 1;
}
