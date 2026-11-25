// Family template (boss overlays): if this->word@N0@ is -1: build a matrix with func_@A7@(this, &m, 0), scale it by 10, and store func_@A6@(manager, @N1@, &m, this->word5C, 0) in the slot.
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
struct UnkMtx_@SELF@ { f32 m[16]; };
extern "C" void func_@A7@(void* s, UnkMtx_@SELF@* m, s32 a);
extern "C" void func_001FA090(UnkMtx_@SELF@* m, f32 x, f32 y, f32 z);
extern "C" s32 func_@A6@(UnkMgr_@SELF@* g, s32 id, UnkMtx_@SELF@* m, s32 a, s32 b);
extern "C" void func_@SELF@(u8* s) {
    if (*(s32*)(s + @N0@) == -1) {
        UnkMtx_@SELF@ m;
        func_@A7@(s, &m, 0);
        func_001FA090(&m, 10.0f, 10.0f, 10.0f);
        *(s32*)(s + @N0@) = func_@A6@(w11_get_mgr_@SELF@(), @N1@, &m, *(s32*)(s + 0x5C), 0);
    }
}
