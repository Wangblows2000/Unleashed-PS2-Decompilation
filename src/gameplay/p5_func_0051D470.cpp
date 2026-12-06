#include "common.h"
struct V3_0051D470 { f32 x, y, z; };
struct Q_0051D470 { f32 x, y, z, w; };
struct Out_0051D470 {
    V3_0051D470 t;
    f32 pad0C;
    Q_0051D470 q;
    V3_0051D470 s;
};
struct Track_0051D470 { u8 b[0x90]; };
struct Anim_0051D470 { u8 pad[0x30]; Track_0051D470* tracks; };
struct Ctrl_0051D470 { u32 flags; f32 f4; f32 f8; };
extern "C" {
extern Anim_0051D470* D_00873C50;
s32 func_00518EE0(f32* t, u32 flags, f32 a, f32 b, f32 c);
void func_0051CDC0(Out_0051D470* out, Anim_0051D470* anim, s32 idx);
void func_0051D070(f32* a, f32* b, f32* c, V3_0051D470* t, V3_0051D470* s, Q_0051D470* q, s32 z,
                   Track_0051D470* tr, f32 time, s32 idx, Ctrl_0051D470* ctrl, s32 z2);
}
extern "C" void func_0051D470(Out_0051D470* out, Anim_0051D470* anim, s32 idx, Ctrl_0051D470* ctrl, f32 time) {
    if (ctrl->flags & 1) {
        D_00873C50 = anim;
        if (!func_00518EE0(&time, ctrl->flags, ctrl->f4, ctrl->f8, time)) {
            func_0051CDC0(out, anim, idx);
            return;
        }
        f32 a, b, c;
        V3_0051D470 t;
        V3_0051D470 s;
        Q_0051D470 q;
        func_0051D070(&a, &b, &c, &t, &s, &q, 0, &anim->tracks[idx], time, idx, ctrl, 0);
        out->t = t;
        out->q = q;
        out->s = s;
    }
}
