// Family template: *(s32*)((u8*)func_@A0@() + 8) += a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void);
extern "C" void func_@SELF@(s32 a) {
    u8* p = func_@A0@();
    *(s32*)(p + 8) = *(s32*)(p + 8) + a;
}
