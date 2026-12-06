#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void*, const void*);
struct Q { u8 b[0x40]; Q(const Q& o) { func_001FA490(this, &o); } };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
struct O { u8 u0[0x4D0]; u8 u4D0[0x50]; f32 u520; f32 u524; u8 p[0x594 - 0x528]; void* u594; u8 p2[0x1248 - 0x598]; s32 u1248; P* u124C; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, Q*, void*);
extern "C" CVector_KEEPER func_001F9D00(const CVector_KEEPER&);
extern "C" void func_001F9D70(Q*, const CVector_KEEPER&);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DE9C[];
extern "C" const Q D_007C2DE0;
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
extern "C" void func_0098EC80(O* s, f32 t) {
    Q q(D_007C2DE0);
    if (t >= 19.0f) {
        if (s->u1248 == 0) {
            s32 id = s->u124C->u10;
            void* mm = s->u594;
            if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
                func_001FA490(&q, s->u4D0);
            }
            CVector_KEEPER v = func_001F9D00(*(CVector_KEEPER*)&q);
            v.y = s->u524;
            func_001F9D70(&q, v);
            func_002AF780(mgr(), 0x14C, &q, 0, 1);
            G* g = D_0099DE9C;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, &v, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
            s->u1248++;
        }
    }
}
