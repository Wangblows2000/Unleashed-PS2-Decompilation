#include "common.h"
extern "C" void* func_00170A40();
extern "C" s32 func_001856C0(void*, s32);
extern "C" s32 func_0018FD90(void*);
extern "C" f32 func_0018BE50(void*);
extern f32 D_00870B30, D_00870B20, D_00870B1C, D_00870B28, D_00870B24, D_00870B38, D_00870B34;
extern "C" f32 func_001746C0(f32 t) {
    void* p = func_00170A40();
    if (func_001856C0(p, 0x14) != 0) {
        t = D_00870B30;
    } else if (t <= D_00870B20) {
        t = D_00870B1C;
    } else if (t < D_00870B28) {
        f32 slope = (D_00870B24 - D_00870B1C) / (D_00870B28 - D_00870B20);
        t = D_00870B1C + (slope * t - D_00870B20 * slope);
    } else {
        t = D_00870B24;
    }
    if (func_0018FD90(p) != 0) {
        if (func_001856C0(p, 0x14) != 0) {
            { f32 w = func_0018BE50(p); return t + w * (D_00870B38 - t); }
        } else {
            { f32 w = func_0018BE50(p); return t + w * (D_00870B34 - t); }
        }
    }
    return t;
}
