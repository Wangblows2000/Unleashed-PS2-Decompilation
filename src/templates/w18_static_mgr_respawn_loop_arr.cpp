// Family template: for i < @N1@: if the shared static manager (pointer cache D_00873234, guard D_@A2@, object
// D_@A0@, ctor func_002AF3C0, dtor func_002AF400 via node D_@A1@; accessor inlined twice) says handle
// self->@N0@[i] is not alive (func_002AF860 false): fill a 64-byte local with func_@A4@(self, tbl[i], &q)
// (tbl = D_@A3@) and spawn func_002AF780(mgr, a, &q, 0, 0) into self->@N0@[i]. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_RESPAWN_L
#define DEF_W18_RESPAWN_L
struct Q_W18L { u8 b[0x40]; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF860(void* mgr, s32 handle);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern void* D_00873234;
#endif
struct O_@SELF@ { u8 u0[@N0@]; s32* arr; };
extern "C" void func_@A4@(void*, s32, Q_W18L*);
extern s32 D_@A3@[];
extern s8 D_@A2@;
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void func_@SELF@(O_@SELF@* s, s32 a) {
    for (u32 i = 0; i < @N1@; i++) {
        if (!D_00873234) {
            if (!D_@A2@) {
                func_002AF3C0(D_@A0@);
                __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                D_@A2@ = 1;
            }
            D_00873234 = D_@A0@;
        }
        if (!func_002AF860(D_00873234, s->arr[i])) {
            Q_W18L q;
            func_@A4@(s, D_@A3@[i], &q);
            if (!D_00873234) {
                if (!D_@A2@) {
                    func_002AF3C0(D_@A0@);
                    __register_global_object(D_@A0@, (void*)func_002AF400, D_@A1@);
                    D_@A2@ = 1;
                }
                D_00873234 = D_@A0@;
            }
            s->arr[i] = func_002AF780(D_00873234, a, &q, 0, 0);
        }
    }
}
