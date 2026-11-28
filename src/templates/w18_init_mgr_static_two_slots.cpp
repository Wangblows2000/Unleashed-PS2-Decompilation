// Family template: init function: self->@N6@ = func_00164070() (manager singleton); acquire a handle through the
// shared function-local static manager (pointer cache D_00873234, guard byte D_@A2@, static object D_@A0@,
// constructor func_002AF3C0, destructor func_002AF400 registered via node D_@A1@) with
// func_002AF780(mgr, @N0@, m + @N1@, 0, 1) -> self->@N7@; then two slot initialisers
// func_@A3@(m, m + @N2@, @N5@, 0) and func_@A3@(m, m + @N3@, 0, 0); m->@N4@ = 0. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_INIT_MGR
#define DEF_W18_INIT_MGR
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" u8* func_00164070();
extern void* D_00873234;
#endif
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void func_@A3@(void*, void*, s32, s32);
extern "C" void func_@SELF@(u8* s) {
    *(u8**)(s + @N6@) = func_00164070();
    if (!D_00873234) {
        if (!D_@A2@) {
            func_002AF3C0(D_@A0@);
            __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
            D_@A2@ = 1;
        }
        D_00873234 = D_@A0@;
    }
    *(s32*)(s + @N7@) = func_002AF780(D_00873234, @N0@, *(u8**)(s + @N6@) + @N1@, 0, 1);
    func_@A3@(*(u8**)(s + @N6@), *(u8**)(s + @N6@) + @N2@, @N5@, 0);
    func_@A3@(*(u8**)(s + @N6@), *(u8**)(s + @N6@) + @N3@, 0, 0);
    *(s32*)(*(u8**)(s + @N6@) + @N4@) = 0;
}
