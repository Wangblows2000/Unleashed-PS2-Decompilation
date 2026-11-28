// Family template: self[1] = 0x01000001; self[2] = 0; self[3] = 0x01000001; self[4] = 0; returns self. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self) {
    self[1] = 0x01000001;
    self[2] = 0;
    self[3] = 0x01000001;
    self[4] = 0;
    return self;
}
