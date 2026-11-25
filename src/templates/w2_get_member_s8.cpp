// Family template: a getter returning the s8 member at offset @N0@ (`jr $ra; lb $v0, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s8 func_@SELF@(u8* self) {
    return *(s8*)(self + @N0@);
}
