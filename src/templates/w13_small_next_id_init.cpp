// Family template: stores the small-data u16 counter D_@A0@ at +0 and increments it, clears the bytes at +2 and +3;
// returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13IdB2 {
    u16 id;
    u8 a;
    u8 b;
};
extern u16 D_@A0@;
extern "C" W13IdB2* func_@SELF@(W13IdB2* self) {
    self->id = D_@A0@;
    D_@A0@++;
    self->a = 0;
    self->b = 0;
    return self;
}
