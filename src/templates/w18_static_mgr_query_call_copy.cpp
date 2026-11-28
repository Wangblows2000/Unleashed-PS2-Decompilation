// Family template: query the shared function-local static manager (pointer cache D_00873234, guard byte D_@A2@,
// static object D_@A0@, ctor func_002AF3C0, dtor func_002AF400 via node D_@A1@): func_002AF860(mgr, self->@N0@)
// & 0xFF; if false return 0; else call func_@A3@(a, copy of the 16-byte vtable object at self+@N1@ made by
// func_001F9D00) (result discarded) and return 1. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_STATIC_MGR_Q
#define DEF_W18_STATIC_MGR_Q
struct C_0086CAC8 {
    u32 unk0[3];
    virtual ~C_0086CAC8() {}
    virtual void unk_v1();
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF860(void* mgr, s32 h);
extern "C" C_0086CAC8 func_001F9D00(const C_0086CAC8&);
extern void* D_00873234;
#endif
extern "C" C_0086CAC8 func_@A3@(s32, const C_0086CAC8&);
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
struct O_@SELF@ { u8 u0[@N1@]; C_0086CAC8 uo; };
extern "C" s32 func_@SELF@(O_@SELF@* s, s32 a) {
    if (!D_00873234) {
        if (!D_@A2@) {
            func_002AF3C0(D_@A0@);
            __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
            D_@A2@ = 1;
        }
        D_00873234 = D_@A0@;
    }
    if (!(func_002AF860(D_00873234, *(s32*)((u8*)s + @N0@)) & 0xFF)) return 0;
    func_@A3@(a, func_001F9D00(s->uo));
    return 1;
}
