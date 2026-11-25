// Family template (TENTATIVE): return (u8)(r <= func_@A0@(pos, this + @N0@)) (distance check; the u8 cast
// reproduces the andi 0xFF of the original).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(void* a, void* b);
extern "C" s32 func_@SELF@(u8* self, void* pos, f32 r) {
    return (u8)(r <= func_@A0@(pos, self + @N0@));
}
