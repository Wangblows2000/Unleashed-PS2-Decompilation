// Family template: if the handle at +0x28 is valid (not -1), call the 13th virtual function (vtable +0x38;
// vptr at +0x1C after 0x1C bytes of data) to drop it; then acquire a new handle of kind @N0@ from the shared
// static manager (function-local static D_0087C600 behind an inlined accessor, as in
// w4_release_handle_cached_static; destructor-chain node D_@A0@) with func_002AF780(mgr, kind, 0, 0, 0) and
// store it at +0x28. Statics written out with address-based names because the classes are unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_HANDLE_MANAGER2
#define DEF_W4_HANDLE_MANAGER2
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 kind, s32 a, s32 b, s32 c);
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
struct W4HandleUser {
    u8 unk0[0x1C];
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    u8 unk20[8];
    s32 unk28;
};
#endif
extern u8 D_@A0@[];
extern "C" void func_@SELF@(W4HandleUser* self) {
    if (self->unk28 != -1) {
        self->unk_v12();
    }
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_@A0@);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    self->unk28 = func_002AF780(D_00873234, @N0@, 0, 0, 0);
}
