// Family template: a setter storing the u8 argument at offset @N0@ (`jr $ra; sb $a1, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8 v) {
    *(u8*)(self + @N0@) = v;
}
