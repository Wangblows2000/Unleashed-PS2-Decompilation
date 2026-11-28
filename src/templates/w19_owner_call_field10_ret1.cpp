// Family template: func_@A0@(*(void**)(self+@N0@), *(s32*)(b+16)); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* o, s32 v);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    func_@A0@(*(void**)(self + @N0@), *(s32*)(b + 16));
    return 1;
}
