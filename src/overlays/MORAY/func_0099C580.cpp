#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_001F94C0(void*);
struct CVector_MORAY { f32 x, y, z; CVector_MORAY() {} virtual ~CVector_MORAY() {} };
struct M { u8 b0; u8 p[3]; s32 w4; };
struct X { u8 p[0xC0]; u8 uC0[0x10]; };
extern M* D_00873264;
extern s8 D_00874360;
extern u8 D_009A6500[];
extern u8 D_009A68C0[];
extern "C" CVector_MORAY func_001F9D00(void*);
extern "C" s32 func_002C5000(s32, s32, s32, s32);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_0099C580(X* x, s32 a1, s32 flag, s32 id) {
    if (flag != 0) {
        if (id == -1) return -1;
        if (!D_00873264) {
            if (!D_00874360) {
                func_002C2510(D_009A6500);
                __register_global_object(D_009A6500, (void*)func_002C2570, D_009A68C0);
                D_00874360 = 1;
            }
            D_00873264 = (M*)D_009A6500;
        }
        M* m = D_00873264;
        if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, id, a1, -1);
        return -1;
    }
    CVector_MORAY t = func_001F9D00(x->uC0);
    return func_002C5D30(a1, &t, 0.0f, 0, 0);
}
