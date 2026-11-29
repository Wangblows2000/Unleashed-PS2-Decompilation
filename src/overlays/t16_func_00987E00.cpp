#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern SndMgr* D_00873264;
extern s8 D_008742D8;
extern u8 D_0099FEA0[];
extern u8 D_009A00D0[];
static inline SndMgr* T16Mgr3() {
    if (!D_00873264) {
        if (!D_008742D8) {
            func_002C2510(D_0099FEA0);
            __register_global_object(D_0099FEA0, (void*)func_002C2570, D_009A00D0);
            D_008742D8 = 1;
        }
        D_00873264 = (SndMgr*)D_0099FEA0;
    }
    return D_00873264;
}
static inline void T16Snd(s32 a, s32 id) {
    SndMgr* m = T16Mgr3();
    if (m && m->u0 && m->u4) func_002C5000(m->u4, a, id, -1);
}
struct Snd { s32 id3d; s32 id2d; u8 is3d; };
extern Snd D_0099EB10[];
extern Snd D_0099EC90[];
extern "C" void func_00987E00(void* s, s32 a, s32 idx, s32 kind) {
    Snd* p;
    if (kind == 0) {
        p = &D_0099EB10[idx];
    } else if (kind == 1) {
        p = &D_0099EC90[idx];
    } else {
        p = 0;
    }
    if (p && a >= 0) {
        if (p->is3d) {
            T16Snd(a, p->id3d);
        } else {
            T16Snd(a, p->id2d);
        }
    }
}
