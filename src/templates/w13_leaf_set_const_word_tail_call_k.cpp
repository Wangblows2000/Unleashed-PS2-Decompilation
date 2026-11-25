// Family template: stores @N1@ at +@N0@ and b at +@N2@, then tail call func_@A0@(this, @N3@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 k);
extern "C" void func_@SELF@(u8* self, u32 b) {
    *(s32*)(self + @N0@) = @N1@;
    *(u32*)(self + @N2@) = b;
    func_@A0@(self, @N3@);
}
