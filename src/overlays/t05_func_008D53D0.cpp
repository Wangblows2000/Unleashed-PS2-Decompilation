#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FCC;
extern void* D_00872F48;
struct CC_hkpSphereShape {
    u8 raw[0x20];
    CC_hkpSphereShape(f32 r);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CC_005D16F0 {
    u8 pad0[4];
    CC_hkpSphereShape* shape;
    u8 pad8[0x90 - 8];
    f32 f90;
    u8 pad94[8];
    f32 f9C;
    f32 fA0;
    u8 padA4[0xC];
    u8 bB0;
    u8 padB1[0xF];
    CC_005D16F0();
};
struct CC_hkpRigidBody {
    u8 raw[0x200];
    CC_hkpRigidBody(const CC_005D16F0& d);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x2C);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct B0 { u8 pad[0x20]; };
struct B1 { u8 pad[0x10]; };
class CC_CRigidBody_2 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* g);
    CC_CRigidBody_2(B1* owner, CC_hkpRigidBody* body);
    u8 pad4[0xD0 - 4];
};
struct O8D53D0 : public B0, public B1 {
    u8 pad30[0x4D0 - 0x30];
    u8 unk4D0[0xB00 - 0x4D0];
    CC_hkpSphereShape* shape;
    CC_hkpRigidBody* body;
    CC_CRigidBody_2* obj;
};
extern "C" void func_00215630(CC_CRigidBody_2* o, s32 v);
extern "C" void func_002152F0(CC_CRigidBody_2* o, void* p);
extern "C" void func_001ECFB0(void* g, CC_CRigidBody_2* o);
extern "C" void func_008D53D0(O8D53D0* self) {
    void* g = D_00872FCC;
    CC_005D16F0 desc;
    self->shape = new CC_hkpSphereShape(0.6f);
    desc.bB0 = 1;
    desc.shape = self->shape;
    desc.fA0 = 0.4f;
    desc.f90 = 1.0f;
    desc.f9C = 0.5f;
    self->body = new CC_hkpRigidBody(desc);
    self->obj = new CC_CRigidBody_2(self, self->body);
    func_00215630(self->obj, 1);
    self->obj->v3(g);
    func_002152F0(self->obj, self->unk4D0);
    func_001ECFB0(D_00872F48, self->obj);
}
