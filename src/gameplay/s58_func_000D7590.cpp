#include "common.h"
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_005189C0(int);
extern "C" f32 func_00518920(int);
extern "C" void func_000D7590(f32* v, int* o2, int* o1) {
    int a = (int)(10430.380859375f * func_0067B4B8(v[0], v[2]));
    if (o1) *o1 = a;
    if (o2) {
        f32 c;
        int b;
        if (!((a + 0x2000) & 0x4000)) {
            c = func_005189C0(a);
            b = (int)(10430.380859375f * func_0067B4B8(-v[1] * c, v[2]));
        } else {
            c = func_00518920(a);
            b = (int)(10430.380859375f * func_0067B4B8(-v[1] * c, v[0]));
        }
        if (c < 0.0f) b = (b + 0x8000) & 0xFFFF;
        *o2 = b;
    }
}
