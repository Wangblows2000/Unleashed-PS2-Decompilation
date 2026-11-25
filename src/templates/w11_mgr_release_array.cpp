// Family template (boss overlays): if the 0x13-entry handle array at this + @N0@ exists, func_@A6@(manager, handle) for each entry, then delete[] the array and clear the pointer.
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
extern "C" void func_@SELF@(u8* s) {
    if (*(s32**)(s + @N0@)) {
        for (u32 i = 0; i < 0x13; i++) func_@A6@(w11_get_mgr_@SELF@(), (*(s32**)(s + @N0@))[i]);
        delete[] *(s32**)(s + @N0@);
        *(s32**)(s + @N0@) = 0;
    }
}
