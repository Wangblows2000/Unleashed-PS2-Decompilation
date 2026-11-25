// Family template: a setter clearing the u8 member at offset @N0@ (`jr $ra; sb $zero, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u8*)(self + @N0@) = 0;
}
