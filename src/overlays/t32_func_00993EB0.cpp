#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct G {
    s32 a; s32 b; u8 c;
    void Play(const CVector_PHOENIX& pos);
};
inline void G::Play(const CVector_PHOENIX& pos) {
    G* g = this;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, &pos, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
}
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(u32, s32, s32, f32);
};
class O : public B {
public:
    char p0[0x520 - 0x20]; CVector_PHOENIX u520; char p1[0x1104 - 0x530]; s32 u1104; s32 u1108;
};
struct Ev { u8 p0[0x10]; const char* name; };
extern "C" const char D_0099EF80[];
extern "C" const char D_0099EF90[];
extern "C" const char D_0099EFB0[];
extern "C" const char D_0099EFD0[];
extern "C" const char D_0099EFF0[];
extern "C" const char D_0099F010[];
extern "C" const char D_0099F028[];
extern "C" const char D_0099F040[];
extern "C" const char D_0099F050[];
extern "C" const char D_0099F070[];
extern "C" const char D_0099F088[];
extern G D_0099EC48[];
extern G D_0099EC54[];
extern G D_0099EC3C[];
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_00993EB0(O* s, Ev* e) {
    if (!func_00681890(e->name, D_0099EF80)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(0, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099EF90)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(1, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099EFB0)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(2, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099EFD0)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(3, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099EFF0)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(4, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099F010)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(5, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099F028)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(0x1B, 1, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099F040)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(0x17, 0, 0, 0.2f);
    } else if (!func_00681890(e->name, D_0099F050)) {
        D_0099EC48->Play(s->u520);
        D_0099EC54->Play(s->u520);
    } else if (!func_00681890(e->name, D_0099F070)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(0xA, 0, 0, 0.2f);
        D_0099EC3C->Play(s->u520);
    } else if (!func_00681890(e->name, D_0099F088)) {
        s->u1104 = 0; s->u1108 = 0; s->v26(9, 0, 0, 0.2f);
        D_0099EC3C->Play(s->u520);
    }
    return 1;
}
