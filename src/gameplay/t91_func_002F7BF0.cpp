#include "common.h"
struct V3 { f32 x, y, z; };
struct V4 { f32 x, y, z, w; };
struct O { char pad[0x10]; f32 f10; char pad2[0xC]; V4 p0; V4 p1; };
struct Self { char pad[8]; s32 f8; f32 fC; f32 f10; f32 f14; s32 f18; char pad2[0xC]; O* f28; };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED2F0(const V3& a, const V3& b);
extern "C" void Vec3_Normalize(C_0084A2C0* v);
extern "C" void func_0059AC00(O* o, f32 t);
extern "C" void func_002F7BF0(Self* s, const V3& a, const V3& b) {
    C_0084A2C0 n = func_000ED2F0(a, b);
    Vec3_Normalize(&n);
    f32 k = s->fC;
    f32 x;
    f32 z = a.z + n.z * k;
    x = a.x + n.x * k;
    f32 y = a.y + n.y * k;
    f32 bx;
    f32 bz = b.z;
    bx = b.x;
    f32 by = b.y;
    if (s->f8 == 1) {
        y = 0.5f * (a.y + by);
        by = y;
    }
    if (s->f18 == 0) {
        O* o = s->f28;
        o->p0.x = x; o->p0.y = y; o->p0.z = z; o->p0.w = 0.0f;
        o->p0.w = o->f10;
        o->p1.x = bx; o->p1.y = by; o->p1.z = bz; o->p1.w = 0.0f;
        o->p1.w = o->f10;
        o->f10 = s->f14 + s->f10;
    } else if (s->f18 == 1) {
        O* o = s->f28;
        o->p0.x = x; o->p0.y = y; o->p0.z = z; o->p0.w = 0.0f;
        o->p1.x = bx; o->p1.y = by; o->p1.z = bz; o->p1.w = 0.0f;
        func_0059AC00(o, s->f14 + s->f10);
    }
}
