// Family template: copies the word at +@N0@ and the float at +@N1@ to b, then tail call func_@A0@(this, b + 8)
// (serialisation step, TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, u8* b);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *(u32*)b = *(u32*)(self + @N0@);
    *(f32*)(b + 4) = *(f32*)(self + @N1@);
    func_@A0@(self, b + 8);
}
