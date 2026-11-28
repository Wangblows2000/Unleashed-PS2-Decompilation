// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x1C) : CD_@A1@ (out of line,
// flags 0; data before its vptr). User body: if the object pointer at +@N1@ is set, set bit 0 of its u16 at +4;
// clear the pointer; if the handle at +@N2@ is not -1, release it through the shared static manager
// (function-local static D_@A7@ behind an inlined accessor: pointer cache D_00873234, guard byte D_@A6@, node
// D_@A8@) with func_002AFBD0(manager, handle) and set it to -1. Member at +@N0@ of class CD_000D2850 (out of line,
// flags -1). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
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
struct UnkObj_@SELF@ {
    u32 unk0;
    u16 flags;
};
#ifndef DEF_CD_000D2850
#define DEF_CD_000D2850
struct CD_000D2850 {
    u32 unk0;
    ~CD_000D2850();
};
#endif
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[0x1C];
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
#if @N0@ - 0x20 > 0
    u8 pad0[@N0@ - 0x20];
#endif
    CD_000D2850 m;
    u8 pad1[@N1@ - @N0@ - 4];
    UnkObj_@SELF@* obj;
    u8 pad2[@N2@ - @N1@ - 4];
    s32 handle;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (obj) {
        obj->flags |= 1;
    }
    obj = 0;
    if (handle != -1) {
        func_002AFBD0(W14Mgr_@SELF@(), handle);
        handle = -1;
    }
}
