// Family template: zero five consecutive words at this and return this (constructor-like). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4WORD5
#define DEF_W4WORD5
struct W4Word5 {
    u32 a, b, c, d, e;
};
#endif
extern "C" W4Word5* func_@SELF@(W4Word5* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    self->e = 0;
    return self;
}
