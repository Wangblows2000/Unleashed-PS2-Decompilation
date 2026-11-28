// Family template: tail call func_@A0@(self + @N0@, self, a). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* p, u8* self, s32 a);
extern "C" void func_@SELF@(u8* self, s32 a) {
    func_@A0@(self + @N0@, self, a);
}
