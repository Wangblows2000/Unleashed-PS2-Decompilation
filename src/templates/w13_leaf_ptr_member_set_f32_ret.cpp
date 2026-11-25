// Family template: stores the float argument at +@N1@ of the object pointed to by the word at +@N0@ and returns it.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self, f32 v) {
    *(f32*)(*(u8**)(self + @N0@) + @N1@) = v;
    return v;
}
