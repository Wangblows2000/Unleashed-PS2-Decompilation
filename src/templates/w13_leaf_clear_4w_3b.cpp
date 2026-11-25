// Family template: clears the words at +4, +0, +8, +0xC and the bytes at +0x10..+0x12. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13W4B3 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 e;
    u8 f;
    u8 g;
};
extern "C" void func_@SELF@(W13W4B3* self) {
    self->b = 0;
    self->a = 0;
    self->c = 0;
    self->d = 0;
    self->e = 0;
    self->f = 0;
    self->g = 0;
}
