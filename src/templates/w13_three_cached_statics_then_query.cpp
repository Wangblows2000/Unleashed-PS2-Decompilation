// Family template (extension of w4_two_cached_statics_then_query): three inlined accessors of function-local
// statics shared by all instances, each constructed once and registered with __register_global_object through
// per-translation-unit destructor-chain nodes D_@A0@ / D_@A1@ / D_@A2@: D_00874C40 (ctor func_000E1670, dtor
// func_000E16E0) gets func_000E1A70(obj, 1.0f); D_00877120 (ctor func_000E4C90, dtor func_000E4CE0) gets a virtual
// call through its vptr at +0x1C, slot 3, with 1.0f; D_00874500 (ctor func_000D0230, dtor func_000D02D0) has its
// word at +0x24 incremented. Then `return func_@A3@(this, 1.0f) >= 2 ? 2 : 0;` (s8 result). 1.0f is the small-data
// constant D_008709A8. Address-based names; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_THREE_CACHED_STATICS
#define DEF_W13_THREE_CACHED_STATICS
struct W13StaticVObj {
    u8 unk0[0x1C];
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3(f32 v);
};
struct W13StaticCounter {
    u8 unk0[0x24];
    s32 unk24;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000E1670(void* obj);
extern "C" void func_000E16E0(void* obj, s32 flags);
extern "C" void func_000E1A70(void* obj, f32 v);
extern "C" void func_000E4C90(void* obj);
extern "C" void func_000E4CE0(void* obj, s32 flags);
extern "C" void func_000D0230(void* obj);
extern "C" void func_000D02D0(void* obj, s32 flags);
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern W13StaticVObj* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern W13StaticCounter* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern f32 D_008709A8; /* 1.0f constant in small data */
#endif
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" s8 func_@A3@(void* self, f32 v);
extern "C" s32 func_@SELF@(void* self) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_@A0@);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    func_000E1A70(D_00872CC0, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            func_000E4C90(D_00877120);
            __register_global_object(D_00877120, (void*)func_000E4CE0, D_@A1@);
            D_00872C48 = 1;
        }
        D_00872CD8 = (W13StaticVObj*)D_00877120;
    }
    D_00872CD8->unk_v3(D_008709A8);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            __register_global_object(D_00874500, (void*)func_000D02D0, D_@A2@);
            D_00872C04 = 1;
        }
        D_00872C08 = (W13StaticCounter*)D_00874500;
    }
    D_00872C08->unk24++;
    if (func_@A3@(self, D_008709A8) >= 2) {
        return 2;
    }
    return 0;
}
