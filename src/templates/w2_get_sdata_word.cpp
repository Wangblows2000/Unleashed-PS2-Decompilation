// Family template: return a 32-bit global in the small-data area (`jr $ra; lw $v0, D($gp)`), e.g. singleton
// instance getters. @A0@ the global.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A0@;
extern "C" u32 func_@SELF@() {
    return D_@A0@;
}
