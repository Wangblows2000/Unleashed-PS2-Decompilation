// Family template: three zero words then vptr at +0xC (global address via lui); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" s32* func_@SELF@(s32* self) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = (s32)D_@A0@;
    return self;
}
