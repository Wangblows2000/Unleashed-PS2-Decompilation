// Family template: tail call func_@A0@(this + @N1@, b, c, word at +@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, void* b, void* c, u32 d);
extern "C" void func_@SELF@(u8* self, void* b, void* c) {
    func_@A0@(self + @N1@, b, c, *(u32*)(self + @N0@));
}
