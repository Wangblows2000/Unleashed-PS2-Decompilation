#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, C_0084A2C0 b);
extern "C" void func_00322290(void* a, int b, int c);
extern "C" C_0084A2C0 func_001F9D00(int a);
extern "C" void func_0035C040(void* self, f32 v);
class UnkVirt_0035C740 {
public:
    virtual void v0();
    virtual void v1(f32 f);
    f32 f1, f2, f3, f4, f5;
    int pad18;
    unsigned flags;
};
extern "C" int func_0035C740(UnkVirt_0035C740* self, int a1, int a2, f32 x, f32 y, f32 z) {
    self->f1 = x;
    f32 t = x + y;
    self->f2 = t;
    f32 s = t + x;
    self->f3 = s;
    self->f4 = s + y;
    self->flags &= ~1u;
    self->flags &= ~2u;
    if (z < 1.0f) {
        self->f5 = self->f1 * z;
    } else if (z < 2.0f) {
        self->f5 = self->f2 + x * (z - 1.0f);
    } else {
        self->f5 = 0.0f;
    }
    func_0035C040(self, self->f5);
    func_00322290((char*)self + 0x20, a1, a2);
    func_000DB420((char*)self + 0x70, func_001F9D00(a2));
    self->flags &= ~2u;
    self->v1(0.0f);
    return 1;
}
