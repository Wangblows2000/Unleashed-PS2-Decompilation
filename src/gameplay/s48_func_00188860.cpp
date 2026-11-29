#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct R { f32 x, y, z, w; };
extern "C" C_0084A2C0 func_001F93C0();
extern "C" void func_001F8E60(R*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
struct S { char pad[0x330]; R r; };
extern "C" void func_00188860(S* self) {
    R r;
    {
    C_0084A2C0 a(0.0f, 1.0f, 0.0f);
    C_0084A2C0 b = func_001F93C0();
    C_0084A2C0 c(0.0f, 0.0f, 1.0f);
    func_001F8E60(&r, &a, &b, &c);
    }
    self->r.x = r.x;
    self->r.y = r.y;
    self->r.z = r.z;
    self->r.w = r.w;
}
