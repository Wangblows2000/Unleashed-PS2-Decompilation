// Family template (boss overlays): func_@A7@(this, 1.0f); this->word@N1@ = func_@A6@(manager, @N0@, this + 0x4D0, 0, 1); this->word@N3@ = func_@A8@(this->word@N2@, 0x124AE, 3, this + 0x520).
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
extern "C" void func_@A7@(void* s, f32 v);
extern "C" s32 func_@A6@(UnkMgr_@SELF@* g, s32 id, void* m, s32 a, s32 b);
extern "C" s32 func_@A8@(void* o, s32 a, s32 b, void* c);
extern "C" void func_@SELF@(u8* s) {
    func_@A7@(s, 1.0f);
    *(s32*)(s + @N1@) = func_@A6@(w11_get_mgr_@SELF@(), @N0@, s + 0x4D0, 0, 1);
    *(s32*)(s + @N3@) = func_@A8@(*(void**)(s + @N2@), 0x124AE, 3, s + 0x520);
}
