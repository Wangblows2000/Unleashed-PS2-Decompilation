// Family template: a getter returning the u8 member at offset @N0@ (`jr $ra; lbu $v0, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@SELF@(u8* self) {
    return *(u8*)(self + @N0@);
}
