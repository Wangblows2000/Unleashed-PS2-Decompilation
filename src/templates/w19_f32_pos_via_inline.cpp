// Family template: return (u8)(*(f32*)(self+N0) > 0.0f) via an inline s32 helper. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
static inline s32 pos(f32 v) { return v > 0.0f; }
extern "C" u8 func_@SELF@(u8* self) {
    return (u8)pos(*(f32*)(self + @N0@));
}
