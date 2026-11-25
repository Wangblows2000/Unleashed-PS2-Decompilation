// Family template: stores b at +0, then tail call func_@A0@(this + @N0@, c). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, void* c);
extern "C" void func_@SELF@(u8* self, u32 b, void* c) {
    *(u32*)self = b;
    func_@A0@(self + @N0@, c);
}
