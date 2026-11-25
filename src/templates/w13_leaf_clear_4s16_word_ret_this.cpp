// Family template: clears four u16 fields and the word at +8; returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Init4H {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u32 e;
};
extern "C" W13Init4H* func_@SELF@(W13Init4H* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    self->e = 0;
    return self;
}
