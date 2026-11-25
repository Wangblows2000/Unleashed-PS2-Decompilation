// Family template: copies the words at +4..+0x14 from b to this and returns this (assignment of a derived part,
// TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13W6 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
};
extern "C" W13W6* func_@SELF@(W13W6* self, W13W6* o) {
    self->b = o->b;
    self->c = o->c;
    self->d = o->d;
    self->e = o->e;
    self->f = o->f;
    return self;
}
