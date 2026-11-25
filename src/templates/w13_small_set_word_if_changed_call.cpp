// Family template: if the word at +@N0@ differs from b, stores b there and calls func_@A0@(this). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self, u32 b) {
    if (*(u32*)(self + @N0@) != b) {
        *(u32*)(self + @N0@) = b;
        func_@A0@(self);
    }
}
