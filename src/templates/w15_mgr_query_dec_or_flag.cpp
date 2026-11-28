// Family template: if func_@A6@(manager, word at +@N0@) returns non-zero and the counter at +@N1@ is positive,
// decrement the counter; otherwise set bit 0 of the u16 flags at +@N2@. Manager singleton: pointer D_@A1@;
// function-local static D_@A3@ built by func_@A0@, dtor func_@A2@ registered with
// __register_global_object(obj, dtor, node D_@A5@), guard byte D_@A4@. Seed ENM_DAY 0x0091C0C0. Names UNKNOWN.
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
extern "C" s32 func_@A6@(UnkMgr_@SELF@* m, s32 id);
extern "C" void func_@SELF@(u8* s) {
    if (!func_@A6@(w11_get_mgr_@SELF@(), *(s32*)(s + @N0@)) || *(s32*)(s + @N1@) <= 0) {
        *(u16*)(s + @N2@) |= 1;
    } else {
        (*(s32*)(s + @N1@))--;
    }
}
