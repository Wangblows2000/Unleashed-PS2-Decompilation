// Family template: returns whether (b & word at +@N0@) == b (all bits of b set). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self, u32 b) {
    return (b & *(u32*)(self + @N0@)) == b;
}
