// Family template: self[0] = 0; self[1] = 0; self[2] = 0x80000000; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0x80000000;
    return self;
}
