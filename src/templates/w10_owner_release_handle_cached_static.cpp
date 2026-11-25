// Family template: overlay variant of w4_release_handle_cached_static: the handle lives at +@N0@ of the owner object
// returned by func_@A0@(); the manager is a function-local static of this overlay (object D_@A2@, guard byte D_@A1@,
// destructor-chain node D_@A3@) behind the shared pointer cache D_00873234; constructor func_002AF3C0, destructor
// func_002AF400, release func_002AFBD0(manager, handle); then the handle is set to -1. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_HANDLE_MANAGER
#define DEF_W10_HANDLE_MANAGER
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
extern void* D_00873234;
#endif
extern s8 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" u8* func_@A0@();
extern "C" void func_@SELF@() {
    u8* e = func_@A0@();
    if (*(s32*)(e + @N0@) != -1) {
        if (!D_00873234) {
            if (!D_@A1@) {
                func_002AF3C0(D_@A2@);
                __register_global_object(D_@A2@, (void*)func_002AF400, D_@A3@);
                D_@A1@ = 1;
            }
            D_00873234 = D_@A2@;
        }
        func_002AFBD0(D_00873234, *(s32*)(e + @N0@));
        *(s32*)(e + @N0@) = -1;
    }
}
