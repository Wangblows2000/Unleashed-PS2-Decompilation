// Family template: if (*(s32*)(self+@N0@) != *(s32*)(self+@N1@)) { *(s32*)(self+@N1@) = *(s32*)(self+@N0@);
// *(s32*)(self+@N2@) = 0; }. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    s32 a = *(s32*)(self + @N0@);
    if (a != *(s32*)(self + @N1@)) {
        *(s32*)(self + @N1@) = a;
        *(s32*)(self + @N2@) = 0;
    }
}
