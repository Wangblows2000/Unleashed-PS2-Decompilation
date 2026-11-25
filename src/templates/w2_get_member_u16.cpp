// Family template: a getter returning the u16 member at offset @N0@ (`jr $ra; lhu $v0, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u16 func_@SELF@(u8* self) {
    return *(u16*)(self + @N0@);
}
