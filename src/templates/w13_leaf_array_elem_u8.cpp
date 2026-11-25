// Family template: returns the u8 at +@N1@ of element i of an array of @N0@-byte records starting at this
// (constant multiply). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@SELF@(u8* self, s32 i) {
    return (self + i * @N0@)[@N1@];
}
