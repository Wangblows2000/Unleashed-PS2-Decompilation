#include "common.h"
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" {
extern void* D_00872F58;
extern void* D_00872FAC;
extern void* D_00872F48;
void* func_00552A30(void* heap, u32 n, s32 a);
void* func_000D6BD0(u32 n);
void func_002152F0(void* p, void* a);
void func_00215630(void* p, s32 a);
void func_001ECFB0(void* m, void* p);
void func_00913810(void* p);
}
struct Nd { u32 a[4]; };
class CC_001FE7A0 : public Nd { public: CC_001FE7A0(s32 a, s32 b); };
class CC_001FE9D0 : public Nd { public: CC_001FE9D0(s32 a, s32 b); };
extern "C" void* func_001FEF90(void* a, const Nd& b, const Nd& c);
class CC_hkpCapsuleShape {
public:
    static void* operator new(u32 n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((u8*)p + 4) = n;
        return p;
    }
    CC_hkpCapsuleShape(f32 r, V4* a, V4* b);
    char pad[0x40];
};
class CC_005D16F0 {
public:
    CC_005D16F0();
    u8 pad0[4];
    void* p4;
    u8 pad8[0xB0 - 8];
    u8 bB0;
    u8 padB1[0xC0 - 0xB1];
};
class CC_hkpRigidBody {
public:
    static void* operator new(u32 n) {
        void* p = func_00552A30(D_00872F58, n, 0x2C);
        *(u16*)((u8*)p + 4) = n;
        return p;
    }
    CC_hkpRigidBody(const CC_005D16F0& d);
    char pad[0x200];
};
struct B0 { char pad[0x20]; };
struct B1 { s32 a; };
class S : public B0, public B1 {};
class CC_CRigidBody_2 {
public:
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    CC_CRigidBody_2(B1* o, CC_hkpRigidBody* e);
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* r);
    char pad[0xD0 - 4];
};
extern "C" void func_00911070(S* self) {
    u8* s = (u8*)self;
    if (*(void**)(s + 0xFB4) == 0) {
        void* r = func_001FEF90(D_00872FAC, CC_001FE7A0(8, 0x25), CC_001FE9D0(0x26, 0x23));
        V4 c0(-0.3f, 0.5f, 0, 0);
        V4 b0(0.3f, 2.5f, 0, 0);
        CC_005D16F0 d;
        *(CC_hkpCapsuleShape**)(s + 0xFB4) = new CC_hkpCapsuleShape(0.7f, &c0, &b0);
        d.bB0 = 6;
        d.p4 = *(void**)(s + 0xFB4);
        *(CC_hkpRigidBody**)(s + 0xFB8) = new CC_hkpRigidBody(d);
        *(CC_CRigidBody_2**)(s + 0xFC0) = new CC_CRigidBody_2(self, *(CC_hkpRigidBody**)(s + 0xFB8));
        func_00215630(*(CC_CRigidBody_2**)(s + 0xFC0), 2);
        (*(CC_CRigidBody_2**)(s + 0xFC0))->v3(r);
        func_002152F0(*(CC_CRigidBody_2**)(s + 0xFC0), s + 0x4D0);
        func_001ECFB0(D_00872F48, *(CC_CRigidBody_2**)(s + 0xFC0));
        *(CC_hkpRigidBody**)(s + 0xFBC) = new CC_hkpRigidBody(d);
        *(CC_CRigidBody_2**)(s + 0xFC4) = new CC_CRigidBody_2(self, *(CC_hkpRigidBody**)(s + 0xFBC));
        func_00215630(*(CC_CRigidBody_2**)(s + 0xFC4), 2);
        (*(CC_CRigidBody_2**)(s + 0xFC4))->v3(r);
        func_002152F0(*(CC_CRigidBody_2**)(s + 0xFC4), s + 0x4D0);
        func_001ECFB0(D_00872F48, *(CC_CRigidBody_2**)(s + 0xFC4));
        func_00913810(self);
    }
}
