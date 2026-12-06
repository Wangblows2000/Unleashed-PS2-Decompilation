#include "common.h"
struct Q {
    f32 x, y, z, w;
    Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct Key { f32 t; Q q; };
extern "C" void func_00517490(Q* out, const Q& a, const Q& b, f32 t);
extern "C" void func_0051B680(Key* keys, s32 n, Q* out, f32 t) {
    u32 lo = 0;
    u32 hi = n;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) >> 1;
        if (!(t < keys[mid].t)) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    Key* k = &keys[lo];
    if ((s32)lo >= n - 1) {
        *out = k->q;
    } else {
        f32 f = (t - k->t); f = f / (k[1].t - k->t);
        Q a(k->q);
        Q b(k[1].q);
        func_00517490(out, a, b, f);
    }
}
