#include "common.h"
struct CVector_LANCER;
extern "C" void func_001F9760(CVector_LANCER*, const CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct V4_00987880 { f32 x; f32 y; f32 z; f32 w; V4_00987880(const V4_00987880& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct P_00987880 { u8 u0[0x670]; s32 u670; };
struct M_00987880 { u8 u0[0x40]; CVector_LANCER u40; CVector_LANCER u50; };
struct O_00987880 {
    u8 u0[0x520]; u8 u520[0x10]; V4_00987880 u530; u8 p0[0x994 - 0x540]; M_00987880* u994;
    u8 p1[0xCE0 - 0x998]; s32 uCE0; u8 p2[0x11BC - 0xCE4]; P_00987880* u11BC[6];
};
extern "C" u32 func_00680488();
extern "C" CVector_LANCER func_009879F0(O_00987880*, u32);
extern "C" void func_00999EA0(P_00987880*, CVector_LANCER*, V4_00987880*, CVector_LANCER*, CVector_LANCER*, s32);
extern "C" void func_002C5D30(s32, void*, s32, s32, f32);
extern "C" void func_00987880(O_00987880* s) {
    if (s->u994 == 0) return;
    for (s32 i = 0; i < 6; i++) {
        if (s->u11BC[i]->u670 != 0) continue;
        CVector_LANCER t = func_009879F0(s, func_00680488() % 14);
        V4_00987880 c = s->u530;
        CVector_LANCER a(s->u994->u50);
        CVector_LANCER b(s->u994->u40);
        s32 sign;
        if (s->uCE0) sign = 1; else sign = -1;
        s32 r = (s32)func_00680488() % 3;
        s->uCE0 = !s->uCE0;
        func_00999EA0(s->u11BC[i], &t, &c, &a, &b, sign * r);
        func_002C5D30(0x223AE, s->u520, 0, 0, 0.0f);
        return;
    }
}
