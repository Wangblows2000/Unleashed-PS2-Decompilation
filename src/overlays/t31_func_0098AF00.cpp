#include "common.h"
struct Q { f32 x, y, z, w; Q& operator=(const Q& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
class CVector_GAIA_2ND { public: f32 x, y, z; CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_GAIA_2ND() {} };
extern "C" f32 D_007C2DC0[];
extern "C" f32 D_007C2DC4[];
extern "C" f32 D_007C2DC8[];
extern "C" f32 D_007C2DCC[];
inline void Ident(Q& r) { r.x = D_007C2DC0[0]; r.y = D_007C2DC4[0]; r.z = D_007C2DC8[0]; r.w = D_007C2DCC[0]; }
extern "C" void func_00516E40(Q*, const Q*);
extern "C" Q func_001F8B20(const CVector_GAIA_2ND*, f32);
extern "C" void func_001F8830(Q*, const Q*);
struct E { char p[0x10]; Q q; char p2[0x10]; };
struct S { char p0[4]; s32 i1; s32 i2; Q a; Q b; f32 x2C, x30, x34, x38, x3C; u8 x40; char p41[3]; f32 x44; };
extern "C" void func_0098AF00(S* s, E* arr, f32 dt) {
    Q q[2];
    s32 i1 = s->i1;
    s32 i2 = s->i2;
    f32 t;
    if (s->x3C > 0.0f) {
        s->x38 += dt;
        t = s->x38 / s->x3C;
        if (t > 1.0f) {
            s->x38 = s->x3C;
            t = 1.0f;
        }
    } else {
        t = 1.0f;
    }
    if (t < 1.0f) s->x2C = s->x30 * (1.0f - t) + s->x34 * t;
    else s->x2C = s->x34;
    func_00516E40(&q[0], &arr[i1].q);
    Q* p2 = &arr[i2].q;
    func_00516E40(&q[1], p2);
    Q r;
    Ident(r);
    CVector_GAIA_2ND axis(-1.0f, 0.0f, 0.0f);
    r = func_001F8B20(&axis, s->x44 * s->x2C);
    func_001F8830(&q[0], &r);
    Ident(r);
    r = func_001F8B20(&axis, s->x44 * -s->x2C);
    func_001F8830(&q[1], &r);
    s->a = arr[i1].q;
    s->b = *p2;
    s->x40 = 1;
    arr[i1].q = q[0];
    *p2 = q[1];
}
