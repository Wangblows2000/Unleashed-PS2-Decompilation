// Family template: clears the word at +@N0@, stores the float argument at +@N1@ and 1 in the u8 at +@N2@. Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(u32*)(self + @N0@) = 0;
    *(f32*)(self + @N1@) = f;
    *(self + @N2@) = 1;
}
