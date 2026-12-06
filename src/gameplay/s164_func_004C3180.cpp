#include "common.h"
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct H { char pad[4]; s16 sz; };
struct Q { f32 x, y, z, w; Q(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
class V {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(u32 a);
};
struct Self {
    char pad0[0xC0];
    char aC0[0x1A0 - 0xC0];
    u32 n1A0;
    f32 f1A4;
    char pad1A8[0x28C - 0x1A8];
    H* p28C;
    H* p290;
};
extern "C" void* D_00872F58;
extern "C" u32 D_00872F94;
extern "C" void func_001FA490(M* m, void* s);
extern "C" void func_001FA0D0(M* m, f32 a, f32 b, f32 c);
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" f32 func_004C4070(Self* s);
extern "C" H* hkpBoxShape_Construct(H* o, Q* q, f32 f);
extern "C" void func_00108E40(Self* s, H* p, f32 a, f32 b, f32 c);
extern "C" V* func_001090D0(Self* s, s32 a);
extern "C" void func_002152F0(V* v, M* m);
extern "C" void AddShapeCollision(Self* s, H* p);
extern "C" V* func_00109540(Self* s, s32 a);
extern "C" void func_001FE260(V* v, M* m);
extern "C" void func_004C3180(Self* self) {
    f32 h;
    M m;
    func_001FA490(&m, self->aC0);
    func_001FA0D0(&m, 0.0f, 0.5f * self->f1A4, 0.0f);
    H* o = func_00552A30(D_00872F58, 0x30, 0x26);
    o->sz = 0x30;
    if (o) {
        h = 0.5f * self->f1A4;
        Q q(0.5f * ((f32)self->n1A0 * func_004C4070(self)), h, 0.1f, 0.0f);
        o = hkpBoxShape_Construct(o, &q, 0.05f);
    }
    self->p28C = o;
    H* p = func_00552A30(D_00872F58, 0x30, 0x26);
    p->sz = 0x30;
    if (p) {
        h = 0.5f * self->f1A4;
        Q q(0.5f * ((f32)self->n1A0 * func_004C4070(self)), h, 0.3f, 0.0f);
        p = hkpBoxShape_Construct(p, &q, 0.05f);
    }
    self->p290 = p;
    func_00108E40(self, self->p28C, 1.0f, 0.5f, 0.4f);
    func_001090D0(self, 0)->v3(D_00872F94);
    func_002152F0(func_001090D0(self, 0), &m);
    AddShapeCollision(self, self->p290);
    func_00109540(self, 0)->v3(D_00872F94);
    func_001FE260(func_00109540(self, 0), &m);
}
