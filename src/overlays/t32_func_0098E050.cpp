#include "common.h"
struct M { u8 on; u8 p1[3]; void* p; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void*, s32, s32, s32);
struct Mgr;
extern "C" s32 func_002AF860(Mgr* mgr, s32);
extern "C" void func_002AFBD0(Mgr* mgr, s32);
struct Mgr {
    s32 IsAlive(s32 h) { return func_002AF860(this, h); }
    void Kill(s32 h) { func_002AFBD0(this, h); }
};
extern Mgr* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
extern M* D_00873264;
extern s8 D_008742D8;
extern u8 D_0099FEA0[];
extern u8 D_009A00D0[];
static inline Mgr* GetMgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0140);
            D_008742D4 = 1;
        }
        D_00873234 = (Mgr*)D_0099FE70;
    }
    return D_00873234;
}
static inline M* GetSnd() {
    if (!D_00873264) {
        if (!D_008742D8) {
            func_002C2510(D_0099FEA0);
            __register_global_object(D_0099FEA0, (void*)func_002C2570, D_009A00D0);
            D_008742D8 = 1;
        }
        D_00873264 = (M*)D_0099FEA0;
    }
    return D_00873264;
}
static inline void StopSnd(s32 h, s32 id) {
    M* m = GetSnd();
    if (m != 0 && m->on && m->p != 0) func_002C5000(m->p, h, id, -1);
}
struct G {
    s32 a; s32 b; u8 c;
    void Stop(s32 h);
};
inline void G::Stop(s32 h) {
    G* g = this;
    if (g != 0 && h >= 0) {
        if (g->c) StopSnd(h, g->a);
        else StopSnd(h, g->b);
    }
}
struct O { u8 p0[0xC54]; s32 uC54; u8 p1[0x10F4 - 0xC58]; s32 u10F4, u10F8, u10FC; };
extern G D_0099EB94[];
extern G D_0099EBA0[];
extern G D_0099EBAC[];
extern "C" void func_0098E050(O* s) {
    if (func_002AF860(GetMgr(), *(volatile s32*)&s->uC54)) {
        func_002AFBD0(GetMgr(), *(volatile s32*)&s->uC54);
        D_0099EB94->Stop(s->u10F4);
        D_0099EBA0->Stop(s->u10F8);
        D_0099EBAC->Stop(s->u10FC);
    }
}
