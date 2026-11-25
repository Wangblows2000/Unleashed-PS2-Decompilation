// Family template (TENTATIVE): owner = func_00164070(state); m = CC_@A1@(owner + 0x4D0) (0x40-byte matrix, out-of-line
// constructor); func_001FA090(&m, 3.0f, 3.0f, 3.0f); func_@A0@(cached_static(), 0, &m, 0, 1);
// func_@A6@(owner, 0xC3EAE, 0, -1); owner->unkC34 = 0. cached_static() is the inlined accessor of
// w4_cached_static_getter (pointer cache D_@A2@, object D_@A3@ built by func_@A4@, guard D_@A5@,
// __register_global_object(obj, func_@A7@, D_@A8@)). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct CC_@A1@ {
    u32 unk0[16];
    CC_@A1@(void* src);
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_@A4@(void* obj);
extern "C" void func_@A7@(void* obj, s32 flags);
extern "C" u8* func_00164070(void* state);
extern "C" void func_001FA090(CC_@A1@* m, f32 x, f32 y, f32 z);
extern "C" u32 func_@A0@(void* mgr, s32 id, CC_@A1@* m, s32 a, s32 b);
extern "C" void func_@A6@(void* owner, s32 id, s32 a, s32 b);
extern void* D_@A2@;
extern u8 D_@A3@[];
extern s8 D_@A5@;
extern u8 D_@A8@[];
extern "C" void func_@SELF@(void* state) {
    u8* o = func_00164070(state);
    CC_@A1@ m(o + 0x4D0);
    func_001FA090(&m, 3.0f, 3.0f, 3.0f);
    if (!D_@A2@) {
        if (!D_@A5@) {
            func_@A4@(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_@A7@, D_@A8@);
            D_@A5@ = 1;
        }
        D_@A2@ = D_@A3@;
    }
    func_@A0@(D_@A2@, 0, &m, 0, 1);
    func_@A6@(o, 0xC3EAE, 0, -1);
    *(u32*)(o + 0xC34) = 0;
}
