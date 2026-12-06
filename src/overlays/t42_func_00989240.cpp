#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct M { u8 b[64]; };
struct S {
    u8 p0[0x530]; u8 u530[0x9E0 - 0x530]; V u9E0; V u9F0; u8 pA00[0xCA0 - 0xA00];
    V uCA0; u8 pCB0[0xCD0 - 0xCB0]; V uCD0; f32 fCE0; f32 fCE4; u8 pCE8[0xD08 - 0xCE8]; s32 uD08; s32 uD0C;
    u8 pD10[0xD20 - 0xD10]; V uD20; V uD30;
};
extern "C" V func_00985B10(const V*, const V*);
extern "C" V func_00987960(const V*, const V*);
extern "C" V func_00987970(const V*, f32);
extern "C" V func_00984220(V*, const V*);
extern "C" f32 func_001F93A0(const V*);
extern "C" f32 Vec3_Normalize(V*);
extern "C" void func_001F94D0(V*, f32);
extern "C" void func_001F94E0(V*, const M*);
extern "C" M func_001FA2C0(s32);
extern "C" M func_001F8A30(const void*);
extern "C" V func_001F9C80(const M*);
extern "C" f32 func_00278FB0(S*, f32);
extern "C" f32 func_00989C20(S*);
extern "C" void func_00989240(S* s) {
    switch (s->uD08) {
    case 0: {
        V d = func_00985B10(&s->uCA0, &s->u9E0);
        d.y = 0.0f;
        Vec3_Normalize(&d);
        f32 a = func_00278FB0(s, s->fCE4 - s->fCE0);
        switch (s->uD0C) {
        case 1:
            func_001F94E0(&d, &func_001FA2C0((s32)(182.04443f * func_00278FB0(s, a * func_00989C20(s)))));
            break;
        case 2:
            func_001F94E0(&d, &func_001FA2C0((s32)(182.04443f * func_00278FB0(s, a * (2.0f * func_00989C20(s))))));
            break;
        }
        func_001F94D0(&d, 5.0f);
        func_00984220(&d, &func_00987960(&s->u9E0, &d));
        d.y = 7.6f;
        func_00984220(&s->u9F0, &d);
        func_00984220(&s->uD30, &func_00987960(&s->u9E0, &func_00987970(&func_001F9C80(&func_001F8A30(s->u530)), 5.0f)));
        func_00984220(&s->uD20, &s->uD30);
        break;
    }
    case 1:
    case 2: {
        func_00984220(&s->u9F0, &func_00987960(&s->uCA0, &s->uCD0));
        s->u9F0.y = s->u9E0.y;
        f32 l = func_001F93A0(&V(func_00985B10(&s->u9F0, &s->u9E0)));
        func_00984220(&s->uD30, &func_00987960(&s->u9E0, &func_00987970(&func_001F9C80(&func_001F8A30(s->u530)), l)));
        s->uD30.y = 7.6f;
        func_00984220(&s->uD20, &s->uD30);
        V g = func_00985B10(&s->uD20, &s->u9E0);
        g.y = 0.0f;
        if (func_001F93A0(&g) < 4.5f) {
            Vec3_Normalize(&g);
            func_00984220(&s->uD30, &func_00987960(&s->uD30, &func_00987970(&func_001F9C80(&func_001F8A30(s->u530)), 4.5f)));
            s->uD30.y = 7.6f;
            func_00984220(&s->uD20, &s->uD30);
        }
        break;
    }
    }
}
