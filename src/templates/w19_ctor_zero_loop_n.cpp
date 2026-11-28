// Family template: constructor-like loop: for (i = 0; i < @N0@; i++) self[i] = 0; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self) {
    u32 i;
    for (i = 0; i < @N0@; i++) self[i] = 0;
    return self;
}
