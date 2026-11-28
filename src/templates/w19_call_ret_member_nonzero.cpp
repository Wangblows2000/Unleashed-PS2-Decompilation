// Family template: return *(s32*)((u8*)func_@A0@() + @N0@) != 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void);
extern "C" s32 func_@SELF@(void) {
    return *(s32*)(func_@A0@() + @N0@) != 0;
}
