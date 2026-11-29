#include "common.h"
struct Q { char pad[0x10]; f32 x, y, z, w; };
struct V { f32 x, y, z, w; };
struct S { char pad[0x3C]; f32 r; };
extern "C" void func_0020FEE0(S*, V*, Q*);
static inline f32 sq(f32 v) { return v * v; }
extern "C" f32 func_0020FDF0(S* self, Q* a, Q* b) {
    f32 t21 = 1.0f - (a->x * b->x + a->y * b->y + a->z * b->z);
    t21 *= self->r * self->r;
    f32 t20 = a->w - b->w;
    t20 *= t20;
    V p, q;
    func_0020FEE0(self, &p, a);
    func_0020FEE0(self, &q, b);
    f32 dx = p.x - q.x;
    f32 dy = p.y - q.y;
    f32 dz = p.z - q.z;
    return t20 + (0.1f * (dx * dx + dy * dy + dz * dz) + 10.0f * t21);
}
