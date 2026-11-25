// Family template: copies a word and a float from b to +@N0@ and +@N1@, then tail call func_@A0@(this, b + 8)
// (serialisation step, TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, u8* b);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *(u32*)(self + @N0@) = *(u32*)b;
    *(f32*)(self + @N1@) = *(f32*)(b + 4);
    func_@A0@(self, b + 8);
}
