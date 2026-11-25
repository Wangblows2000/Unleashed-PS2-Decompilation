// Family template: stores b at +@N0@ and @N1@ at +@N2@, then tail call func_@A0@(this, @N3@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 k);
extern "C" void func_@SELF@(u8* self, u32 b) {
    *(u32*)(self + @N0@) = b;
    *(s32*)(self + @N2@) = @N1@;
    func_@A0@(self, @N3@);
}
