// Family template: *(u32*)self = 0x01000001; *(u32*)(self+4) = 0; returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(u32* self) {
    self[0] = 0x01000001;
    self[1] = 0;
    return self;
}
