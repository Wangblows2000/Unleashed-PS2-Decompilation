// Family template: self[0] = 0; self[1] = 0; self[2] = *b; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self, u32* b) {
    self[0] = 0;
    self[1] = 0;
    self[2] = *b;
    return self;
}
