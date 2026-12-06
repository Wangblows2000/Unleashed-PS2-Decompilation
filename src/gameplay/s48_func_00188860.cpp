#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct R { f32 x, y, z, w; };
extern "C" CVector func_001F93C0();
extern "C" void func_001F8E60(R*, CVector*, CVector*, CVector*);
struct S { char pad[0x330]; R r; };
extern "C" void func_00188860(S* self) {
    R r;
    {
    CVector a(0.0f, 1.0f, 0.0f);
    CVector b = func_001F93C0();
    CVector c(0.0f, 0.0f, 1.0f);
    func_001F8E60(&r, &a, &b, &c);
    }
    self->r.x = r.x;
    self->r.y = r.y;
    self->r.z = r.z;
    self->r.w = r.w;
}
