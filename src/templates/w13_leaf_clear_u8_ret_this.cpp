// Family template: clears the u8 at +0 and returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    *self = 0;
    return self;
}
