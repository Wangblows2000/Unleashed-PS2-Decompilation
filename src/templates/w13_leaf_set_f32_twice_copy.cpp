// Family template: stores f at +8 and +0xC, then copies +8 to +4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13F3 {
    u32 pad0;
    f32 a;
    f32 b;
    f32 c;
};
extern "C" void func_@SELF@(W13F3* self, f32 f) {
    self->b = f;
    self->c = f;
    self->a = self->b;
}
