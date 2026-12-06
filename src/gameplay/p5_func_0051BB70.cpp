#include "common.h"
struct Q4 {
    f32 x, y, z, w;
    Q4() {}
    Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct Key { f32 t; Q4 q; };
extern "C" void func_00517580(Q4* out, Q4* a, Q4* b, f32 s);
extern "C" void func_0051BB70(Key* keys, u32 n, Q4* out, f32 t) {
    u32 lo = 0;
    s32 hi = n;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) >> 1;
        if (!(t < keys[mid].t)) lo = mid;
        else hi = mid;
    }
    Key* k = &keys[lo];
    if ((s32)lo >= (s32)(n - 1)) {
        out->x = k->q.x;
        out->y = k->q.y;
        out->z = k->q.z;
        out->w = k->q.w;
    } else {
        f32 s = t - k[0].t; s /= k[1].t - k[0].t;
        Q4 a(k[0].q);
        Q4 b(k[1].q);
        func_00517580(out, &a, &b, s);
    }
}
