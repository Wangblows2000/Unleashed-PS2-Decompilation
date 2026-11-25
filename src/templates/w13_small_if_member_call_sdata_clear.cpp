// Family template: if the word at +@N0@ is set, calls func_@A0@(D_@A1@) and clears the small-data word D_@A2@. Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A1@;
extern u32 D_@A2@;
extern "C" void func_@A0@(void* o);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(D_@A1@);
        D_@A2@ = 0;
    }
}
