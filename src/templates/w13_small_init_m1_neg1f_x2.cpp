// Family template: stores -1 at +0 and -1.0f at +8 and +4; returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13IFF {
    s32 a;
    f32 b;
    f32 c;
};
extern "C" W13IFF* func_@SELF@(W13IFF* self) {
    self->a = -1;
    self->c = -1.0f;
    self->b = -1.0f;
    return self;
}
