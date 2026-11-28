// Family template: self[3] = 1; r = func_@A0@(self[0], 1.0f, self[1]); self[0] = r; if (!(r < 1.0f)) { self[3] = 0; return 1; } return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(f32 x, f32 lo, f32 range);
extern "C" s32 func_@SELF@(f32* self) {
    f32 r;
    *(s32*)(self + 3) = 1;
    r = func_@A0@(self[0], 1.0f, self[1]);
    self[0] = r;
    if (!(r < 1.0f)) {
        *(s32*)(self + 3) = 0;
        return 1;
    }
    return 0;
}
