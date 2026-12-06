#include "common.h"
extern "C" void func_001F94C0(void*);
struct C_0086CAC8 {
    f32 x, y, z;
    C_0086CAC8() { func_001F94C0(this); }
    virtual ~C_0086CAC8() {}
};
class UnkVirt_00989740 {
public:
    char pad[0x1C];
    virtual void v0(); virtual f32 v1();
};
class S : public UnkVirt_00989740 {
public:
    u8 p20[0x9F0 - 0x20]; C_0086CAC8 v9F0; u8 pA00[0xA60 - 0xA00]; s32 wA60; u8 pA64[0x14]; s32 wA78;
    u8 pA7C[8]; f32 fA84; u8 pA88[0xCA0 - 0xA88]; C_0086CAC8 vCA0; u8 pCB0[0xD20 - 0xCB0];
    C_0086CAC8 vD20; C_0086CAC8 vD30; C_0086CAC8 vD40;
};
extern "C" f32 func_0098CB20(S*);
extern "C" f32 func_0098CC40(S*);
extern "C" C_0086CAC8 func_00984220(C_0086CAC8*, const C_0086CAC8*);
extern "C" C_0086CAC8 func_00985B10(const C_0086CAC8*, const C_0086CAC8*);
extern "C" void Vec3_Normalize(C_0086CAC8*);
extern "C" void func_001F94D0(C_0086CAC8*, f32);
extern "C" void func_00989980(S*, C_0086CAC8*);
extern "C" void func_00989740(S* s) {
    C_0086CAC8 a;
    if (s->fA84 <= func_0098CB20(s)) {
        func_00984220(&s->vD40, &s->vCA0);
        s->vD40.y = 7.6f;
        func_00984220(&s->vD30, &func_00984220(&s->v9F0, &s->vD20));
    } else {
        s->wA60 = 1;
        s->wA78 = 1;
        C_0086CAC8 b = func_00985B10(&s->vD40, &s->vD20);
        b.y = 0.0f;
        Vec3_Normalize(&b);
        f32 f = func_0098CC40(s);
        func_001F94D0(&b, f * s->v1());
        func_00989980(s, &b);
        func_00984220(&s->v9F0, &s->vD30);
    }
}
