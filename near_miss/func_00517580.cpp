// near miss: 12/80, rsqrt 1.0f numerator CSE'd; original reloads it (asm inline?), flags -O4,p
#include "common.h"
extern "C" f32 sqrtf(f32);
struct Quat_00517580 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};
inline f32 invsqrt_00517580(f32 x) {
    return __rsqrt((f32)1.0, x);
}
extern "C" void func_00517580(Quat_00517580* out, const Quat_00517580* a, const Quat_00517580* b, f32 t) {
    f32 dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    f32 sign = 1.0f;
    f32 w0 = 1.0f - t;
    f32 w1;
    if (dot < 0.0f) {
        dot = -dot;
        sign = -sign;
    }
    if (dot < 0.99999f) {
        f32 rs = invsqrt_00517580(1.0f + dot);
        f32 k = (2.0f - 2.828427f * rs) * t;
        f32 b0 = w0 * (1.0f - k);
        f32 c = t - k * w0;
        f32 r = invsqrt_00517580(c * c + b0 * b0 + dot * (2.0f * b0 * c));
        w0 = b0 * r;
        w1 = c * (r * sign);
    } else {
        w1 = t * sign;
    }
    out->x = a->x * w0 + b->x * w1;
    out->y = a->y * w0 + b->y * w1;
    out->z = a->z * w0 + b->z * w1;
    out->w = a->w * w0 + b->w * w1;
}
