// Family template: D_@A0@[self->u32@0x19C].b of 12-byte float records.
// SYMBOL: func_@SELF@
#include "common.h"
struct R3 { f32 a, b, c; };
extern R3 D_@A0@[];
extern "C" f32 func_@SELF@(u8* self) {
    return D_@A0@[*(s32*)(self + 0x19C)].b;
}
