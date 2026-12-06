#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct Q { f32 x, y, z, w; };
struct S {
    u8 p0[0x530]; Q q530; u8 p540[0x9E0 - 0x540];
    CVector_MORAY v9E0; CVector_MORAY v9F0; u8 pA00[0x58];
    f32 fA58; u8 uA5C[4]; s32 wA60; u8 pA64[0xCF0 - 0xA64]; s32 wCF0; u8 pCF4[0xC]; f32 fD00;
};
extern "C" f32 func_0098C950(S*);
extern "C" M func_001F8A30(const Q*);
extern "C" CVector_MORAY func_001F9C80(const M*);
extern "C" CVector_MORAY func_00985B10(const CVector_MORAY*, const CVector_MORAY*);
extern "C" void Vec3_Normalize(CVector_MORAY*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_00278F40(S*, f32);
extern "C" f32 func_00985CD0(S*, void*, f32, f32, f32);
extern "C" void func_00517780(Q*, s32, f32, f32, f32);
extern "C" void func_00516E70(Q*, const Q*, const Q*);
extern "C" void func_00516EF0(Q*, const Q*);
extern "C" void func_00985B20(S* s) {
    if (s->wA60 == 1) {
        f32 f = s->fA58 * func_0098C950(s);
        if (s->wCF0 != 5) f = f * s->fD00;
        CVector_MORAY a = func_001F9C80(&func_001F8A30(&s->q530));
        CVector_MORAY b = func_00985B10(&s->v9F0, &s->v9E0);
        a.y = 0.0f;
        b.y = 0.0f;
        Vec3_Normalize(&a);
        Vec3_Normalize(&b);
        f32 ra = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(a.x, a.z)));
        f32 rb = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(b.x, b.z)));
        f32 r = func_00985CD0(s, s->uA5C, rb, ra, f);
        Q q;
        func_00517780(&q, (s32)(182.04444f * r), 0.0f, 1.0f, 0.0f);
        func_00516E70(&s->q530, &s->q530, &q);
        func_00516EF0(&s->q530, &s->q530);
    }
}
