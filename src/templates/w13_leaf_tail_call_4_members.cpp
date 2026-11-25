// Family template: tail call func_@A0@(this + @N1@, word at +@N0@, this + @N2@, this + @N3@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, u32 b, void* c, void* d);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N1@, *(u32*)(self + @N0@), self + @N2@, self + @N3@);
}
