// Family template: *(s32*)(self+@N0@) = func_@A0@(b + 0x20); *(s32*)(self+@N1@) = b. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *(s32*)(self + @N0@) = func_@A0@(b + 0x20);
    *(s32*)(self + @N1@) = (s32)b;
}
