// Family template: if the u8 at +@N0@ differs from b, stores b there and calls func_@A0@(this, 0). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 k);
extern "C" void func_@SELF@(u8* self, u8 b) {
    if (*(self + @N0@) != b) {
        *(self + @N0@) = b;
        func_@A0@(self, 0);
    }
}
