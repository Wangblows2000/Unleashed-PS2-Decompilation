// Family template: func_@A0@(this + @N0@); func_@A1@(this + @N1@, this + @N2@, 0x80000000, 0).
// Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a);
extern "C" void func_@A1@(void* a, void* b, u32 c, u32 d);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@);
    func_@A1@(self + @N1@, self + @N2@, 0x80000000, 0);
}
