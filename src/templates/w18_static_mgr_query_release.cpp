// Family template: if the shared function-local static manager (pointer cache D_00873234, guard byte D_@A2@,
// static object D_@A0@, ctor func_002AF3C0, dtor func_002AF400 via node D_@A1@; accessor inlined twice) reports
// func_002AF860(mgr, self->@N0@) true, release it with func_002AFBD0(mgr, self->@N0@) and set it to -1. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_HANDLE_MGR
#define DEF_W18_HANDLE_MGR
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
extern void* D_00873234;
#endif
#ifndef DEF_W18_HANDLE_MGR_Q
#define DEF_W18_HANDLE_MGR_Q
extern "C" s32 func_002AF860(void* mgr, s32 handle);
#endif
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
struct O_@SELF@ { u8 u0[@N0@]; s32 uh; };
extern "C" void func_@SELF@(O_@SELF@* s) {
    if (!D_00873234) {
        if (!D_@A2@) {
            func_002AF3C0(D_@A0@);
            __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
            D_@A2@ = 1;
        }
        D_00873234 = D_@A0@;
    }
    if (func_002AF860(D_00873234, s->uh)) {
        if (!D_00873234) {
            if (!D_@A2@) {
                func_002AF3C0(D_@A0@);
                __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                D_@A2@ = 1;
            }
            D_00873234 = D_@A0@;
        }
        func_002AFBD0(D_00873234, s->uh);
        s->uh = -1;
    }
}
