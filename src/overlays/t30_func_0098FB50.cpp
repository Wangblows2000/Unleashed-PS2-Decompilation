#include "common.h"
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
struct O {
    char p0[0x4D0]; u8 u4D0[0x50];
    u8 u520[0x10]; char p0b[0x594 - 0x530]; void* u594;
    char p2[0x1248 - 0x598]; s32 u1248; P* u124C;
    char p4[0x12E0 - 0x1250]; s32 u12E0; s32 u12E4;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, Q*, void*);
extern "C" f32 func_0039C0D0(void*);
extern "C" void func_001FA490(Q*, const void*);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DE9C[];
extern G D_0099DEA8[];
extern G D_0099DEB4[];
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
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_0098FB50(O* s, const void* pos, f32 t) {
    switch (s->u1248) {
    case 0:
        if (t >= 11.0f) {
            PLAY(D_0099DE9C, pos)
            s->u1248++;
        }
        break;
    case 1:
        if (t >= 19.0f) {
            PLAY(D_0099DE9C, pos)
            s->u1248++;
        }
        break;
    case 2:
        if (t >= 105.0f) {
            PLAY(D_0099DEA8, pos)
            s->u1248++;
        }
        break;
    case 3:
        if (t >= func_0039C0D0(s->u594) - 10.0f) {
            Q q;
            s32 id = s->u124C->u10;
            void* mm = s->u594;
            if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
                func_001FA490(&q, s->u4D0);
            }
            s->u12E0 = func_002AF780(Mgr(), 0xAC, &q, 0, 1);
            s->u12E4 = 0;
            PLAY(D_0099DEB4, s->u520)
            s->u1248++;
        }
        break;
    }
}
