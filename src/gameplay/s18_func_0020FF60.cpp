#include "common.h"
struct O { char p0[0x60]; f32 px, py, pz; char p1[0xD0-0x6C]; f32 tx, ty, tz, tw; f32 nx, ny, nz; };
struct V4 { f32 x, y, z, w; };
extern "C" void func_0020FF60(O* o, V4* a, V4* r) {
    f32 dx = a->x - o->px;
    f32 dy = a->y - o->py;
    f32 dz = a->z - o->pz;
    f32 nx = o->nx, ny = o->ny, nz = o->nz;
    f32 rx = ny * dz - nz * dy;
    f32 ry = nz * dx - nx * dz;
    f32 rz = nx * dy - ny * dx;
    r->x = rx;
    r->y = ry;
    r->z = rz;
    r->w = 0.0f;
    volatile V4* q = r;
    q->x += o->tx;
    q->y += o->ty;
    q->z += o->tz;
    q->w += o->tw;
}
