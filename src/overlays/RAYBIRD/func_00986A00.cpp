#include "common.h"
extern "C" f32 fabsf(f32);
struct O { u8 p0[0x28]; f32 f28; u8 p1[0x70-0x2C]; f32 f70; f32 f74; u8 p2[0xB0-0x78]; f32 fB0; };
struct S { u8 p0[0xAC4]; O* oAC4; u8 p1[0xC70-0xAC8]; s32 uC70; };
extern "C" void func_00447460(O*, f32);
extern "C" s32 func_00986A00(S* s, f32 target, f32 step) {
    if (s->uC70 == 0) return 1;
    if (s->uC70 == 2) {
        O* o = s->oAC4;
        if (!(o->f70 <= -2.2f)) { func_00447460(o, 2.2f + o->f70); return 1; }
    }
    O* o = s->oAC4;
    f32 d = target - ((o->f74 + o->f28) - o->fB0);
    s32 r = 0;
    if (fabsf(d) > step) { if (d < 0.0f) step = -step; }
    else { step = d; r = 1; }
    func_00447460(s->oAC4, step);
    return r;
}
