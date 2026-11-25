// Family template: stores *b at +@N0@ and the constant @N1@ at +@N2@ (a tagged value, TENTATIVE). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32* b) {
    *(u32*)(self + @N0@) = *b;
    *(s32*)(self + @N2@) = @N1@;
}
