// Family template: clears bytes 0, 1, 2 and the word at 4; returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Init3B {
    u8 a;
    u8 b;
    u8 c;
    u32 d;
};
extern "C" W13Init3B* func_@SELF@(W13Init3B* self) {
    self->a = 0;
    self->b = 0;
    self->d = 0;
    self->c = 0;
    return self;
}
