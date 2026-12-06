#include "common.h"
struct Key4 { f32 k; f32 x; f32 y; f32 z; };
struct Vec3 { f32 x; f32 y; f32 z; };
extern "C" void func_0051A560(Key4* t, u32 n, Vec3* out, f32 x) {
    u32 lo = 0;
    while (n - lo > 1) {
        u32 mid = (lo + n) >> 1;
        if (!(x < t[mid].k)) {
            lo = mid;
        } else {
            n = mid;
        }
    }
    Key4* p = &t[lo];
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}
