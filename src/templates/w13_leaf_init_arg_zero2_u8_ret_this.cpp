// Family template: stores b at +0, clears the words at +4 and +8 and the byte at +0xC; returns this. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13InitA0 {
    u32 a;
    u32 b;
    u32 c;
    u8 d;
};
extern "C" W13InitA0* func_@SELF@(W13InitA0* self, u32 v) {
    self->a = v;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    return self;
}
