// Family template: return (u8)func_@A0@(*(void**)(self+@N0@), @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* a, s32 b);
extern "C" u8 func_@SELF@(u8* self) {
    return func_@A0@(*(void**)(self + @N0@), @N1@);
}
