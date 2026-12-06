#include "common.h"
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void func_0059AC00(void* o, f32 v);
extern "C" void func_0024A670(void* unused, u8* o, f32* v) {
    V4* a = (V4*)(o + 0x20);
    f32 m = -1.0f; f32 z = a->z; f32 w = a->w; *a = V4(a->x, v[1] * m, z, w);
    V4* b = (V4*)(o + 0x30);
    f32 m2 = 4.0f; f32 z2 = b->z; f32 w2 = b->w; *b = V4(b->x, v[1] * m2, z2, w2);
    func_0059AC00(o, 5.0f * v[2]);
}
