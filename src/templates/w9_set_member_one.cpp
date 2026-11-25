// Family template: word at this+@N0@ = 1; return 1 (one register holds both, hence $v0).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) = 1;
    return 1;
}
