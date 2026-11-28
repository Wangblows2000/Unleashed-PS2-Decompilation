// Family template: copy the matrix at self+@N1@ into a local (func_001FA490), acquire through the shared static
// manager (pointer cache D_00873234, guard D_@A2@, object D_@A0@, ctor func_002AF3C0, dtor func_002AF400 via node
// D_@A1@) func_002AF780(mgr, @N0@, &m, 0, 1); then make a by-value copy of the 16-byte vtable object C_@A3@ at
// self+@N1@ (func_001F9D00) and call func_002C5D30(0xA21AE, copy, 500.0f, 0, 0); set bit 0 of the u16 at self+4.
// Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_SPAWN_@A3@
#define DEF_W18_SPAWN_@A3@
struct C_@A3@ {
    u32 unk0[3];
    virtual ~C_@A3@() {}
    virtual void unk_v1();
};
extern "C" C_@A3@ func_001F9D00(const C_@A3@&);
extern "C" s32 func_002C5D30(s32, const C_@A3@&, f32, s32, s32);
#endif
#ifndef DEF_W18_SPAWN_COMMON
#define DEF_W18_SPAWN_COMMON
struct M_W18 { u8 b[0x40]; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_001FA490(M_W18*, void*);
extern void* D_00873234;
#endif
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
struct O_@SELF@ { u8 u0[4]; u16 u4; u8 p[@N1@ - 6]; C_@A3@ uo; };
extern "C" void func_@SELF@(O_@SELF@* s) {
    M_W18 m;
    func_001FA490(&m, &s->uo);
    if (!D_00873234) {
        if (!D_@A2@) {
            func_002AF3C0(D_@A0@);
            __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
            D_@A2@ = 1;
        }
        D_00873234 = D_@A0@;
    }
    func_002AF780(D_00873234, @N0@, &m, 0, 1);
    C_@A3@ tmp = func_001F9D00(s->uo);
    func_002C5D30(0xA21AE, tmp, 500.0f, 0, 0);
    s->u4 |= 1;
}
