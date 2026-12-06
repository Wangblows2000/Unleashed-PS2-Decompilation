#include "common.h"

extern "C" f32 func_00516E00(f32);
extern "C" f32 func_00516E20(f32);
extern "C" void func_00529B70(void*, f32, f32);
extern "C" void func_00529BE0(void*, f32, f32);

struct V00529970 {
    f32 x, y, z;
};

extern "C" void func_00529970(void* s, const V00529970* v) {
    f32 xy2 = v->x * v->x + v->y * v->y;
    f32 len2 = xy2;
    len2 += v->z * v->z;
    f32 xy = func_00516E00(xy2);
    f32 inv = 1.0f / xy;
    func_00529BE0(s, v->y * inv, v->x * inv);
    f32 r = func_00516E20(len2);
    func_00529B70(s, -v->z * r, xy * r);
}
