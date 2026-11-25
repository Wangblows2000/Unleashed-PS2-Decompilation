// Family template: clears the words at +0xC, +8, +4, +0 (in that order). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Words4 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};
extern "C" void func_@SELF@(W13Words4* self) {
    self->d = 0;
    self->c = 0;
    self->b = 0;
    self->a = 0;
}
