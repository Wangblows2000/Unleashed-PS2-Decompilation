// Family template: func_@A0@(self); *(s32*)(self + @N0@) = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self);
    *(s32*)(self + @N0@) = 0;
}
