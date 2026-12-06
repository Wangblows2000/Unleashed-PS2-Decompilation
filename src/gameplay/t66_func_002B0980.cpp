#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" f32 func_0067B2A0(f32 x);
extern "C" f32 func_0067AFC8(f32 x);
extern "C" const f32 D_007C3380[];
struct S2B0980 { f32 r, p, t; };
extern "C" CVector func_002B0980(const S2B0980* s) {
    f32 t = s->t + 0.5f * D_007C3380[0];
    f32 st = func_0067B2A0(t);
    f32 ct = func_0067AFC8(t);
    f32 p = s->p;
    f32 sp = func_0067B2A0(p);
    f32 cp = func_0067AFC8(p);
    f32 r = s->r;
    return CVector(st * (r * sp), r * ct, st * (r * cp));
}
