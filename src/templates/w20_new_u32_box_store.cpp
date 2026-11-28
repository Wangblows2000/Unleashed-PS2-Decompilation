// Family template: *self = new u32(v) (operator new 4; null-checked); returns self.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __nw__FUi(unsigned n);
extern "C" u32** func_@SELF@(u32** self, u32 v) {
    u32* p = (u32*)__nw__FUi(4);
    if (p) *p = v;
    *self = p;
    return self;
}
