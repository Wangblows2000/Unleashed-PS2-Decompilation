// Family template: a getter returning the float member at offset @N0@ of `this` (`jr $ra; lwc1 $f0, N($a0)`).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    return *(f32*)(self + @N0@);
}
