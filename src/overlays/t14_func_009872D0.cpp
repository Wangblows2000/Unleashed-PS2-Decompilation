#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
struct E8 { s32 a; s32 b; };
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
    char p0[0x4D0 - 0x20]; u8 u4D0[0x50];
    char p0b[0x594 - 0x520]; void* u594;
    char p1[0xD80 - 0x598]; u8 uD80[0x10];
    char p1b[0x11A0 - 0xD90]; u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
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
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, Q*, void*);
extern "C" void func_001FA490(Q*, void*);
extern "C" CVector_KEEPER func_001F9D00(const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, void*);
extern "C" void Vec3_Normalize(CVector_KEEPER*);
extern "C" CVector_KEEPER func_00985F60(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void func_001F9D70(Q*, const CVector_KEEPER&);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DE78[];
extern "C" void func_009872D0(O* s) {
    if (s->v28()) {
        setanim(s, 0x1F, 0, 1, 1.0f);
        s->u11AC = 2;
        Q q;
        s32 id = s->u124C->u10;
        void* mm = s->u594;
        if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
            func_001FA490(&q, s->u4D0);
        }
        func_00984890(s->uD80, func_001F9D00(*(CVector_KEEPER*)&q));
        CVector_KEEPER t60 = func_001F9D00(*(CVector_KEEPER*)&q);
        CVector_KEEPER t50 = func_00984C20(t60, s->u1260);
        Vec3_Normalize(&t50);
        func_001F9D70(&q, func_00985F60(t60, t50));
        if (!D_00873234) {
            if (!D_008744BC) {
                func_002AF3C0(D_0099F750);
                __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
                D_008744BC = 1;
            }
            D_00873234 = D_0099F750;
        }
        s->u12D8 = func_002AF780(D_00873234, 0xA5, &q, 0, 1);
        s->u12DC = 1;
        G* g = D_0099DE78;
        if (g != 0) {
            if (g->c) func_002C5D30(g->a, s->uD80, 500.0f, 0, 0);
            else func_002C5C30(g->b, 0, 0, 0);
        }
    }
}
