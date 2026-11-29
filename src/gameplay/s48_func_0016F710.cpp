#include "common.h"
struct O { f32 b; s32 a; };
struct P { char pad[0x114]; void* q; };
extern "C" P* func_00164070();
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_00872E18;
extern "C" f32 func_0016F710(f32 x) {
    P* p = func_00164070();
    O o;
    f32 k;
    if (func_00167510(p->q, &o.a, &o.b, 0x40) != 0) {
        k = o.b * func_00167660(o.a);
    } else {
        k = D_00872E18;
    }
    if (x < k) {
        return 0.5f * x / k;
    }
    return (0.5f + 0.5f * x - k) / (1.0f - k);
}
