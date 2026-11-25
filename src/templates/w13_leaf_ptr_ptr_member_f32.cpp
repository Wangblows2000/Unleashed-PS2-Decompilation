// Family template: returns the float at +@N2@ of the object reached through the pointers at +@N0@ and then +@N1@.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    return *(f32*)(*(u8**)(*(u8**)(self + @N0@) + @N1@) + @N2@);
}
