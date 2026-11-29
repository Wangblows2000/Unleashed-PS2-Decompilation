#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct R { f32 x, y, z, w; };
extern "C" C_0084A2C0 func_001F93C0();
extern "C" void func_001FA1B0(R*, R*);
extern "C" void func_001FA0E0(R*);
extern "C" C_0084A2C0 func_001FA620(R*, C_0084A2C0*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" void func_001F8B20(R*, C_0084A2C0*, f32);
extern "C" void func_001F8840(R*, R*, R*);
extern "C" void func_0016DF00(void*, R*);
struct X { R r; char pad[0x30]; };
struct S { char pad[0x330]; R a; R b; };
extern "C" void func_001859B0(S* self) {
    R b0;
    b0.x = self->a.x;
    b0.y = self->a.y;
    b0.z = self->a.z;
    b0.w = self->a.w;
    C_0084A2C0 m = func_001F93C0();
    X xx;
    R& x = xx.r;
    func_001FA1B0(&x, &b0);
    func_001FA0E0(&x);
    C_0084A2C0 y = func_001FA620(&x, &m);
    y.y = 0.0f;
    f32 f = func_0067B4B8(y.x, y.z);
    R d;
    {
        C_0084A2C0 c(0.0f, 1.0f, 0.0f);
        func_001F8B20(&d, &c, f);
    }
    self->b.x = d.x;
    self->b.y = d.y;
    self->b.z = d.z;
    self->b.w = d.w;
    R e;
    func_001F8840(&e, &self->a, &self->b);
    func_0016DF00(self, &e);
}
