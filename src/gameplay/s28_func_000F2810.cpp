#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" f32 func_00516E00(f32 a);
extern f32 D_008700A0;
extern "C" void func_000F2810(V3* v, s32* p1, s32* p2) {
    if (p2) {
        *p2 = (s32)(D_008700A0 * func_0067B4B8(v->x, v->z));
    }
    if (p1) {
        f32 l = func_00516E00(v->x * v->x + v->z * v->z);
        *p1 = (s32)(D_008700A0 * func_0067B4B8(-v->y, l));
    }
    if (p2) {
        *p2 += 0x8000;
    }
    if (p1) {
        *p1 = -*p1;
    }
}
