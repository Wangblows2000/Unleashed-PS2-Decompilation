// Family template: stores 1 at +@N0@, then tail call func_@A0@(this, b, 1). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, s32 c);
extern "C" void func_@SELF@(u8* self, void* b) {
    *(s32*)(self + @N0@) = 1;
    func_@A0@(self, b, 1);
}
