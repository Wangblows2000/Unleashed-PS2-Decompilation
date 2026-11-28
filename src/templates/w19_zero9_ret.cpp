// Family template: clears nine words, returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self) {
    self[0] = 0; self[1] = 0; self[2] = 0; self[3] = 0; self[4] = 0;
    self[5] = 0; self[6] = 0; self[7] = 0; self[8] = 0;
    return self;
}
