// Family template: clears the words at +0 and +4 and the byte at +8; returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Init2W1B {
    u32 a;
    u32 b;
    u8 c;
};
extern "C" W13Init2W1B* func_@SELF@(W13Init2W1B* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    return self;
}
