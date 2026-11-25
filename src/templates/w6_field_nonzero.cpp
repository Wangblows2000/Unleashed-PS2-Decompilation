// Family template: returns whether the 32-bit member at offset @N0@ of `this` is non-zero
// (`lw $v0, N($a0); jr $ra; sltu $v0, $zero, $v0`). Owner class and member name unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(s32*)(self + @N0@) != 0;
}
