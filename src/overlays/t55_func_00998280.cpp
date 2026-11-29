#include "common.h"
struct O {
    char p0[0x99C]; f32 f99C;
    char p1[0xCE0 - 0x9A0]; s32 uCE0; s32 uCE4;
    char p2[0x12E0 - 0xCE8]; s32 u12E0;
    void func_00993DB0(); void func_00993770(); void func_00994260(); void func_00995B30();
    void func_00996C90(); void func_00996CA0(); void func_00997B30(); void func_00997440();
    void func_00998240(); void func_009986F0(); void func_009997D0(); void func_00999E30();
    void func_0099A2A0(); void func_0099A7E0();
};
typedef void (O::*PM)();
struct T { PM a; PM b; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFC50(void*, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F7A8[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F7A8);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
extern "C" void func_00998280(O* s) {
    if (s->f99C >= 120.0f) {
        s32 id = s->u12E0;
        func_002AFC50(mgr(), id);
        T tab[12] = {
            { &O::func_00993DB0, &O::func_00993770 },
            { &O::func_00994260, &O::func_00993770 },
            { &O::func_00995B30, &O::func_00996C90 },
            { &O::func_00996CA0, &O::func_00993770 },
            { &O::func_00997B30, &O::func_00993770 },
            { &O::func_00997440, &O::func_00993770 },
            { &O::func_00998240, &O::func_00993770 },
            { &O::func_009986F0, &O::func_00993770 },
            { &O::func_009997D0, &O::func_00993770 },
            { &O::func_00999E30, &O::func_00993770 },
            { &O::func_0099A2A0, &O::func_00993770 },
            { &O::func_0099A7E0, &O::func_00993770 },
        };
        s32 i = s->uCE0;
        s->uCE4 = i;
        (s->*tab[i].b)();
        s->uCE0 = 11;
        s->f99C = 0.0f;
        (s->*tab[s->uCE0].a)();
    }
}
