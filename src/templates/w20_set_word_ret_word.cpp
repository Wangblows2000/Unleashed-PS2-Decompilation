// Family template: self->w@N0@ = v; return self->w@N1@.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self, u32 v) {
    *(u32*)(self + @N0@) = v;
    return *(u32*)(self + @N1@);
}
