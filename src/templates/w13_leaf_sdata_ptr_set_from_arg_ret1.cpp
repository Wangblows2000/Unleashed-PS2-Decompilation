// Family template: stores *b at +@N0@ of the object pointed to by the small-data pointer D_@A0@ and returns 1. Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" s32 func_@SELF@(void* self, u32* b) {
    *(u32*)(D_@A0@ + @N0@) = *b;
    return 1;
}
