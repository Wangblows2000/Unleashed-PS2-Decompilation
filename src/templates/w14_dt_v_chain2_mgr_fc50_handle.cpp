// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr +0) : C_@A1@ (inline empty destructor) :
// CD_@A2@ (out of line, flags 0). C_@A0@ body: if the handle at +@N0@ is not -1, pass it to func_002AFC50(manager,
// handle) (shared static manager: function-local static D_@A7@ behind an inlined accessor, pointer cache
// D_00873234, guard byte D_@A6@, node D_@A8@) and set it to -1. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_002AFC50(void* mgr, s32 handle);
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
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ : C_@A1@ {
    u8 pad0[@N0@ - 4];
    s32 handle;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (handle != -1) {
        func_002AFC50(W14Mgr_@SELF@(), handle);
        handle = -1;
    }
}
