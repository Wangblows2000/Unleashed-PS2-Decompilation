#include "common.h"
struct A { char pad[0x10]; s32 a; f32* b; };
extern "C" void* func_0016C030();
extern "C" void* func_0018F280(void* p, s32 a);
extern "C" s32 func_00167510(void* p, s32* x, f32* y, s32 k);
extern "C" f32 func_00167660(s32 x);
extern f32 D_00872E48;
extern "C" void func_0017B3F0(void* self, A* a) {
    s32 x;
    f32 y;
    f32 r;
    void* p = func_0018F280(func_0016C030(), a->a);
    if (func_00167510(p, &x, &y, 0x6B)) {
        r = y * func_00167660(x);
    } else {
        r = D_00872E48;
    }
    *a->b = r;
}
