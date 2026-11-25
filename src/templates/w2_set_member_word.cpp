// Family template: a setter storing the second argument into the 32-bit member at offset @N0@ of `this`
// (`jr $ra; sw $a1, N($a0)`). Owners unknown; the member is addressed by offset.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 v) {
    *(u32*)(self + @N0@) = v;
}
