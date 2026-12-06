#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
extern "C" const CVector_KEEPER D_007C2DD0;
struct E8 { s32 a; s32 b; };
struct G { s32 a; s32 b; u8 c; };
extern "C" E8 D_0099DB54[];
extern "C" void func_0039C140(void*, s32);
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
    char p0[0x520 - 0x20]; CVector_KEEPER u520;
    char p0b[0x594 - 0x530]; void* u594;
    char p1[0xA44 - 0x598]; s32 uA44;
    char p2[0xCCC - 0xA48]; s32 uCCC;
    char p3[0x11A0 - 0xCD0]; u32 u11A0; s32 p11A4; s32 u11A8;
    char p4[0x1240 - 0x11AC]; s32 u1240; s32 p1244; s32 u1248;
    char p5[0x12FC - 0x124C]; void* u12FC;
    char p6[0x1440 - 0x1300]; void* u1440;
    char p7[0x15B8 - 0x1444]; s32 u15B8;
};
struct N { u8 p[0x10]; const char* name; };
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
#define PLAY(g, pos) if (g != 0) { if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); }
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" void func_000DBA30(void*, s32, s32, s32, f32);
extern "C" void func_0039C9E0(void*, s32, s32, s32, f32);
extern "C" void func_00986EA0(O*, s32, s32);
extern "C" void func_0024B630(s32, s32);
extern "C" s32 D_008730C4;
extern "C" const char D_0099E340[];
extern "C" const char D_0099E350[];
extern "C" const char D_0099E360[];
extern "C" const char D_0099E370[];
extern "C" const char D_0099E380[];
extern "C" const char D_0099E390[];
extern "C" const char D_0099E3A0[];
extern "C" const char D_0099E3B0[];
extern "C" const char D_0099E3C0[];
extern "C" const char D_0099E3D0[];
extern "C" const char D_0099E3E0[];
extern "C" const char D_0099E3F0[];
extern "C" const char D_0099E400[];
extern "C" const char D_0099E410[];
extern "C" const char D_0099E420[];
extern "C" const char D_0099E430[];
extern "C" const char D_0099E440[];
extern "C" const char D_0099E450[];
extern "C" const char D_0099E460[];
extern "C" const char D_0099E470[];
extern "C" const char D_0099E480[];
extern "C" const char D_0099E490[];
extern "C" const char D_0099E4A8[];
extern "C" const char D_0099E4B8[];
extern "C" const char D_0099E4D0[];
extern "C" const char D_0099E4E8[];
extern G D_0099DF84[];
extern G D_0099DE48[];
extern G D_0099DE0C[];
extern G D_0099DE60[];
extern G D_0099DE3C[];
extern "C" s32 func_009904C0(O* s, N* n) {
    s32 gv = D_008730C4;
    if (func_00681890(n->name, D_0099E340) == 0) {
        setanim(s, 0x24, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E350) == 0) {
        setanim(s, 0x25, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E360) == 0) {
        setanim(s, 0x26, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E370) == 0) {
        setanim(s, 0x27, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E380) == 0) {
        setanim(s, 0x28, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E390) == 0) {
        setanim(s, 0x29, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E3A0) == 0) {
        setanim(s, 0x2A, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E3B0) == 0) {
        setanim(s, 0x2B, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E3C0) == 0) {
        setanim(s, 0x2C, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E3D0) == 0) {
        setanim(s, 0x2D, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E3E0) == 0) {
        setanim(s, 0x2E, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E3F0) == 0) {
        setanim(s, 0x2F, 0, 1, 1.0f);
        s->uA44 = 1;
    } else if (func_00681890(n->name, D_0099E400) == 0) {
        setanim(s, 0x30, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E410) == 0) {
        if (s->u12FC) func_000DBA30(s->u12FC, 0, 0, 0, 1.0f);
        setanim(s, 0x31, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E420) == 0) {
        func_00986EA0(s, 0, 1);
    } else if (func_00681890(n->name, D_0099E430) == 0) {
        func_00986EA0(s, 0, 0);
        func_00986EA0(s, 1, 1);
        if (s->u12FC) func_000DBA30(s->u12FC, 1, 0, 0, 1.0f);
        setanim(s, 0x32, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E440) == 0) {
        func_00986EA0(s, 1, 0);
        if (s->u12FC) func_000DBA30(s->u12FC, 2, 0, 0, 1.0f);
        setanim(s, 0x33, 0, 1, 1.0f);
        s->uA44 = 0;
    } else if (func_00681890(n->name, D_0099E450) == 0) {
        if (s->u12FC) func_000DBA30(s->u12FC, 3, 0, 0, 1.0f);
        setanim(s, 0x34, 0, 1, 1.0f);
    } else if (func_00681890(n->name, D_0099E460) == 0) {
        func_00986EA0(s, 1, 0);
        func_00986EA0(s, 2, 1);
        func_00986EA0(s, 3, 1);
        { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DF84; PLAY(g, &t); }
        func_0024B630(gv, s->uCCC);
    } else if (func_00681890(n->name, D_0099E470) == 0) {
        { G* g = D_0099DE48; PLAY(g, &s->u520); }
        setanim(s, 5, 0, 0, 1.0f);
    } else if (func_00681890(n->name, D_0099E480) == 0) {
        { G* g = D_0099DE48; PLAY(g, &s->u520); }
        if (s->u1440) {
            s->u15B8 = 1;
            func_0039C9E0(s->u1440, 0, 0, 0, 1.0f);
        }
        setanim(s, 6, 0, 0, 0.2f);
    } else if (func_00681890(n->name, D_0099E490) == 0) {
        if (s->u1240 == 0) {
            G* g = D_0099DE0C; PLAY(g, &s->u520);
        } else {
            G* g = D_0099DE60; PLAY(g, &s->u520);
        }
        setanim(s, 0, 0, 0, 0.2f);
    } else if (func_00681890(n->name, D_0099E4A8) == 0) {
        setanim(s, 0x1C, 1, 0, 0.2f);
    } else if (func_00681890(n->name, D_0099E4B8) == 0) {
        if (s->u1240 == 0) {
            G* g = D_0099DE0C; PLAY(g, &s->u520);
        }
        setanim(s, 0x21, 0, 0, 0.2f);
    } else if (func_00681890(n->name, D_0099E4D0) == 0) {
        setanim(s, 0xD, 0, 0, 0.2f);
    } else if (func_00681890(n->name, D_0099E4E8) == 0) {
        setanim(s, 0x13, 0, 0, 0.2f);
        { G* g = D_0099DE3C; PLAY(g, &s->u520); }
    }
    return 1;
}
