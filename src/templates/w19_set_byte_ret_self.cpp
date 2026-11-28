// Family template: *self = b; return self (byte). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, u8 b) {
    *self = b;
    return self;
}
