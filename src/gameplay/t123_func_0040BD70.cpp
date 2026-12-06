#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct Q { f32 x, y, z, w; };
struct S {
    char pad0[0xC0]; char vC0[0x10];
    char padD0[0x1A4 - 0xD0]; int i1A4; char pad1A8[4]; void* p1AC;
    char pad1B0[0x28C - 0x1B0]; u8 b28C; u8 b28D; u8 b28E; u8 b28F; char v290[0x10];
    char pad2A0[0x2D0 - 0x2A0]; char v2D0[0x10];
    char pad2E0[0x310 - 0x2E0]; Q q310;
};
extern "C" int func_001F8160(void* p);
extern "C" CVector func_001F9C80(void* p);
extern "C" CVector func_001F9CF0(void* p);
extern "C" CVector func_001F9D00(void* p);
extern "C" void func_001F94D0(CVector* v, f32 s);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" void func_0040CB50(S* s);
extern "C" void func_0040CBE0(S* s);
extern "C" Q func_001F8AC0(const CVector& a, int n);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" void func_001F9D70(void* d, const CVector& s);
extern "C" void* func_00109540(S* s, int n);
extern "C" void func_001FE260(void* o, void* v);
extern "C" void func_0040BD70(S* self) {
    bool b = func_001F8160(self->p1AC) != 0;
    if (self->b28C == b) return;
    self->b28C = b;
    switch (self->i1A4) {
    case 0: {
        CVector c = func_001F9C80(self->vC0);
        CVector e = func_001F9CF0(self->v290);
        CVector p = func_001F9D00(self->v290);
        func_001F94D0(&e, 0.5f);
        Vec3_Normalize(&c);
        func_001F94D0(&c, 0.1f);
        if (self->b28C) {
            func_0040CB50(self);
            self->b28F = 1;
            self->q310 = func_001F8AC0(CVector(0.0f, 1.0f, 0.0f), 0x7FFF);
            func_001F9D70(self->v2D0, func_000ED300(func_000ED300(p, e), c));
            func_001FE260(func_00109540(self, 0), self->v2D0);
        } else {
            func_0040CB50(self);
            self->b28F = 0;
            self->q310 = func_001F8AC0(CVector(0.0f, 1.0f, 0.0f), 0);
            func_001F9D70(self->v2D0, func_000ED2F0(func_000ED300(p, e), c));
            func_001FE260(func_00109540(self, 0), self->v2D0);
        }
        break;
    }
    case 1:
        if (self->b28C) func_0040CB50(self);
        else func_0040CBE0(self);
        break;
    case 2:
        if (self->b28C) func_0040CBE0(self);
        else func_0040CB50(self);
        break;
    }
}
