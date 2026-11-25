// Family template: tail call func_@A0@(this + @N0@, 1, this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 b, void* c);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, 1, self);
}
