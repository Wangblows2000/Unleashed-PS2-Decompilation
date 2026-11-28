// Family template: *self = -1; returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self) {
    *self = -1;
    return self;
}
