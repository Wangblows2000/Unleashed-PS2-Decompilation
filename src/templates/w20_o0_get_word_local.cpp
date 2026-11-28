// Family template (-O0): u32 r = *(u32*)(self+@N0@); return r; (local kept in s0).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    u32 r = *(u32*)(self + @N0@);
    return r;
}
