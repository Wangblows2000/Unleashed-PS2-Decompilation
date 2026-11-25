// Family template: clears the words at +0, +4, +0x14, +0x10, +0x1C, +0x18; returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Words8 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 g;
    u32 h;
};
extern "C" W13Words8* func_@SELF@(W13Words8* self) {
    self->a = 0;
    self->b = 0;
    self->f = 0;
    self->e = 0;
    self->h = 0;
    self->g = 0;
    return self;
}
