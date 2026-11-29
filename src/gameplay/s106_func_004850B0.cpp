#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Vv { char b[0x10]; };
struct Mm { char b[0x40]; };
extern "C" f32 D_00870060;
extern "C" int func_001F8060();
extern "C" void func_001F7510(int, Vv*);
extern "C" void func_001FA0A0(Mm*);
extern "C" void func_00517E30(C_0084A2C0*, void*);
extern "C" void func_001FA0B0(Mm*, const C_0084A2C0&);
extern "C" void func_001F9E80(Mm*, Vv*);
extern "C" void func_001F9F90(Mm*, f32);
extern "C" void func_001F9F00(Mm*, f32);
class Q { public: virtual void v0(); virtual void v1(f32); };
extern "C" void func_0035C740(Q*, int, Mm*, f32, f32, f32);

extern "C" int func_0035CAE0(Q*);
extern "C" void func_001FA490(void*, int);
struct O { char pad[0xC0]; char c0[4]; char pad1[0x178 - 0xC4]; char f178[8]; char pad2[0x1A4 - 0x180]; f32 f1a4; f32 f1a8; int f1ac; char pad3[0x210 - 0x1B0]; Q q; };
extern "C" void func_004850B0(O* self) {
    Vv a;
    Mm b;
    func_001F7510(func_001F8060(), &a);
    func_001FA0A0(&b);
    {
        C_0084A2C0 t;
        func_00517E30(&t, self->f178);
        func_001FA0B0(&b, t);
    }
    func_001F9E80(&b, &a);
    func_001F9F90(&b, D_00870060 * self->f1a8);
    func_001F9F00(&b, D_00870060 * self->f1a4);
    func_0035C740(&self->q, self->f1ac, &b, 0.0f, 0.0f, 0.0f);
    self->q.v1(0.0f);
    func_001FA490(self->c0, func_0035CAE0(&self->q));
}
