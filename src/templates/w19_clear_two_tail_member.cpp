// Family template: *(s32*)(self+@N0@) = 0; *(s32*)(self+@N1@) = 0; tail call func_@A0@(*(s32*)(b+@N2@)). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 a);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *(s32*)(self + @N0@) = 0;
    *(s32*)(self + @N1@) = 0;
    func_@A0@(*(s32*)(b + @N2@));
}
