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
struct P { u8 u0[0x18]; s32 u18; };
struct G { s32 a; s32 b; u8 c; };
struct O {
    char pC[0xC8]; f32 fC8;
    char p0[0x4D0 - 0xCC]; u8 u4D0[0x50];
    char p0b[0x594 - 0x520]; void* u594;
    char p1[0xA9C - 0x598]; f32 fA9C;
    char p2[0x11F0 - 0xAA0]; s32 u11F0;
    char p3[0x1248 - 0x11F4]; s32 u1248; P* u124C;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, M*, void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern void* D_00872F48;
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DDF4[];
extern G D_0099DEF4[];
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
static inline void SetGauge(f32 r) { func_003CA780(func_001ED970(D_00872F48), r); }
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_0098E990(O* s, const void* pos, f32 t) {
    if (t >= 5.0f) {
        if (s->u1248 == 0) {
            PLAY(D_0099DDF4, pos)
            {
                CVector_KEEPER v(D_007C2DD0);
                PLAY(D_0099DEF4, &v)
            }
            {
                M q(D_007C2DE0);
                s32 id = s->u124C->u18;
                void* mm = s->u594;
                if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
                    func_001FA490(&q, s->u4D0);
                }
                func_001FA090(&q, 2.0f, 2.0f, 2.0f);
                func_002AF780(Mgr(), 3, &q, 0, 1);
            }
            f32 hp = s->fC8 - 50.0f;
            s->fC8 = hp;
            s32 tab[3] = { 0, 1, 2 };
            f32 mx = 3.0f * s->fA9C;
            if (hp >= mx) hp = mx;
            else if (hp <= 0.0f) hp = 0.0f;
            s->u11F0 = tab[2 - (u32)(hp / s->fA9C)];
            s->fC8 = hp;
            f32 r = s->fC8 / (3.0f * s->fA9C);
            void* h = func_001ED970(D_00872F48);
            func_003CA780(h, r);
            s->u1248++;
        }
    }
}
