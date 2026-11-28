// Family template: *(s32*)(self+@N0@) = a; tail call func_@A0@(self + @N1@, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* p, s32 z);
extern "C" void func_@SELF@(u8* self, s32 a) {
    *(s32*)(self + @N0@) = a;
    func_@A0@(self + @N1@, 0);
}
