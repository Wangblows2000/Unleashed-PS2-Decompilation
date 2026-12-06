#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" CVector func_000DB420(void* p, const CVector& v);
struct S91 { u8 b; char pad[0xF]; char v0[0x10]; char v1[0x10]; char v2[0x10]; f32 f40; int i44, i48, i4c; };
extern "C" void func_00351A60(S91* self) {
    self->b = 0;
    func_000DB420(self->v0, CVector(0.0f, 0.0f, 0.0f));
    func_000DB420(self->v1, CVector(0.0f, 1.0f, 0.0f));
    func_000DB420(self->v2, CVector(0.0f, 0.0f, 1.0f));
    self->f40 = -1.0f;
    self->i44 = 0;
    self->i48 = 0;
    self->i4c = 0;
}
