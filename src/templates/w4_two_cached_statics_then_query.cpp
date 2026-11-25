// Family template: two inlined accessors of function-local statics shared by all instances (objects
// D_00874C40 / D_00877120, constructed by func_000E1670 / func_000E4C90, registered with destructors
// func_000E16E0 / func_000E4CE0 through per-translation-unit destructor-chain nodes D_@A0@ / D_@A1@, guard
// bytes and pointer caches in small data) are each called with the small-data constant D_008709A8 (1.0f) (func_000E1A70, func_000E5140); then
// `return func_@A2@(this, D_008709A8) >= 2 ? 2 : 0;`. Guards, objects, nodes and caches are written out with
// address-based names because the classes are unknown. Same code; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_TWO_CACHED_STATICS
#define DEF_W4_TWO_CACHED_STATICS
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000E1670(void* obj);
extern "C" void func_000E16E0(void* obj, s32 flags);
extern "C" void func_000E1A70(void* obj, f32 v);
extern "C" void func_000E4C90(void* obj);
extern "C" void func_000E4CE0(void* obj, s32 flags);
extern "C" void func_000E5140(void* obj, f32 v);
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern f32 D_008709A8; /* 1.0f constant in small data */
#endif
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" s8 func_@A2@(void* self, f32 v);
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
        D_00872CD8 = D_00877120;
    }
    func_000E5140(D_00872CD8, D_008709A8);
    if (func_@A2@(self, D_008709A8) >= 2) {
        return 2;
    }
    return 0;
}
