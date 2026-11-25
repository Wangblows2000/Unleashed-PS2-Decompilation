// Family template: tail call func_@A0@(this + @N0@, this, 2, D_@A1@, @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A1@[];
extern "C" void func_@A0@(void* a, void* b, s32 c, void* d, s32 e);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, self, 2, D_@A1@, @N1@);
}
