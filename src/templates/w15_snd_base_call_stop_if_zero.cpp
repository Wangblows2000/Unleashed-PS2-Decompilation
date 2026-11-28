// Family template: func_@A7@(this, x) (base call); if x is 0 and the sound handle at +@N0@ is not -1, stops
// it through the sound-manager singleton (func_@A6@(impl, h, -1, -1)) and sets it to -1. Seed ENM_DAY 0x008E8860.
// Names TENTATIVE.
// Manager singleton (as w11_mgr_release_word): pointer D_@A1@, function-local static D_@A3@ built by func_@A0@,
// dtor func_@A2@ registered with __register_global_object(obj, dtor, node D_@A5@), guard byte D_@A4@.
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
extern "C" void func_@A6@(void* impl, s32 handle, s32 a, s32 b);
struct UnkMgr_@SELF@ {
    u8 enabled;
    u8 unk1[3];
    void* impl;
    void Stop(s32 h) {
        if (enabled) {
            if (impl) func_@A6@(impl, h, -1, -1);
        }
    }
};
extern "C" void func_@A7@(void* s, s32 x);
extern "C" void func_@SELF@(u8* s, s32 x) {
    func_@A7@(s, x);
    if (x) return;
    s32 h = *(s32*)(s + @N0@);
    if (h == -1) return;
    UnkMgr_@SELF@* m = w11_get_mgr_@SELF@();
    if (m) m->Stop(h);
    *(s32*)(s + @N0@) = -1;
}
