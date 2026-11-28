// Family template: if the word at +@N0@ is set, calls func_@A0@ with the global D_@A1@ (small data), and clears the word. Hand-written from ENM_DAY 0x00923350; roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A1@;
extern "C" void func_@A0@(u32 a);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(D_@A1@);
        *(u32*)(self + @N0@) = 0;
    }
}
