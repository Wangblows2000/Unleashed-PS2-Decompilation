// Family template: tail call func_@A0@(self + @N0@, self, 2, D_@A1@, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(u8* p, u8* self, s32 a, u8* g, s32 c);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, self, 2, D_@A1@, 0);
}
