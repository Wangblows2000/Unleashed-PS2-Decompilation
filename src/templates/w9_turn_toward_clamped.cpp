// Family template (TENTATIVE): turn toward a target: d = func_@A0@(target, this + 0x520) (a vector-like object, vptr
// C_@A1@ at +0xC); angle = (s32)(10430.378f * func_@A2@(-d.z, d.x)) + 0x4000 (atan2-like, as w6_atan2_to_angle16);
// the 16-bit difference to the angle at this+@N0@ is wrapped and clamped to [-lim, lim] and added to it; then
// func_@A4@(this, func_@A3@(&D_@A5@, angle)); func_@A6@(this + 0xA70, func_@A7@(func_@A8@(this + 0x530), &D_@A9@));
// unkA90 = unkA70 * scale; unkA98 = unkA78 * scale. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A1@() {}
};
struct W9Tmp16 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
struct W9Tmp40 {
    u32 unk0[16];
};
extern "C" {
extern u8 D_@A5@[];
extern u8 D_@A9@[];
C_@A1@ func_@A0@(void* target, void* pos);
f32 func_@A2@(f32 y, f32 x);
W9Tmp16 func_@A3@(void* tbl, u32 key);
void func_@A4@(void* self, const W9Tmp16& v);
W9Tmp40 func_@A8@(void* src);
C_@A1@ func_@A7@(const W9Tmp40& a, void* b);
C_@A1@ func_@A6@(void* dst, const C_@A1@& s);
}
struct W9Turner {
    u8 pad[@N0@];
    s32 angle;
};
struct W9TurnerVel {
    u8 unk0[0xA60];
    u8 unkA60[0x10];
    f32 unkA70;
    f32 unkA74;
    f32 unkA78;
    u8 unkA7C[0x14];
    f32 unkA90;
    f32 unkA94;
    f32 unkA98;
};
extern "C" void func_@SELF@(W9Turner* self, void* target, s32 lim, f32 scale) {
    C_@A1@ d = func_@A0@(target, (u8*)self + 0x520);
    s32 diff = (u16)((s32)(10430.3779296875f * func_@A2@(-d.z, d.x)) + 0x4000 - self->angle);
    if (diff & 0x8000) {
        diff -= 0x10000;
        if (diff < -lim) {
            diff = -lim;
        }
    } else if (diff > lim) {
        diff = lim;
    }
    self->angle += diff;
    func_@A4@(self, func_@A3@(D_@A5@, self->angle));
    func_@A6@((u8*)self + 0xA70, func_@A7@(func_@A8@((u8*)self + 0x530), D_@A9@));
    ((W9TurnerVel*)self)->unkA90 = ((W9TurnerVel*)self)->unkA70 * scale;
    ((W9TurnerVel*)self)->unkA98 = ((W9TurnerVel*)self)->unkA78 * scale;
}
