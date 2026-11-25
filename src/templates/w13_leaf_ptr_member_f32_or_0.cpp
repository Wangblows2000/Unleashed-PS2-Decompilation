// Family template: returns the float at +@N1@ of the object pointed to by the word at +@N0@, or 0.0f when it is
// null. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    u8* p = *(u8**)(self + @N0@);
    if (p) return *(f32*)(p + @N1@);
    return 0.0f;
}
