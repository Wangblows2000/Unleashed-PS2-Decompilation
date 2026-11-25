// Family template: returns byte i of an array at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 func_@SELF@(u8* self, s32 i) {
    return (self + i)[@N0@];
}
