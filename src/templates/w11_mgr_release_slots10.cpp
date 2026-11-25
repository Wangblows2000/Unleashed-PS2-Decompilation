// Family template (boss overlays): for each of 10 slots at this + @N0@ that is not negative: func_@A6@(manager, slot), slot = -1.
// Singleton: pointer D_@A1@; on first use a function-local static object D_@A3@ built by func_@A0@, destructor
// func_@A2@ registered with __register_global_object(obj, dtor, node D_@A5@), guard byte D_@A4@ (written out
// with address-based names as in w4_local_static_getter). Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct UnkMgr_@SELF@;
extern "C" UnkMgr_@SELF@* D_@A1@;
extern "C" void func_@A0@(void* self);
extern "C" void func_@A2@(void* self, s32 flags);
extern "C" u8 D_@A3@[];
extern "C" s8 D_@A4@;
extern "C" u8 D_@A5@[];
inline UnkMgr_@SELF@* w11_get_mgr_@SELF@() {
    if (!D_@A1@) {
        if (!D_@A4@) {
            func_@A0@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A2@, D_@A5@);
            D_@A4@ = 1;
        }
        D_@A1@ = (UnkMgr_@SELF@*)D_@A3@;
    }
    return D_@A1@;
}
extern "C" void func_@A6@(UnkMgr_@SELF@* g, s32 id);
struct UnkT_@SELF@ { u8 p0[@N0@]; s32 slot[10]; };
extern "C" void func_@SELF@(UnkT_@SELF@* s) {
    for (u32 i = 0; i < 10; i++) {
        s32* p = &s->slot[i];
        if (*p < 0) continue;
        func_@A6@(w11_get_mgr_@SELF@(), *p);
        *p = -1;
    }
}
