#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Q4 { f32 x, y, z, w; };
struct BB { f32 min[4]; f32 max[4]; };
struct M { f32 m[16]; };
class UnkVirt_00450B30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(f32 t, void* a, BB* b);
};
struct Obj_00450B30 { char pad[0x10]; UnkVirt_00450B30* f10; char pad14[0xCC]; char mE0[4]; };
struct Self_00450B30 { char pad[0x130]; char m130[0x10]; Q4 q140; char m150[0x10]; f32 f160, f164, f168; char pad16C[8]; f32 f174; };
extern "C" Obj_00450B30* func_00214F20(void* p);
extern "C" void func_005F4430(Obj_00450B30* o);
extern "C" C_0084A2C0 func_00214E20(void* p);
extern "C" C_0084A2C0 func_000DB420(const void* a, const C_0084A2C0& b);
extern "C" Q4 func_00214EA0(void* p);
extern "C" void func_001FA1B0(M* m, Q4* q);
extern "C" C_0084A2C0 func_001DA790(const M& m, const C_0084A2C0& v);
extern "C" void func_00450B30(Self_00450B30* self, void* p) {
    BB bb;
    M m;
    Obj_00450B30* o = func_00214F20(p);
    func_005F4430(o);
    if (o->f10) {
        func_005F4430(o);
        o->f10->v7(0.0f, o->mE0, &bb);
    }
    func_000DB420(self->m130, func_00214E20(p));
    self->q140 = func_00214EA0(p);
    func_001FA1B0(&m, &self->q140);
    self->f174 = 1.2f * (0.5f * (bb.max[0] - bb.min[0]));
    func_000DB420(self->m150, func_001DA790(m, C_0084A2C0(0.0f, 0.0f, 1.0f)));
    self->f160 = 0.5f * (bb.max[0] + bb.min[0]);
    self->f164 = 0.5f * (bb.max[1] + bb.min[1]);
    self->f168 = 0.5f * (bb.max[2] + bb.min[2]);
}
