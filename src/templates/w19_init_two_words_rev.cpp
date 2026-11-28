// Family template: self[0] = c; self[1] = b; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self, s32 b, s32 c) {
    self[0] = c;
    self[1] = b;
    return self;
}
