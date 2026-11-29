#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M { char b[0x10]; };
struct X { char b[0x50]; };
extern "C" C_0084A2C0 func_001F9D00(M*);
extern "C" void func_00487340(X*, C_0084A2C0*, C_0084A2C0*, f32, f32);
extern "C" void func_001F8130(int, int);
extern "C" C_0084A2C0 func_000DB420(M*, const C_0084A2C0&);
class O { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); char pad2[0xC0 - 0x20]; M m0c0; char pad3[0x1A0 - 0xD0]; f32 f1a0; f32 f1a4; int f1a8; int f1ac; char pad4[4]; int f1b4; char pad5[0x1C0 - 0x1B8]; int f1c0; char pad6[0x240 - 0x1C4]; X x240; int f290; char pad7[0x2A0 - 0x294]; M m2a0; M m2b0; };
extern "C" void func_00487D90(O* self) {
    C_0084A2C0 a = func_001F9D00(&self->m0c0);
    C_0084A2C0 c(a.x, a.y - self->f1a0, a.z);
    func_00487340(&self->x240, &a, &c, self->f1a4, self->v1());
    self->f290 = 0;
    func_001F8130(self->f1b4, 0);
    func_001F8130(self->f1c0, 0);
    func_001F8130(self->f1a8, 0);
    func_001F8130(self->f1ac, 0);
    func_000DB420(&self->m2b0, func_000DB420(&self->m2a0, func_001F9D00(&self->m0c0)));
}
