#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FAC;
extern void* D_00872F48;
struct CC_001FE860 { u8 b[0x10]; CC_001FE860(s32 a, s32 b, s32 c); };
struct CC_001FEA90 { u8 b[0x10]; CC_001FEA90(s32 a, s32 b, s32 c); };
extern "C" s32 func_001FEF90(void* g, const CC_001FE860& a, const CC_001FEA90& b);
struct CC_005D16F0 {
    u8 p0[4]; void* u4; u8 p1[0x90 - 8]; f32 u90; u8 p2[0x9C - 0x94]; f32 u9c; f32 ua0;
    u8 p3[0xB0 - 0xA4]; u8 ub0; u8 p4[0xC0 - 0xB1];
    CC_005D16F0();
};
struct CC_hkpSphereShape {
    u8 raw[0x20];
    CC_hkpSphereShape(f32 r);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CC_hkpRigidBody {
    u8 raw[0x200];
    CC_hkpRigidBody(CC_005D16F0* d);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x2C);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct M { u8 b[0x40]; };
struct Y6DC0 { u8 b[0x10]; };
class CC_CRigidBody_2 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 f);
    u8 raw[0xCC];
    CC_CRigidBody_2(Y6DC0* o, CC_hkpRigidBody* p);
};
extern "C" void func_00215630(CC_CRigidBody_2* p, s32 a);
extern "C" s32 func_009875B0(void* s, s32 id, M* out);
extern "C" void func_002152F0(CC_CRigidBody_2* p, M* m);
extern "C" void func_001ECFB0(void* g, CC_CRigidBody_2* p);
struct X6DC0 { u8 b[0x20]; };
struct O : public X6DC0, public Y6DC0 {
    u8 p0[0x110C - 0x30]; CC_hkpSphereShape* p110c; CC_hkpRigidBody* p1110; CC_CRigidBody_2* p1114;
};
extern "C" void func_00986DC0(O* s) {
    s32 f = func_001FEF90(D_00872FAC, CC_001FE860(8, 0x2B, 0x25), CC_001FEA90(0x2B, 0x1B, 7));
    CC_005D16F0 d;
    s->p110c = new CC_hkpSphereShape(3.0f);
    d.ub0 = 1;
    d.u4 = s->p110c;
    d.ua0 = 0.4f;
    d.u90 = 1.0f;
    d.u9c = 0.5f;
    s->p1110 = new CC_hkpRigidBody(&d);
    s->p1114 = new CC_CRigidBody_2(s, s->p1110);
    func_00215630(s->p1114, 1);
    s->p1114->v3(f);
    M m;
    func_009875B0(s, 0x13, &m);
    func_002152F0(s->p1114, &m);
    func_001ECFB0(D_00872F48, s->p1114);
}
