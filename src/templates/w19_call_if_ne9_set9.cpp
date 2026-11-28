// Family template: if (*(s32*)(self+@N0@) != 9) { func_@A0@(self + @N1@); *(s32*)(self+@N0@) = 9; }. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* p);
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) != 9) {
        func_@A0@(self + @N1@);
        *(s32*)(self + @N0@) = 9;
    }
}
