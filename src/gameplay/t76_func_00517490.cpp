#include "common.h"
struct Q { f32 x, y, z, w; };
extern "C" void func_00516EF0(void* out, Q* q);
extern "C" void func_00517490(void* out, Q* a, Q* b, f32 t) {
    Q tmp;
    f32 s = 1.0f - t;
    if (a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w > 0.0f) {
        tmp.x = a->x * s + b->x * t;
        tmp.y = a->y * s + b->y * t;
        tmp.z = a->z * s + b->z * t;
        tmp.w = a->w * s + b->w * t;
    } else {
        tmp.x = a->x * s - b->x * t;
        tmp.y = a->y * s - b->y * t;
        tmp.z = a->z * s - b->z * t;
        tmp.w = a->w * s - b->w * t;
    }
    func_00516EF0(out, &tmp);
}
