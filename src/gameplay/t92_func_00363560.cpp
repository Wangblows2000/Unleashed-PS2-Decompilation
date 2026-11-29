#include "common.h"
struct V3 { f32 x, y, z; };
struct Box {
    char pad0[8];
    f32 px, py, pz;
    f32 r;
    f32 hx, hy, hz;
};
extern "C" void func_003636C0(Box* b, V3* out, V3* p);
extern "C" s32 func_00363560(Box* b, V3* p, f32* out) {
    f32 dx = b->px - p->x;
    f32 dy = b->py - p->y;
    f32 dz = b->pz - p->z;
    if (dx * dx + dy * dy + dz * dz > b->r) return 0;
    V3 l;
    func_003636C0(b, &l, p);
    f32 hx = b->hx;
    if (l.x < -hx || hx < l.x) return 0;
    if (l.y < -b->hy || b->hy < l.y) return 0;
    if (l.z < -b->hz || b->hz < l.z) return 0;
    f32 t = (l.x + hx) / (2.0f * hx);
    *out = t;
    if (t < 0.0f) *out = 0.0f;
    else if (t > 1.0f) *out = 1.0f;
    return 1;
}
