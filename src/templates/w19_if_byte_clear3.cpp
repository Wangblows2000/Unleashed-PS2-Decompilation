// Family template: if (*(u8*)(self+@N0@)) { *(u8*)(self+@N0@) = 0; *(s32*)(self+@N1@) = 0; *(s32*)(self+@N2@) = 0; }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    if (*(u8*)(self + @N0@)) {
        *(u8*)(self + @N0@) = 0;
        *(s32*)(self + @N1@) = 0;
        *(s32*)(self + @N2@) = 0;
    }
}
