#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
struct M { u8 p[0x128]; s32 u128; };
struct E8 { s32 a; s32 b; };
extern "C" E8 D_0099DB54[];
extern "C" void func_0039C140(M*, s32);
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(u32, s32, s32, f32); virtual void v27(); virtual s32 v28();
};
class O : public B {
public:
    char p0[0x4D0 - 0x20]; u8 u4D0[0x50];
    char p0b[0x594 - 0x520]; M* u594;
    char p1[0xD80 - 0x598]; u8 uD80[0x10];
    char p1b[0x11A0 - 0xD90]; u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p2[0x1248 - 0x11B0]; s32 u1248; P* u124C;
    char p3[0x1260 - 0x1250]; u8 u1260[0x10];
    char p4[0x12D8 - 0x1270]; s32 u12D8; s32 u12DC; char p5[0x12F4 - 0x12E0]; s32 u12F4;
};
static inline void setanim(O* s, u32 a, s32 b, s32 c, f32 f) {
    if (a < 0x35) {
        s->u1248 = 0;
        s->u11A0 = a;
        s->u11A8 = c;
        if (s->u11A8) func_0039C140(s->u594, D_0099DB54[a].a);
        else func_0039C140(s->u594, 0);
        s->v26(a, b, 0, f);
    }
}
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern G D_0099DE84[];
extern "C" void func_009878C0(O* s) {
    s->u12F4++;
    if ((f32)s->u12F4 > 43.0f) {
        s32 b = s->u594->u128 != 0;
        if (b) {
            setanim(s, 0x1E, 0, 1, 1.0f);
            G* g = D_0099DE84;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, s->uD80, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
            s->u11AC = 4;
        }
    }
}
