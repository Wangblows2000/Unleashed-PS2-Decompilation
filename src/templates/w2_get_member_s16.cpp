// Family template: a getter returning the s16 member at offset @N0@ (`jr $ra; lh $v0, N($a0)`).
// Owners unknown; the member is addressed by offset @N0@ from `this`.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s16 func_@SELF@(u8* self) {
    return *(s16*)(self + @N0@);
}
