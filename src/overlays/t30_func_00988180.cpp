#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
struct E90 { u8 b[0x90]; };
struct X16 { f32 v[16]; };
struct M594 { u8 p[0x110]; f32 f110; };
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28();
};
class O : public B {
public:
    char p0[0x520 - 0x20];
    CVector_KEEPER u520; u8 u530[0x10]; char p0b[0x594 - 0x540]; M594* u594;
    char p0c[0xB00 - 0x598]; f32 fB00[4];
    char p1[0xD70 - 0xB10]; CVector_KEEPER uD70; u8 pD80[0x40]; E90 uDC0[1];
    char p1b[0x1048 - 0xE50]; s32 u1048; s32 p104C; CVector_KEEPER u1050;
    char p1c[0x1190 - 0x1060]; CVector_KEEPER u1190;
    char p1d[0x11A4 - 0x11A0]; f32 f11A4; char p1e[0x11B0 - 0x11A8]; s32 u11B0;
    char p1f[0x11F0 - 0x11B4]; s32 u11F0;
    char p1g[0x1214 - 0x11F4]; s32 u1214;
    char p2[0x1248 - 0x1218]; s32 u1248;
};
extern "C" s32 func_00984B00(O*, CVector_KEEPER*, f32);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(const CVector_KEEPER&);
extern "C" void func_00278C80(O*, void*, void*, f32, f32, f32);
extern "C" X16 func_001F8A30(void*);
extern "C" CVector_KEEPER func_001F9C80(const X16&);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" void func_002F72F0(void*, s32, O*);
extern "C" s32 D_0099DD20[];
extern "C" void func_00988180(O* s) {
    u32 fr = (u32)s->u594->f110;
    if (fr < 4) {
        if (func_00984B00(s, &s->u1190, 180.0f)) {
            func_00984890(&s->u1050, func_00984C20(s->u1190, s->u520));
            s->u1050.y = 0.0f;
            func_00984890(&s->u1050, func_001F93C0(s->u1050));
            func_00278C80(s, &s->u1050, &s->uD70, 10.0f, 30.0f, 10.0f);
            func_00984890(&s->uD70, func_001F9C80(func_001F8A30(s->u530)));
        }
    }
    switch (s->u1248) {
    case 0:
        if ((f32)fr >= 4.0f) {
            s32 i = s->u1048;
            if (i != -1) {
                s32 k = D_0099DD20[i];
                if (k >= 0) func_002F72F0(&s->uDC0[k], 0, s);
            }
            s->f11A4 = s->fB00[s->u11F0];
            s->u1214 = 1;
            s->u1248++;
        }
        break;
    case 1:
        if ((f32)fr >= 7.0f) {
            s->f11A4 = 1.0f;
            s->u1214 = 0;
            s->u1248++;
        }
        break;
    }
    if (s->v28()) s->u11B0 = 1;
}
