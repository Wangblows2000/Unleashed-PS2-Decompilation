// Family template: clears the words at +0, +4, +8, stores -1 at +0xC; returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Init4 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};
extern "C" W13Init4* func_@SELF@(W13Init4* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = -1;
    return self;
}
