// Family template: o = func_00164070(this); m = copy of o's matrix at +@N0@ transformed by func_001FA0B0(&m,
// D_@A7@); func_@A6@(manager, @N1@, &m, 0, 1); o's virtual slot 26 (vptr +0x1C) with (0.2f, @N2@, 0, 0), then slot 30;
// o->word@N3@ = 0; func_@A8@(o, 1); func_@A9@(o, 0); this->word@N4@ = 0; owner->word@N5@ = 1.
// Seed ENM_DAY 0x008FCBE0 (variant of w15_owner_spawn_vcall26_reset). Names UNKNOWN.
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
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(f32 t, s32 a, s32 b, s32 c);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
};
extern "C" W15Enemy_@SELF@* func_00164070(void* self);
extern "C" void func_001FA490(UnkMtx_@SELF@* out, void* in);
extern "C" void func_001FA0B0(UnkMtx_@SELF@* m, void* v);
extern "C" u8 D_@A7@[];
extern "C" s32 func_@A6@(UnkMgr_@SELF@* g, s32 a, UnkMtx_@SELF@* m, s32 b, s32 c);
extern "C" void func_@A8@(W15Enemy_@SELF@* o, s32 a);
extern "C" void func_@A9@(W15Enemy_@SELF@* o, s32 a);
extern "C" void func_@SELF@(u8* s) {
    W15Enemy_@SELF@* o = func_00164070(s);
    UnkMtx_@SELF@ m;
    func_001FA490(&m, (u8*)o + @N0@);
    func_001FA0B0(&m, D_@A7@);
    func_@A6@(w11_get_mgr_@SELF@(), @N1@, &m, 0, 1);
    o->v26(0.2f, @N2@, 0, 0);
    o->v30();
    *(s32*)((u8*)o + @N3@) = 0;
    func_@A8@(o, 1);
    func_@A9@(o, 0);
    *(s32*)(s + @N4@) = 0;
    W15Enemy_@SELF@* o2 = func_00164070(s);
    *(s32*)((u8*)o2 + @N5@) = 1;
}
