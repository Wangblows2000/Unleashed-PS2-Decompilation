#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_002AFBD0(void* mgr, s32);
extern "C" void func_000DBCD0(void*, s32, M*, void*);
extern "C" M* func_000D9360();
extern "C" CVector_KEEPER func_001F9D00(const M&);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void func_001F94D0(CVector_KEEPER*, f32);
extern "C" void func_001F9D70(M*, const CVector_KEEPER&);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
static inline void* Mgr() {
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
struct G { s32 a; s32 b; u8 c; };
struct E { s32 h; s32 on; };
struct O {
    u8 p0[0x4D0]; u8 u4D0[0x50];
    u8 p1[0x12A0 - 0x520]; E ent[10];
    u8 p2[0x12FC - 0x12F0]; void* u12FC;
};
extern "C" s32 D_0099DB40[];
extern G D_0099DDDC[];
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_00986EA0(O* s, s32 idx, s32 on) {
    s32 slot[4] = { 2, 3, 4, 5 };
    s32 flag[4] = { 1, 1, 1, 1 };
    s32 eff[4] = { 0xA7, 0xA8, 0xA9, 0xAA };
    if (on) {
        M q(D_007C2DE0);
        func_000DBCD0(s->u12FC, D_0099DB40[0], &q, s->u4D0);
        s32 e = eff[idx];
        if (e == 0xAA || e == 0xAA) {
            M q2(*func_000D9360());
            CVector_KEEPER d = func_00984C20(func_001F9D00(q), func_001F9D00(q2));
            if (e == 0xAA) {
                func_001F94D0(&d, 0.5f);
                CVector_KEEPER p = func_001F9D00(q);
                PLAY(D_0099DDDC, &p)
            } else {
                func_001F94D0(&d, 0.8f);
            }
            func_001F9D70(&q, func_00984C20(func_001F9D00(q), d));
        } else if (e == 0xA9) {
            CVector_KEEPER v = func_001F9D00(q);
            func_001FA490(&q, &D_007C2DE0);
            func_001F9D70(&q, v);
        }
        s32 h = func_002AF780(Mgr(), e, &q, 0, flag[idx] != 0);
        u32 k = slot[idx];
        if (k < 10) {
            s->ent[k].h = h;
            s->ent[k].on = 1;
        }
    } else {
        E* e0 = s->ent;
        E* p = &e0[slot[idx]];
        if (p->h >= 0) func_002AFBD0(Mgr(), p->h);
    }
}
