#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
struct E90 { u8 b[0x90]; };
struct X16 { f32 v[16]; };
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
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual s32 v24();
    virtual void v25(); virtual void v26(u32, s32, s32, f32); virtual void v27(); virtual s32 v28();
};
class O : public B {
public:
    char p0[0x4D0 - 0x20]; u8 u4D0[0x50];
    u8 u520[0x10]; u8 u530[0x10]; char p0b[0x594 - 0x540]; M* u594;
    char p1[0xCE4 - 0x598]; s32 uCE4; char p1a[0xD50 - 0xCE8]; u8 uD50[0x10]; f32 uD60; u8 pD64[0xDC0 - 0xD64]; E90 uDC0[1];
    char p1b[0x1048 - 0xE50]; s32 u1048; s32 p104C; u8 u1050[0x20]; u8 u1070[0x90]; s32 u1100;
    char p1c[0x11A0 - 0x1104]; u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p2[0x1248 - 0x11B0]; s32 u1248; P* u124C;
    char p3[0x1260 - 0x1250]; u8 u1260[0x10];
    char p4[0x12D8 - 0x1270]; s32 u12D8; s32 u12DC;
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
static inline s32 ready(O* s) { s32 b = s->u594->u128 != 0; return b; }
extern "C" void func_002F7670(void*, M*, s32, O*);
extern "C" void func_002F72F0(void*, s32, O*);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_00986C00(O*);
extern "C" s32 D_0099DD20[];
extern "C" void func_009897E0(O* s) {
    s->uD60 += 1.25f;
    if (s->uD60 > 25.0f) s->uD60 = 25.0f;
    func_002F7670(s->u1070, s->u594, s->v24(), s);
    if (s->u1100 || ready(s)) {
        if (s->uCE4 == 2) {
            s->uD60 = 25.0f;
            func_001F94D0(s->uD50, s->uD60);
        }
        setanim(s, 0x1A, 1, 1, 0.2f);
        func_002F72F0(s->u1070, 0, s);
        s32 i = s->u1048;
        if (i != -1) {
            s32 k = D_0099DD20[i];
            if (k >= 0) func_002F72F0(&s->uDC0[k], 1, s);
        }
        func_00986C00(s);
        s->u11AC = 2;
    }
}
