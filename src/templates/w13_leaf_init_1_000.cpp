// Family template: stores 1 at +0 and clears the words at +4, +0xC, +8. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Init4 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};
extern "C" void func_@SELF@(W13Init4* self) {
    self->a = 1;
    self->b = 0;
    self->d = 0;
    self->c = 0;
}
