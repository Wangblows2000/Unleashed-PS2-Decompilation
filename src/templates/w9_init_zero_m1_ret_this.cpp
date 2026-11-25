// Family template: word +0 = 0, word +4 = -1; return this (constructor-like initialiser).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self) {
    self[0] = 0;
    self[1] = -1;
    return self;
}
