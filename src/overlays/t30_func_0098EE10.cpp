#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, M*, void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_001F9D70(M*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F9D00(const M&);
extern "C" void func_0024B630(void*, s32);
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
struct P { u8 u0[0xC]; s32 uC; };
struct W { u8 p[0xF0]; CVector_KEEPER vF0; };
struct O {
    u8 p0[0x4D0]; u8 u4D0[0x50];
    u8 p1[0x594 - 0x520]; void* u594;
    u8 p2[0xCC8 - 0x598]; s32 uCC8;
    u8 p3[0x1248 - 0xCCC]; s32 u1248; P* u124C;
};
extern void* D_008730C4;
extern W* D_00872F48;
extern G D_0099DF90[];
extern G D_0099DDD0[];
extern G D_0099DEE8[];
static inline void Spawn(O* s, M q2) {
    s32 id = s->u124C->uC;
    void* mm = s->u594;
    if (!(mm != 0 && func_0039CCB0(mm, id, &q2, s->u4D0))) {
        func_001FA490(&q2, s->u4D0);
    }
    func_001FA090(&q2, 2.0f, 2.0f, 2.0f);
    func_002AF780(Mgr(), 4, &q2, 0, 1);
}
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
static inline void PlayDF90() { CVector_KEEPER v(D_007C2DD0); PLAY(D_0099DF90, &v) }
static inline void PlayDEE8() { CVector_KEEPER v(D_007C2DD0); PLAY(D_0099DEE8, &v) }
extern "C" void func_0098EE10(O* s, f32 t) {
    M q(D_007C2DE0);
    switch (s->u1248) {
    case 0:
        if (t >= 3.0f) {
            func_0024B630(D_008730C4, s->uCC8);
            Spawn(s, D_007C2DE0);
            {
                s32 id = s->u124C->uC;
                void* mm = s->u594;
                if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
                    func_001FA490(&q, s->u4D0);
                }
            }
            CVector_KEEPER p = func_001F9D00(q);
            PlayDF90();
            PLAY(D_0099DDD0, &p)
            s->u1248++;
        }
        break;
    case 1:
        if (t >= 18.0f) {
            func_001FA090(&q, 0.2f, 0.2f, 0.2f);
            func_001F9D70(&q, D_00872F48->vF0);
            func_002AF780(Mgr(), 0x14C, &q, 0, 1);
            PlayDEE8();
            s->u1248++;
        }
        break;
    }
}
