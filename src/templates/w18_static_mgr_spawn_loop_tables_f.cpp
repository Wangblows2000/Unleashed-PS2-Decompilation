// Family template: like w18_static_mgr_spawn_loop_tables but the filler func_@A5@(mgr, &q, &tbl12[i],
// &tbl8[mgr->@N1@], f, mgr->@N5@) also takes the float argument of the function and a float field; after
// the loop self->@N6@ (u8) = 1. Spawns via func_002AF780(mgr, @N0@, &q, mgr, 0) (shared static manager: pointer
// cache D_00873234, guard D_@A2@, object D_@A0@, ctor func_002AF3C0, dtor func_002AF400 via node D_@A1@) into
// the handle array at self+@N4@. mgr = self->@N3@. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_SPAWN_LOOP
#define DEF_W18_SPAWN_LOOP
struct T12_W18 { s32 a; s32 b; s32 c; };
struct T8_W18 { s32 a; s32 b; };
struct Q_W18 { u8 b[0x40]; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, void*, s32);
extern void* D_00873234;
#endif
struct M_@SELF@ { u8 u0[@N1@]; s32 uA; };
struct M2_@SELF@ { u8 u0[@N5@]; f32 uF; };
extern "C" void func_@A5@(void*, Q_W18*, T12_W18*, T8_W18*, f32, f32);
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern T12_W18 D_@A3@[];
extern T8_W18 D_@A4@[];
extern "C" void func_@SELF@(u8* s, f32 f) {
    for (u32 i = 0; i < @N2@; i++) {
        Q_W18 q;
        func_@A5@(*(void**)(s + @N3@), &q, &D_@A3@[i], &D_@A4@[((M_@SELF@*)*(void**)(s + @N3@))->uA], f, ((M2_@SELF@*)*(void**)(s + @N3@))->uF);
        if (!D_00873234) {
            if (!D_@A2@) {
                func_002AF3C0(D_@A0@);
                __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                D_@A2@ = 1;
            }
            D_00873234 = D_@A0@;
        }
        *(s32*)(s + i * 4 + @N4@) = func_002AF780(D_00873234, @N0@, &q, *(void**)(s + @N3@), 0);
    }
    *(u8*)(s + @N6@) = 1;
}
