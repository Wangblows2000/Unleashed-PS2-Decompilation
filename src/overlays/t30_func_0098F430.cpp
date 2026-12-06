#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern SndMgr* D_00873264;
extern s8 D_008744B8;
extern u8 D_0099F530[];
extern u8 D_0099F520[];
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
static inline SndMgr* SMgr() {
    if (!D_00873264) {
        if (!D_008744B8) {
            func_002C2510(D_0099F530);
            __register_global_object(D_0099F530, (void*)func_002C2570, D_0099F520);
            D_008744B8 = 1;
        }
        D_00873264 = (SndMgr*)D_0099F530;
    }
    return D_00873264;
}
static inline void Stop1(s32 a, s32 id) {
    SndMgr* m = SMgr();
    if (m && m->u0 && m->u4) func_002C5000(m->u4, a, id, -1);
}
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
struct F { u8 p[0x10C]; f32 f10C; };
struct O { u8 p0[0x994]; s32 u994; u8 p2[0x1248 - 0x998]; s32 u1248; u8 p3[0x12FC - 0x124C]; F* u12FC; };
extern "C" void func_00986EA0(O*, s32, s32);
extern G D_0099DDA0[];
extern G D_0099DF60[];
extern G D_0099DF30[];
extern G D_0099DEF4[];
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_0098F430(O* s, f32 t) {
    switch (s->u1248) {
    case 0:
        if (t >= 0.0f) {
            if (s->u994 >= 0) {
                s32 h = s->u994;
                G* g = D_0099DDA0;
                if (g != 0 && h >= 0) {
                    if (g->c) Stop1(h, g->a);
                    else Stop1(h, g->b);
                }
            }
            s->u1248++;
        }
        break;
    case 1:
        if (t >= 17.0f) {
            {
                CVector_KEEPER v(D_007C2DD0);
                PLAY(D_0099DF60, &v)
            }
            {
                CVector_KEEPER v(D_007C2DD0);
                PLAY(D_0099DF30, &v)
            }
            s->u1248++;
        }
        break;
    case 2:
        if (s->u12FC->f10C >= 18.0f) {
            func_00986EA0(s, 1, 0);
            func_00986EA0(s, 2, 1);
            func_00986EA0(s, 3, 1);
            {
                CVector_KEEPER v(D_007C2DD0);
                PLAY(D_0099DEF4, &v)
            }
            s->u1248++;
        }
        break;
    }
}
