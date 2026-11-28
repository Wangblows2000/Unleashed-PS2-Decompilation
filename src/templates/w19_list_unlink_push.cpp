// Family template: n = *(self+@N0@); *(self+@N2@) = n->@N1@; n->@N1@ = self; n->@N3@--; return 1. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    u8* n = *(u8**)(self + @N0@);
    *(u32*)(self + @N2@) = *(u32*)(n + @N1@);
    *(u8**)(n + @N1@) = self;
    *(s32*)(n + @N3@) -= 1;
    return 1;
}
