// Family template: copy three f32 from c to self + b * 16. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 b, f32* c) {
    f32* d = (f32*)(self + (b << 4));
    d[0] = c[0];
    d[1] = c[1];
    d[2] = c[2];
}
