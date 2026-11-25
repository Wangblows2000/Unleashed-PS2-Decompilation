// Family template: a getter returning the 32-bit member at offset @N0@ of `this` (`lw $v0, N($a0)` in the delay
// slot), e.g. iterator/node accessors and plain getters. Owners unknown; the member is addressed by offset
// (a padded struct cannot express offset 0).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    return *(u32*)(self + @N0@);
}
