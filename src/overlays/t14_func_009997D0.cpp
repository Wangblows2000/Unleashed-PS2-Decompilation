#include "common.h"
struct O {
    u8 p0[0x520]; u8 u520[0x10];
    u8 p1[0xCAC - 0x530]; f32 fCAC[3]; f32 fCB8[3];
    u8 p2[0x1190 - 0xCC4]; u8 u1190[0x10];
    u8 p3[0x11F0 - 0x11A0]; s32 u11F0;
    u8 p4[0x1218 - 0x11F4]; s32 u1218; u8 p5[8]; s32 u1224; f32 u1228; s32 u122C;
    u8 p6[0x1294 - 0x1230]; s32 u1294;
};
extern "C" void func_00984210(O*, u32, s32, s32, f32);
extern "C" f32 func_001F94F0(void*, void*);
extern "C" void func_00279210(O*, s32);
extern "C" void func_00984E50(O*, s32, void*, s32);
extern "C" void func_00986D60(O*);
extern "C" void func_009997D0(O* s) {
    s->u1294 = 1;
    if (s->u122C == 0) s->u1218 = 0;
    s->u122C = 1;
    switch (s->u1224) {
    case 1: {
        s->u1228 = s->fCB8[s->u11F0] / s->fCAC[s->u11F0];
        f32 d = func_001F94F0(s->u1190, s->u520);
        if (s->u1294 && d < 12.0f) func_00984210(s, 0x11, 1, 1, 0.2f);
        else func_00984210(s, 0x1C, 1, 1, 0.2f);
        func_00279210(s, 0);
        func_00984E50(s, 0x10, s->u520, 0);
        func_00986D60(s);
        break;
    }
    case 2:
        func_00279210(s, 0);
        func_00984210(s, 7, 1, 1, 0.2f);
        break;
    }
}
