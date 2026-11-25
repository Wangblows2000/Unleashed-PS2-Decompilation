// Family template (boss overlays): fill a 0x40-byte matrix with func_@A7@(this, @N0@, &m), then this->word@N2@ = func_@A6@(manager, @N1@, &m, 0, 0).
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
extern "C" void func_@A7@(void* s, s32 bone, UnkMtx_@SELF@* m);
extern "C" s32 func_@A6@(UnkMgr_@SELF@* g, s32 id, UnkMtx_@SELF@* m, s32 a, s32 b);
extern "C" void func_@SELF@(u8* s) {
    UnkMtx_@SELF@ m;
    func_@A7@(s, @N0@, &m);
    *(s32*)(s + @N2@) = func_@A6@(w11_get_mgr_@SELF@(), @N1@, &m, 0, 0);
}
