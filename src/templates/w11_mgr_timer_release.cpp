// Family template (boss overlays): timer += dt; once it reaches the limit release the slot (func_@A6@, slot = -1) and set flag bit 0 of the u16 at +4; otherwise func_@A7@() and func_@A8@(this, this + 0x4D0).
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
struct UnkT_@SELF@ { u8 p0[4]; u16 unk4; u8 p1[0x4D0 - 6]; u8 unk4D0[0x5C4 - 0x4D0]; f32 unk5C4; f32 unk5C8; u8 p2[0x5E8 - 0x5CC]; s32 unk5E8; };
extern "C" void func_@A6@(UnkMgr_@SELF@* g, s32 id);
extern "C" void func_@A7@();
extern "C" void func_@A8@(UnkT_@SELF@* s, void* m);
extern "C" void func_@SELF@(UnkT_@SELF@* s, f32 dt) {
    s->unk5C4 += dt;
    if (s->unk5C4 >= s->unk5C8) {
        func_@A6@(w11_get_mgr_@SELF@(), s->unk5E8);
        s->unk5E8 = -1;
        s->unk4 |= 1;
    } else {
        func_@A7@();
        func_@A8@(s, s->unk4D0);
    }
}
