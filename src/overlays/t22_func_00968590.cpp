#include "common.h"
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* a, s32 n, s32 c);
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; } };
struct CC_hkpCapsuleShape {
    char pad0[0x40];
    CC_hkpCapsuleShape(const V4& p, const V4& q, f32 r);
    void* operator new(u32 n) { void* p = func_00552A30(D_00872F58, n, 0x26); ((u16*)p)[2] = n; return p; }
};
class CO_008D6760_008D7720 {
public:
    char pad[0x10];
    CO_008D6760_008D7720(void* p);
    ~CO_008D6760_008D7720();
};
class UnkVirt_00968590 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_00968590 {
    char pad0[0xC54 - 0x20];
    CC_hkpCapsuleShape* pC54;
};
struct CC_001FE730 { u32 w[4]; CC_001FE730(s32 n); };
struct CC_001FE6E0 { u32 w[4]; CC_001FE6E0(); };
extern "C" f32 D_00870684;
extern "C" f32 D_00870468;
extern "C" u8 D_00981CE0[];
extern "C" f32 D_00870648;
extern "C" void* func_001FEE70(const CC_001FE730& a, const CC_001FE6E0& b);
extern "C" void func_0023AD20(S* self);
extern "C" void func_0023AD70(S* self, CO_008D6760_008D7720* c, void* p, void* h, void* m);
extern "C" void func_0023B0A0(S* self, s32 n);
static inline void* makeH2() { return func_001FEE70(CC_001FE730(0x23), CC_001FE6E0()); }
static inline void* makeH() { return makeH2(); }
static inline CC_hkpCapsuleShape* makeShape() {
    V4 a(0.0f, D_00870684, 0.0f, 0.0f);
    V4 b(0.0f, D_00870468, 0.0f, 0.0f);
    return new CC_hkpCapsuleShape(a, b, D_00870648);
}
extern "C" void func_00968590(S* self) {
    if (self->pC54 == 0) {
        void* h = makeH();
        self->pC54 = makeShape();
        func_0023AD20(self);
        {
            CO_008D6760_008D7720 c(D_00981CE0);
            func_0023AD70(self, &c, self->pC54, h, self->v24());
        }
        func_0023B0A0(self, 1);
    }
}
