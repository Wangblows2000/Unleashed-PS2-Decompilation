#include "common.h"
struct V3 { f32 x, y, z; V3() {} V3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} };
struct M { u8 b[0x40]; };
struct Src { V3 r0; f32 p0; V3 r1; f32 p1; V3 r2; f32 p2; V3 t; };
struct Dst {
    u8 pad0[0x2C];
    V3 r0; f32 p38;
    V3 r1; f32 p48;
    V3 r2; f32 p58;
    V3 t;
    u8 pad68[0xB0 - 0x68];
    V3 c2; f32 pBC;
    V3 c1;
};
extern "C" f32 func_00517E70(const V3* v);
extern "C" void func_000D8410(M* m, const V3& s, int f);
extern "C" void func_002436D0(Dst* d, M* m);
extern "C" V3 func_00517FD0(const V3* v, f32 k);
extern "C" void func_00243550(Dst* d, Src* s) {
    f32 l = func_00517E70(&s->r1);
    M m;
    func_000D8410(&m, V3(l, l, l), 0);
    func_002436D0(d, &m);
    V3 t = func_00517FD0(&s->t, 10.0f * (1.0f / l));
    d->r0 = s->r0;
    d->r1 = s->r1;
    d->r2 = s->r2;
    d->c2 = d->r2;
    d->c1 = d->r1;
    d->t = t;
}
