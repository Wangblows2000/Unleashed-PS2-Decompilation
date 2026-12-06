#include "common.h"
struct CVector_MORAY {
    f32 x; f32 y; f32 z;
    CVector_MORAY() {}
    virtual ~CVector_MORAY() {}
};
struct OB { u8 u0[0x1C]; };
struct O : OB {
    virtual void v0(); virtual f32 v1();
    u8 pad[0x9E0 - 0x20]; u8 u9E0[0x10]; u8 u9F0[0x10]; u8 p2[0xA78 - 0xA00]; s32 uA78; u8 p3[0xD20 - 0xA7C]; u8 uD20[0x10]; u8 uD30[0x10];
};
extern "C" CVector_MORAY func_00985B10(void*, void*);
extern "C" void Vec3_Normalize(CVector_MORAY*);
extern "C" f32 func_0098CB80(O*);
extern "C" void func_001F94D0(CVector_MORAY*, f32);
extern "C" void func_001F92E0(void*, CVector_MORAY*);
extern "C" CVector_MORAY func_00984220(void*, void*);
extern "C" void func_009896A0(O* s) {
    s->uA78 = 1;
    CVector_MORAY t = func_00985B10(s->uD20, s->u9E0);
    t.y = 0.0f;
    Vec3_Normalize(&t);
    f32 f = func_0098CB80(s);
    func_001F94D0(&t, f * s->v1());
    func_001F92E0(s->uD30, &t);
    func_00984220(s->u9F0, s->uD30);
}
