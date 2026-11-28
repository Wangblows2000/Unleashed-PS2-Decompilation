// Family template: clears three words at +@N0@, +@N1@, +@N2@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    *(s32*)(self + @N1@) = 0;
    *(s32*)(self + @N2@) = 0;
}
