#include "common.h"
struct O32 { char pad[0x8C]; f32 a; char pad2[0xB0 - 0x90]; f32 b; };
extern s32 D_0087F7C4[];
extern "C" f32 func_00332690(void);
extern "C" s32 func_00332720(O32* self) {
    f32 v = D_0087F7C4[0] == 0 ? self->b : self->a;
    if (v <= 0.0f) return 1;
    f32 g = func_00332690();
    s32 r = 1;
    if (g >= v) r = 0;
    return r;
}
