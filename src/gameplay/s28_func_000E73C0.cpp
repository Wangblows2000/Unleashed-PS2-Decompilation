#include "common.h"
struct E73 { s32 a; s32 b; f32 c; f32 d; };
extern E73 D_007545E0[];
extern "C" s32 func_000E7490(void* p);
extern "C" s32 func_000E7480(void* p);
extern char D_0087F7B0[];
extern "C" f32 func_000E73C0(s32 n) {
    s32 k = func_000E7490(D_0087F7B0);
    for (s32 i = 0; i < 6; i++) {
        if (D_007545E0[i].a == k && D_007545E0[i].b == n) {
            if (func_000E7480(D_0087F7B0) < n) return D_007545E0[i].c;
            return D_007545E0[i].d;
        }
    }
    return 150.0f;
}
