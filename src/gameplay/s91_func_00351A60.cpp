#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* p, const C_0084A2C0& v);
struct S91 { u8 b; char pad[0xF]; char v0[0x10]; char v1[0x10]; char v2[0x10]; f32 f40; int i44, i48, i4c; };
extern "C" void func_00351A60(S91* self) {
    self->b = 0;
    func_000DB420(self->v0, C_0084A2C0(0.0f, 0.0f, 0.0f));
    func_000DB420(self->v1, C_0084A2C0(0.0f, 1.0f, 0.0f));
    func_000DB420(self->v2, C_0084A2C0(0.0f, 0.0f, 1.0f));
    self->f40 = -1.0f;
    self->i44 = 0;
    self->i48 = 0;
    self->i4c = 0;
}
