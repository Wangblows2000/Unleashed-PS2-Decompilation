// Family template (boss overlays): lazily create a sound-manager-like singleton (pointer D_@A1@; on first use a
// function-local static object D_@A3@ built by func_@A0@, destructor func_@A2@ registered with
// __register_global_object(obj, dtor, node D_@A5@), guard byte D_@A4@), then if it is enabled (byte +0) and
// has a handle at +8, call func_@A6@(handle, 5, id) and return 0; otherwise return -1. The guard/object/node are
// written out with address-based names as in w4_local_static_getter. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct UnkSnd_@SELF@ {
    u8 unk0;
    u8 p1[3];
    void* unk4;
    void* unk8;
};
extern "C" UnkSnd_@SELF@* D_@A1@;
extern "C" void func_@A0@(void* self);
extern "C" void func_@A2@(void* self, s32 flags);
extern "C" u8 D_@A3@[];
extern "C" s8 D_@A4@;
extern "C" u8 D_@A5@[];
extern "C" void func_@A6@(void* h, s32 a, s32 id);
inline UnkSnd_@SELF@* w11_get_snd_@SELF@() {
    if (!D_@A1@) {
        if (!D_@A4@) {
            func_@A0@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A2@, D_@A5@);
            D_@A4@ = 1;
        }
        D_@A1@ = (UnkSnd_@SELF@*)D_@A3@;
    }
    return D_@A1@;
}
extern "C" s32 func_@SELF@(void* s, s32 id) {
    UnkSnd_@SELF@* p = w11_get_snd_@SELF@();
    if (p && p->unk0 && p->unk8) {
        func_@A6@(p->unk8, 5, id);
        return 0;
    }
    return -1;
}
