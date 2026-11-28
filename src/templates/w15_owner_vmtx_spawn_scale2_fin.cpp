// Family template: o = func_00164070(); copies the matrix returned by o's virtual slot 24 (vptr at +0x1C),
// scales it by 2, func_@A6@(manager, 0, &m, 0, 1), then func_@A7@(o). Seed ENM_DAY 0x008ED600. Names UNKNOWN.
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
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual UnkMtx_@SELF@* v24();
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" void func_001FA490(UnkMtx_@SELF@* out, void* in);
extern "C" void func_001FA090(UnkMtx_@SELF@* m, f32 x, f32 y, f32 z);
extern "C" void func_@A6@(UnkMgr_@SELF@* g, s32 a, UnkMtx_@SELF@* m, s32 b, s32 c);
extern "C" void func_@A7@(void* o);
extern "C" void func_@SELF@() {
    W15Enemy_@SELF@* o = func_00164070();
    UnkMtx_@SELF@ m;
    func_001FA490(&m, o->v24());
    func_001FA090(&m, 2.0f, 2.0f, 2.0f);
    func_@A6@(w11_get_mgr_@SELF@(), 0, &m, 0, 1);
    func_@A7@(o);
}
