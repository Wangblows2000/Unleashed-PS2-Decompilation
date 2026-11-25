// Family template (boss overlays): unless func_@A6@(manager, this->unk60) is nonzero, clear +0x6A8/+0x6AC of the owner at +0x5C and call func_@A7@(owner, 0, owner->unk704, 0).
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
struct UnkOwner_@SELF@ { u8 p0[0x6A8]; s32 unk6A8; s32 unk6AC; u8 p1[0x704 - 0x6B0]; s32 unk704; };
struct UnkT_@SELF@ { u8 p0[0x5C]; UnkOwner_@SELF@* unk5C; s32 unk60; };
extern "C" s32 func_@A6@(UnkMgr_@SELF@* m, s32 id);
extern "C" void func_@A7@(UnkOwner_@SELF@* o, s32 a, s32 b, s32 c);
extern "C" void func_@SELF@(UnkT_@SELF@* s) {
    if (func_@A6@(w11_get_mgr_@SELF@(), s->unk60)) return;
    UnkOwner_@SELF@* o = s->unk5C;
    o->unk6A8 = 0;
    o->unk6AC = 0;
    func_@A7@(o, 0, o->unk704, 0);
}
