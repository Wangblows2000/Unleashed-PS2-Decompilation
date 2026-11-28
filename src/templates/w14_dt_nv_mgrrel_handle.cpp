// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the handle at +@N0@ is not -1,
// release it through the shared static manager (function-local static D_@A7@ behind an inlined accessor: pointer
// cache D_00873234, guard byte D_@A6@, destructor-chain node D_@A8@) with func_002AFBD0(manager, handle) and set
// it to -1. Deleting path calls operator delete. Class name is a placeholder.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_W14_HANDLE_MANAGER
#define DEF_W14_HANDLE_MANAGER
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
#endif
extern void* D_00873234;
extern s8 D_@A6@;
extern u8 D_@A7@[];
extern u8 D_@A8@[];
static inline void* W14Mgr_@SELF@() {
    if (!D_00873234) {
        if (!D_@A6@) {
            func_002AF3C0(D_@A7@);
            __register_global_object(D_@A7@, (void*)func_002AF400, D_@A8@);
            D_@A6@ = 1;
        }
        D_00873234 = D_@A7@;
    }
    return D_00873234;
}
struct CD_@SELF@ {
    u8 unk0[@N0@];
    s32 handle;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (handle != -1) {
        func_002AFBD0(W14Mgr_@SELF@(), handle);
        handle = -1;
    }
}
