// Family template: if the handle at this+@N0@ is not -1, release it through the shared static manager
// (function-local static D_0087C600 behind an inlined accessor: pointer cache D_00873234 and guard byte
// D_00872CEC in small data, constructor func_002AF3C0, destructor func_002AF400 registered through the
// per-translation-unit destructor-chain node D_@A0@) with func_002AFBD0(manager, handle), then set the
// handle to -1. Statics written out with address-based names because the class is unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_HANDLE_MANAGER
#define DEF_W4_HANDLE_MANAGER
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
#endif
extern u8 D_@A0@[];
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) != -1) {
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(D_0087C600);
                __register_global_object(D_0087C600, (void*)func_002AF400, D_@A0@);
                D_00872CEC = 1;
            }
            D_00873234 = D_0087C600;
        }
        func_002AFBD0(D_00873234, *(s32*)(self + @N0@));
        *(s32*)(self + @N0@) = -1;
    }
}
