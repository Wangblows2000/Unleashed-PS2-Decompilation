// SYMBOL: func_@SELF@
#include "common.h"
// Loop over a pointer array in this; for each element store two words, then if its sub-pointer is set store the same two words there.
extern "C" void func_@SELF@(u8* self, u32 a, u32 b) {
    for (u32 i = 0; i < *(u32*)(self + @N1@); i++) {
        u8* e = (*(u8***)(self + @N0@))[i];
        *(u32*)(e + @N2@) = a;
        *(u32*)(e + @N3@) = b;
        u8* s = *(u8**)(e + @N4@);
        if (s) {
            *(u32*)(s + @N5@) = a;
            *(u32*)(s + @N6@) = b;
        }
    }
}
