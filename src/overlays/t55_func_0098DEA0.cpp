#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct M40 {
    u8 b[0x40];
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct G { s32 a; s32 b; u8 c; };
struct P { u8 p[0x18]; s32 u18; };
struct O {
    char p0[0xC8]; f32 fC8;
    char p0a[0x4D0 - 0xCC]; M40 u4D0;
    char p1[0x594 - 0x510]; void* u594;
    char p2[0xA9C - 0x598]; f32 fA9C;
    char p3[0x11F0 - 0xAA0]; s32 u11F0;
    char p4[0x1248 - 0x11F4]; s32 u1248; P* u124C;
};
extern "C" const M40 D_007C2DE0;
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" s32 func_0039CCB0(void*, s32, void*, void*);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_002AF780(void*, s32, void*, s32, s32);
struct H { void func_003CA780(f32); };
extern "C" H* func_001ED970(char*);
extern "C" char* D_00872F48;

extern G D_0099DED0[];
extern G D_0099DF78[];
extern G D_0099DEDC[];
extern G D_0099DEE8[];
extern G D_0099DDF4[];
extern G D_0099DE18[];
#define PLAY(g, pos) if (g != 0) { if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); }
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
extern "C" void func_0098DEA0(O* s, CVector_KEEPER* pos, f32 fr) {
    switch (s->u1248) {
    case 0:
        if (fr >= 0.0f) {
            { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DED0; PLAY(g, &t); }
            s->u1248++;
        }
        break;
    case 1:
        if (fr >= 46.0f) {
            { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DF78; PLAY(g, &t); }
            s->u1248++;
        }
        break;
    case 2:
        if (fr >= 54.0f) {
            { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DEDC; PLAY(g, &t); }
            s->u1248++;
        }
        break;
    case 3:
        if (fr >= 56.0f) {
            { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DEE8; PLAY(g, &t); }
            { G* g = D_0099DDF4; PLAY(g, pos); }
            { G* g = D_0099DE18; PLAY(g, pos); }
            M40 m(D_007C2DE0);
            s32 a = s->u124C->u18;
            if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m, &s->u4D0) == 0) {
                m = s->u4D0;
            }
            func_001FA090(&m, 2.0f, 2.0f, 2.0f);
            func_002AF780(mgr(), 3, &m, 0, 1);
            f32 v = s->fC8 - 50.0f;
            s->fC8 = v;
            s32 tab[3] = { 0, 1, 2 };
            f32 mx = 3.0f * s->fA9C;
            if (v >= mx) v = mx;
            else if (v <= 0.0f) v = 0.0f;
            s->u11F0 = tab[2 - (u32)(v / s->fA9C)];
            s->fC8 = v;
            f32 r = s->fC8 / (3.0f * s->fA9C);
            H* h = func_001ED970(D_00872F48);
            h->func_003CA780(r);
            s->u1248++;
        }
        break;
    }
}
