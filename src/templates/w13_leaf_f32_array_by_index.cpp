// Family template: returns element i of a float array at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self, s32 i) {
    return ((f32*)(self + @N0@))[i];
}
