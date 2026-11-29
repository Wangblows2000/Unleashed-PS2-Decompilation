#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" f32 func_0067B2A0(f32 x);
extern "C" f32 func_0067AFC8(f32 x);
extern "C" const f32 D_007C3380[];
struct S3289C0 { f32 r, p, t; };
extern "C" C_0084A2C0 func_003289C0(const S3289C0* s) {
    f32 t = s->t + 0.5f * D_007C3380[0];
    f32 st = func_0067B2A0(t);
    f32 ct = func_0067AFC8(t);
    f32 p = s->p;
    f32 sp = func_0067B2A0(p);
    f32 cp = func_0067AFC8(p);
    f32 r = s->r;
    return C_0084A2C0(st * (r * sp), r * ct, st * (r * cp));
}
