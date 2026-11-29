#include "common.h"
struct Obj { char pad0[0x134]; f32 a; f32 b; char pad1[8]; s32 state; char pad2[0x1A3 - 0x148]; u8 mode; };
extern "C" s32 func_002ADB50(Obj* self) {
    if (self->mode == 1) {
        s32 st = self->state;
        s32 m;
        if (st == 1 || st == 3) m = 1; else m = 0;
        if (!m) {
            if (!(self->a <= 0.6f * self->b)) return 1;
        }
    }
    return 0;
}
