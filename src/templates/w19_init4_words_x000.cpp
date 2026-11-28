// Family template: self[0] = 0x01000001; self[1] = self[2] = self[3] = 0; returns self. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self) {
    self[0] = 0x01000001;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
    return self;
}
