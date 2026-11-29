#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Mtx { f32 m[16]; Mtx(const Mtx& o); };
extern "C" C_0084A2C0 D_00880F30;
struct O272490 {
    char pad0[0x37E];
    u8 b37E;
    char pad37F[0x3CC - 0x37F];
    s32 ang;
    char pad3D0[0x12AC - 0x3D0];
    f32 f12AC;
};
struct S272490 {
    char pad0[0xC];
    s32 nC;
    char pad10[0x4C - 0x10];
    u8 b4C;
    char pad4D[0x80 - 0x4D];
    f32 f80, f84;
    char pad88[0x140 - 0x88];
    f32 f140, f144, f148;
    char pad14C[0x1C0 - 0x14C];
    char p1C0[4];
};
extern "C" void func_00248520(O272490* o, const C_0084A2C0& v, f32 s);
extern "C" Mtx func_001FA2C0(s32 ang);
extern "C" C_0084A2C0 func_001DA790(const Mtx& m, const C_0084A2C0& v);
extern "C" void func_0024BF30(O272490* o, s32 a, s32 b);
extern "C" s32 func_001EF220(O272490* o);
extern "C" void func_00274AF0(void* p, s32 v);
extern "C" void func_00274B00(void* p, s32 v);
extern "C" void func_00274CE0(void* p, O272490* o, s32 v);
extern "C" void func_00272490(S272490* self, O272490* o) {
    func_00248520(o, C_0084A2C0(self->f80, 0.0f, self->f84), 0.3f);
    f32 sp = o->f12AC;
    Mtx m = func_001FA2C0(o->ang);
    C_0084A2C0 d = func_001DA790(m, D_00880F30);
    self->f140 = d.x * sp;
    self->f148 = d.z * sp;
    o->b37E = 0;
    if (self->nC == 0) {
        func_0024BF30(o, 2, 1);
        self->b4C = 0;
    }
    func_00274AF0(self->p1C0, func_001EF220(o));
    func_00274B00(self->p1C0, o->ang + 0x8000);
    func_00274CE0(self->p1C0, o, 1);
}
