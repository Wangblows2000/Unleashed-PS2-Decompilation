// Family template: clears the words at +0, +4, +8 and +0x10. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Words5 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
};
extern "C" void func_@SELF@(W13Words5* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->e = 0;
}
