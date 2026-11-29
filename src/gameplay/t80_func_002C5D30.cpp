#include "common.h"
struct M2C5D30 { u8 x0; char pad[3]; void* x4; };
extern "C" {
extern M2C5D30* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00885A70[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002C4CE0(void* m, void* p0, s32 a, void* p2, f32 f, s32 b, s32 c, void* p1, s32 d, void* p3);
}
inline M2C5D30* GetMgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00885A70);
            D_00872C2C = 1;
        }
        D_00873264 = (M2C5D30*)D_00874A00;
    }
    return D_00873264;
}
extern "C" s32 func_002C5D30(void* p0, void* p1, void* p2, void* p3, f32 f) {
    if (!p0) return -1;
    M2C5D30* m = GetMgr();
    if (m && m->x0 && m->x4) {
        return func_002C4CE0(m->x4, p0, -1, p2, f, 100, 0, p1, 0, p3);
    }
    return -1;
}
