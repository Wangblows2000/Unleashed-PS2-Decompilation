// Family template: clears the word at +@N0@ and the u16 at +@N1@, then tail call func_@A0@(this + @N2@, 0, @N3@)
// (memset-like). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v, u32 n);
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    *(u16*)(self + @N1@) = 0;
    func_@A0@(self + @N2@, 0, @N3@);
}
