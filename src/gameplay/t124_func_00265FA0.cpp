#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" void func_00517E30(void*, const V3*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const V3& v) { func_00517E30(this, &v); }
    virtual ~C_0084A2C0() {}
};
struct S2 { u8 e; f32 f; };
struct T { V3 a; V3 b; V3 c; f32 d; S2 s; };
struct R { s32 f0; s32 f4; char pad8[8]; f32 e0[4]; C_0084A2C0 v; f32 t[4]; char pad110[0x10]; };
class CD_0016D9A0 { public: void* p; void* q; ~CD_0016D9A0(); };
struct EB1 { char pad[0x20]; };
struct EB2 { s32 x; };
struct E : public EB1, public EB2 { char pad[0x340 - 0x24]; s32 f340; };
struct H { char pad[0x60]; f32 f60; };
struct O {
    char pad0[0x60]; char m60[0x10]; char m70[0x10]; char m80[0x10];
    f32 f90; T m94; s32 fC4; H* fC8;
};
extern "C" {
E* func_00164070(O*);
R func_00266320(E*);
C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
void* func_000D6BD0(u32);
void* func_00552A30(void*, s32, s32);
void* hkpSphereShape_Construct(void*, f32);
void* CCharacterProxy_Construct(void*, EB2*, void*, char*, char*, void*, char*);
void func_00266250(CD_0016D9A0*, void*);
void func_001D1710(CD_0016D9A0*, H**);
f32 func_0067AFC8(f32);
extern void* D_00872F58;
extern void* D_00872FD4;
extern char D_007C2DD0[], D_007C2DC0[];
}
extern "C" void func_00265FA0(O* self) {
    E* e = func_00164070(self);
    R r = func_00266320(e);
    if (r.f4 == 0) {
        self->m94 = *(T*)r.e0;
    } else {
        T def;
        def.a.x = 0.0f; def.a.y = 0.0f; def.a.z = 0.0f;
        def.b.x = 0.0f; def.b.y = 1.0f; def.b.z = 0.0f;
        def.c.x = 0.0f; def.c.y = 0.0f; def.c.z = 1.0f;
        def.d = -1.0f;
        def.s.e = 0;
        def.s.f = 1.0f;
        self->m94 = def;
    }
    self->fC4 = e->f340;
    func_000DB420(self->m60, &C_0084A2C0(self->m94.a));
    func_000DB420(self->m70, &C_0084A2C0(self->m94.b));
    func_000DB420(self->m80, &C_0084A2C0(self->m94.c));
    self->f90 = self->m94.d;
    if (self->m94.s.e) {
        void* p = func_000D6BD0(0x1B0);
        if (p) {
            void* q = func_00552A30(D_00872F58, 0x20, 0x26);
            ((u16*)q)[2] = 0x20;
            if (q) q = hkpSphereShape_Construct(q, self->m94.s.f);
            p = CCharacterProxy_Construct(p, e, q, D_007C2DD0, D_007C2DC0, D_00872FD4, D_007C2DD0);
        }
        {
            CD_0016D9A0 h;
            func_00266250(&h, p);
            func_001D1710(&h, &self->fC8);
        }
        self->fC8->f60 = func_0067AFC8(3.1415920257568359375f);
    }
}
