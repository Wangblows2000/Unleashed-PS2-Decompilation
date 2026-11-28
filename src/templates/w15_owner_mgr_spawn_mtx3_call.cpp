// Family template: o = func_00164070() (owner); copies o's matrix at +@N0@, scales it by 3, func_@A6@(manager,
// 0, &m, 0, 1), then func_@A7@(o). Seed ENM_DAY 0x0093AC90. Names UNKNOWN.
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
struct UnkMtx_@SELF@ { f32 m[16]; };
extern "C" void* func_00164070();
extern "C" void func_001FA490(UnkMtx_@SELF@* out, void* in);
extern "C" void func_001FA090(UnkMtx_@SELF@* m, f32 x, f32 y, f32 z);
extern "C" void func_@A6@(UnkMgr_@SELF@* g, s32 a, UnkMtx_@SELF@* m, s32 b, s32 c);
extern "C" void func_@A7@(void* o);
extern "C" void func_@SELF@() {
    u8* o = (u8*)func_00164070();
    UnkMtx_@SELF@ m;
    func_001FA490(&m, o + @N0@);
    func_001FA090(&m, 3.0f, 3.0f, 3.0f);
    func_@A6@(w11_get_mgr_@SELF@(), 0, &m, 0, 1);
    func_@A7@(o);
}
