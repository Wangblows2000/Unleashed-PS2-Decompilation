#include "common.h"
extern "C" f32 sqrtf(f32);
struct P4V2_504100 {
    f32 x;
    f32 y;
};
extern "C" P4V2_504100 func_00504100(void* self, const f32& x, const f32& y, const f32& dead, const f32& max) {
    P4V2_504100 r;
    f32 len = sqrtf(x * x + y * y);
    if (len <= dead) {
        r.x = r.y = 0.0f;
    } else if (len >= max) {
        r.x = x / len;
        r.y = y / len;
    } else {
        f32 s = (len - dead) / (max - dead) / len;
        r.x = x * s;
        r.y = y * s;
    }
    return r;
}
