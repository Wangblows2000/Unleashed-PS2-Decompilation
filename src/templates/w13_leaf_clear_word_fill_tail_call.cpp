// Family template: clears the word at +@N0@, then tail call func_@A0@(this + @N1@, 0xFF, @N2@) (memset-like). Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v, u32 n);
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    func_@A0@(self + @N1@, 0xFF, @N2@);
}
