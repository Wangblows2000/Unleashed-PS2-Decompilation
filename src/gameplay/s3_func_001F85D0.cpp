#include "common.h"
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void func_001F85D0(V4* d, V4* s) {
    *d = V4(-s->x, -s->y, -s->z, s->w);
}
