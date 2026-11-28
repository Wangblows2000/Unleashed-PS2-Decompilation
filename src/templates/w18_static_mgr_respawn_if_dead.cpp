// Family template: build a local 64-byte matrix copy of D_@A3@ (func_001FA490), then if the shared static manager
// (pointer cache D_00873234, guard D_@A2@, object D_@A0@, ctor func_002AF3C0, dtor func_002AF400 via node
// D_@A1@; accessor inlined twice) says handle self->@N1@ is not alive (func_002AF860 & 0xFF == 0): scale the
// local by 2.5 (func_001FA090), combine with self+@N3@ (func_001F9D70), spawn func_002AF780(mgr, @N0@, &m, 0, 1)
// into self->@N1@ and clear self->@N2@. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_RESPAWN
#define DEF_W18_RESPAWN
struct Q_W18R { u8 b[0x40]; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF860(void* mgr, s32 handle);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_001FA490(Q_W18R*, void*);
extern "C" void func_001FA090(Q_W18R*, f32, f32, f32);
extern "C" void func_001F9D70(Q_W18R*, void*);
extern void* D_00873234;
#endif
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern u8 D_@A3@[];
extern "C" void func_@SELF@(u8* s) {
    Q_W18R q;
    func_001FA490(&q, D_@A3@);
    if (!D_00873234) {
        if (!D_@A2@) {
            func_002AF3C0(D_@A0@);
            __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
            D_@A2@ = 1;
        }
        D_00873234 = D_@A0@;
    }
    if (!(func_002AF860(D_00873234, *(s32*)(s + @N1@)) & 0xFF)) {
        func_001FA090(&q, 2.5f, 2.5f, 2.5f);
        func_001F9D70(&q, s + @N3@);
        if (!D_00873234) {
            if (!D_@A2@) {
                func_002AF3C0(D_@A0@);
                __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                D_@A2@ = 1;
            }
            D_00873234 = D_@A0@;
        }
        *(s32*)(s + @N1@) = func_002AF780(D_00873234, @N0@, &q, 0, 1);
        *(s32*)(s + @N2@) = 0;
    }
}
