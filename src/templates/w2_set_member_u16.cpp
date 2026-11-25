// Family template: a setter storing the u16 argument at offset @N0@ (`jr $ra; sh $a1, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u16 v) {
    *(u16*)(self + @N0@) = v;
}
