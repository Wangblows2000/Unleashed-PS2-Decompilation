#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern SndMgr* D_00873264;
extern s8 D_008744B8;
extern u8 D_0099F530[];
extern u8 D_0099F520[];
static inline SndMgr* Mgr() {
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
    SndMgr* m = Mgr();
    if (m && m->u0 && m->u4) func_002C5000(m->u4, a, id, -1);
}
struct G { s32 a; s32 b; u8 c; };
struct O { u8 p0[0x994]; s32 u994; u8 p1[0x1248 - 0x998]; s32 u1248; };
extern G D_0099DDA0[];
extern G D_0099DE6C[];
extern "C" void func_0098F1A0(O* s, const void* pos, f32 t) {
    switch (s->u1248) {
    case 0:
        if (t >= 5.0f) {
            G* g = D_0099DDA0;
            s32 r;
            if (g != 0) {
                if (g->c) r = func_002C5D30(g->a, pos, 500.0f, 0, 0);
                else r = func_002C5C30(g->b, 0, 0, 0);
            } else {
                r = -1;
            }
            s->u994 = r;
            s->u1248++;
        }
        break;
    case 1:
        if (t >= 62.0f) {
            if (s->u994 >= 0) {
                s32 h = s->u994;
                G* g = D_0099DDA0;
                if (g != 0 && h >= 0) {
                    if (g->c) Stop1(h, g->a);
                    else Stop1(h, g->b);
                }
                s->u994 = -1;
            }
            {
                G* g = D_0099DE6C;
                if (g != 0) {
                    if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0);
                    else func_002C5C30(g->b, 0, 0, 0);
                }
            }
            s->u1248++;
        }
        break;
    }
}
