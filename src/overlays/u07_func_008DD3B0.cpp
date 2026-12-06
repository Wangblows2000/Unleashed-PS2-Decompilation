#include "common.h"
struct H { char pad[4]; s16 sz; };
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872F94;
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct CC_hkpCapsuleShape {
    u8 p0[0x10];
    f32 u10;
    u8 p14[0x30 - 0x14];
    s32 u30, u34, u38;
    f32 u3C;
    CC_hkpCapsuleShape(f32 r, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
    void reset() {
        u30 = 0;
        u34 = 0;
        u38 = 0;
        *(s32*)&u3C = 0;
        u3C = u10;
    }
};
extern "C" H* hkpSphereShape_Construct(H* p, f32 r);
class UnkVirt_008DD3B0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(void* p);
};
struct S8DD3B0 {
    u8 p0[0xC0];
    u8 uC0[0x1A4 - 0xC0];
    f32 u1A4;
    u8 p1A8[0x1F4 - 0x1A8];
    CC_hkpCapsuleShape* u1F4;
    CC_hkpCapsuleShape* u1F8;
    H* u1FC;
};
extern "C" void func_00108E40(S8DD3B0* s, CC_hkpCapsuleShape* p, f32 a, f32 b, f32 c);
extern "C" UnkVirt_008DD3B0* func_001090D0(S8DD3B0* s, s32 n);
extern "C" void func_002152F0(UnkVirt_008DD3B0* o, void* p);
extern "C" void AddShapeCollision(S8DD3B0* s, CC_hkpCapsuleShape* p);
extern "C" UnkVirt_008DD3B0* func_00109540(S8DD3B0* s, s32 n);
extern "C" void func_001FE260(UnkVirt_008DD3B0* o, void* p);
extern "C" void func_008DD3B0(S8DD3B0* s) {
    s->u1F4 = new CC_hkpCapsuleShape(0.7f, V4(0.0f, 0.0f, 0.0f, 0.0f), V4(0.0f, s->u1A4, 0.0f, 0.0f));
    func_00108E40(s, s->u1F4, 1.0f, 0.5f, 0.4f);
    func_001090D0(s, 0)->v3(D_00872F94);
    func_002152F0(func_001090D0(s, 0), s->uC0);
    s->u1F4->reset();
    s->u1F8 = new CC_hkpCapsuleShape(1.0f, V4(0.0f, 0.0f, 0.0f, 0.0f), V4(0.0f, s->u1A4, 0.0f, 0.0f));
    AddShapeCollision(s, s->u1F8);
    func_00109540(s, 0)->v3(D_00872F94);
    func_001FE260(func_00109540(s, 0), s->uC0);
    s->u1F8->reset();
    {
        H* p = (H*)func_00552A30(D_00872F58, 0x20, 0x26);
        p->sz = 0x20;
        if (p) p = hkpSphereShape_Construct(p, 1.0f);
        s->u1FC = p;
    }
}
