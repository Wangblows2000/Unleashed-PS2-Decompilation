#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x14]; s32 u14; };
struct G { s32 a; s32 b; u8 c; };
struct O {
    char p0[0x4D0]; u8 u4D0[0x50];
    char p0b[0x594 - 0x520]; void* u594;
    char p1[0xCC4 - 0x598]; s32 uCC4;
    char p2[0x1248 - 0xCC8]; s32 u1248; P* u124C;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, Q*, void*);
extern "C" void func_001FA490(Q*, const void*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern "C" void func_0024B630(void*, s32);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" const u8 D_007C2DE0[];
extern void* D_008730C4;
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DF90[];
extern G D_0099DEE8[];
extern G D_0099DF18[];
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_0098E3F0(O* s, f32 t) {
    if (t >= 7.0f) {
        if (s->u1248 == 0) {
            void* w = D_008730C4;
            Q q;
            func_001FA490(&q, D_007C2DE0);
            s32 id = s->u124C->u14;
            void* mm = s->u594;
            if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
                func_001FA490(&q, s->u4D0);
            }
            func_001FA090(&q, 2.0f, 2.0f, 2.0f);
            if (!D_00873234) {
                if (!D_008744BC) {
                    func_002AF3C0(D_0099F750);
                    __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
                    D_008744BC = 1;
                }
                D_00873234 = D_0099F750;
            }
            func_002AF780(D_00873234, 4, &q, 0, 1);
            func_0024B630(w, s->uCC4);
            { CVector_KEEPER v(D_007C2DD0); PLAY(D_0099DF90, &v) }
            { CVector_KEEPER v(D_007C2DD0); PLAY(D_0099DEE8, &v) }
            { CVector_KEEPER v(D_007C2DD0); PLAY(D_0099DF18, &v) }
            s->u1248++;
        }
    }
}
