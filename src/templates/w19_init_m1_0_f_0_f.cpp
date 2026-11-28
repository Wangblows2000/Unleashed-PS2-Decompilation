// Family template: self[0] = -1; self[1] = 0; self[2] = (@N0@ << 16); self[3] = 0; self[4] = (@N1@ << 16) (float bit
// patterns by high half); returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self) {
    self[0] = (u32)-1;
    self[1] = 0;
    self[2] = (u32)@N0@ << 16;
    self[3] = 0;
    self[4] = (u32)@N1@ << 16;
    return self;
}
