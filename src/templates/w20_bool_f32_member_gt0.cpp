// Family template: bool result = !(self->f32[@N0@] <= 0.0f).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return !(*(f32*)(self + @N0@) <= 0.0f);
}
