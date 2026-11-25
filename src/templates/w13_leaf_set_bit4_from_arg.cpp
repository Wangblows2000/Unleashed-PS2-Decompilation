// Family template: sets bit 4 of the u8 at +4 from bit 0 of the argument (bit-field write). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Bits4 {
    u32 pad0;
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
};
extern "C" void func_@SELF@(W13Bits4* self, u32 v) {
    self->b4 = v;
}
