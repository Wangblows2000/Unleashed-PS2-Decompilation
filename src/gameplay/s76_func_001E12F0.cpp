#include "common.h"
extern "C" int func_00167510(int, void*, void*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 D_00872F28;
extern "C" f32 D_008700EC;
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M { f32 f[16]; M() {} };
extern "C" M func_001FA410(const C_0084A2C0&);
extern "C" M func_001FA270(f32);
extern "C" M func_001FA500(const M&, const M&);
inline M operator*(const M& a, const M& b) { return func_001FA500(a, b); }
extern "C" void func_001FA490(void*, const M&);
class B { public: virtual void v0(); char p0[272]; int h; };
static inline f32 G(B* s, int id) {
    int a; f32 b;
    if (func_00167510(s->h, &a, &b, id)) return b * func_00167660(a);
    return D_00872F28;
}
extern "C" void func_001E12F0(B* s) {
    f32 f21 = D_008700EC * G(s, 0xEA);
    f32 f20 = G(s, 0xEB);
    f32 g = G(s, 0xEC);
    func_001FA490((char*)s + 0xF40,
        func_001FA410(C_0084A2C0(0.0f, g, 0.0f)) * func_001FA270(f21) * func_001FA410(C_0084A2C0(0.0f, 0.0f, f20)));
}
