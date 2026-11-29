#include "common.h"
struct Obj { u8 pad[0x10]; f32 w; u8 pad2[0xC]; f32 v20[4]; f32 v30[4]; };
extern "C" f32 D_0087052C;
extern "C" f32 D_008702D4;
extern "C" void func_008D2480(u8* self, s32 kind) {
    Obj* o = *(Obj**)(self + 0xA68);
    if (o == 0) return;
    s32 mode = *(s32*)(self + 0x9E8);
    f32 x;
    f32 y = 1.45f;
    if (mode == 1) {
        y = y * (*(f32*)(self + 0x514) - 0.35f);
    }
    switch (kind) {
    case 1:
        x = D_008702D4;
        break;
    default:
        x = 0.5f;
        break;
    case 2:
        x = D_0087052C;
        y = x;
        if (mode == 1) {
            y *= 2.5f;
        }
        break;
    }
    if (mode == 1) {
        x = x * (*(f32*)(self + 0x510) - 0.35f);
    }
    o->v20[0] = 0.0f; o->v20[1] = x; o->v20[2] = 0.0f; o->v20[3] = 0.0f; o->v20[3] = o->w;
    o = *(Obj**)(self + 0xA68);
    o->v30[0] = 0.0f; o->v30[1] = y - x; o->v30[2] = 0.0f; o->v30[3] = 0.0f; o->v30[3] = o->w;
    (*(Obj**)(self + 0xA68))->w = x;
}
