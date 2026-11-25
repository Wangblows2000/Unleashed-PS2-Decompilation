// Family template: clears the words at +4 and +0xC and the bytes at +0x10, +0x11, +0x12. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Clear5 {
    u32 pad0;
    u32 a;
    u32 pad8;
    u32 b;
    u8 c;
    u8 d;
    u8 e;
};
extern "C" void func_@SELF@(W13Clear5* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    self->e = 0;
}
