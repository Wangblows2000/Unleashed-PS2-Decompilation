// Family template: *out = self->f32@@N0@ * f.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, int unused, f32 f, f32* out) {
    *out = *(f32*)(self + @N0@) * f;
}
