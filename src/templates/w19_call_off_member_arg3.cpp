// Family template: tail call func_@A0@(self + @N0@, *(s32*)(self+@N1@) + ..) with a1 from member array. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* a, u8* b, s32 c, s32 d);
extern "C" void func_@SELF@(u8* self, s32 d) {
    s32 n = *(s32*)(self + @N0@);
    func_@A0@(self + @N1@, *(u8**)(self + @N2@) + n * 8, 1, d);
}
