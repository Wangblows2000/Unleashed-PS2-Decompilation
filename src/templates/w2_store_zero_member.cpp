// Family template: a setter clearing the 32-bit member at offset @N0@ of `this` (`jr $ra; sw $zero, N($a0)`),
// e.g. reset()/clear() of a pointer member. Owners unknown; the member is addressed by offset.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) = 0;
}
