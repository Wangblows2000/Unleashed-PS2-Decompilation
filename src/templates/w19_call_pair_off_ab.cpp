// Family template: *(u8*)self = func_@A0@(a, *(s32*)(b+@N0@), *(s32*)(c+@N1@)). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@A0@(void* a, s32 b, s32 c);
extern "C" void func_@SELF@(u8* self, void* a, u8* b, u8* c) {
    *self = func_@A0@(a, *(s32*)(b + @N0@), *(s32*)(c + @N1@));
}
