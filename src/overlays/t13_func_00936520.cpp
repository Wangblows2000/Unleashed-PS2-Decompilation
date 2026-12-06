#include "common.h"
extern "C" void* D_00872F58;
extern "C" void* D_00872F94;
extern "C" void* func_00552A30(void* a, s32 n, s32 c);
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; } };
struct CC_hkpCapsuleShape {
    char pad0[4];
    u16 mem;
    char pad6[0x10 - 6];
    f32 f10;
    char pad14[0x30 - 0x14];
    f32 a[4];
    CC_hkpCapsuleShape(const V4& p, const V4& q, f32 r);
    void* operator new(u32 n) { void* p = func_00552A30(D_00872F58, n, 0x26); ((u16*)p)[2] = n; return p; }
};
struct CC_hkpSphereShape {
    char pad0[0x20];
    CC_hkpSphereShape(f32 r);
    void* operator new(u32 n) { void* p = func_00552A30(D_00872F58, n, 0x26); ((u16*)p)[2] = n; return p; }
};
class UnkVirt_00936520 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* p); };
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
struct S {
    char pad0[0xC0];
    char mC0[0x1A4 - 0xC0];
    f32 f1A4;
    char pad1[0x22C - 0x1A8];
    CC_hkpCapsuleShape* p22C;
    CC_hkpSphereShape* p230;
};
extern "C" f32 D_008705D0;
extern "C" void AddShapeCollision(S* self, void* p);
extern "C" UnkVirt_00936520* func_00109540(S* self, s32 n);
extern "C" void func_001FA0D0(Mtx* m, f32 a, f32 b, f32 c);
extern "C" void func_001FE260(void* p, Mtx* m);
extern "C" void func_00936520(S* self) {
    self->p22C = new CC_hkpCapsuleShape(V4(0.0f, 0.0f, 0.0f, 0.0f), V4(0.0f, 0.0f, self->f1A4, 0.0f), D_008705D0);
    AddShapeCollision(self, self->p22C);
    func_00109540(self, 0)->v3(D_00872F94);
    CC_hkpCapsuleShape* o = self->p22C;
    o->a[0] = 0.0f; o->a[1] = 0.0f; o->a[2] = 0.0f; o->a[3] = 0.0f;
    o->a[3] = o->f10;
    Mtx m(self->mC0);
    func_001FA0D0(&m, 0.0f, 0.0f, 1.0f);
    func_001FE260(func_00109540(self, 0), &m);
    self->p230 = new CC_hkpSphereShape(D_008705D0);
}
