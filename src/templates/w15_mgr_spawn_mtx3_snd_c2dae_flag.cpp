// Family template: copies the matrix at +@N0@, scales it by 3, func_@A6@(manager, 0, &m, 0, 1); plays sound
// 0xC2DAE at the matrix position (func_001F9D00 returns a C_@A8@ vector by value) through
// func_@A7@(id, pos, 0, 0, 500.0f); sets bit 0 of the u16 flags at +@N1@. Seed ENM_DAY 0x0091B730. Names UNKNOWN.
// Manager singleton (as w11_mgr_release_word): pointer D_@A1@, function-local static D_@A3@ built by func_@A0@,
// dtor func_@A2@ registered with __register_global_object(obj, dtor, node D_@A5@), guard byte D_@A4@.
// C_@A8@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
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
#ifndef DEF_C_@A8@
#define DEF_C_@A8@
struct C_@A8@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A8@(const C_@A8@& o);
    virtual ~C_@A8@() {}
};
#endif
struct UnkMtx_@SELF@ { f32 m[16]; };
extern "C" void func_001FA490(UnkMtx_@SELF@* out, void* in);
extern "C" void func_001FA090(UnkMtx_@SELF@* m, f32 x, f32 y, f32 z);
extern "C" void func_@A6@(UnkMgr_@SELF@* g, s32 a, UnkMtx_@SELF@* m, s32 b, s32 c);
extern "C" C_@A8@ func_001F9D00(void* m);
extern "C" void func_@A7@(s32 id, const C_@A8@& pos, s32 a, s32 b, f32 r);
extern "C" void func_@SELF@(u8* s) {
    UnkMtx_@SELF@ m;
    func_001FA490(&m, s + @N0@);
    func_001FA090(&m, 3.0f, 3.0f, 3.0f);
    func_@A6@(w11_get_mgr_@SELF@(), 0, &m, 0, 1);
    func_@A7@(0xC2DAE, func_001F9D00(s + @N0@), 0, 0, 500.0f);
    *(u16*)(s + @N1@) |= 1;
}
