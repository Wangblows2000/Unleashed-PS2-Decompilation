#include "common.h"
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* pool, u32 n, int tag);
class hkBaseObject {
public:
    hkBaseObject() {}
    virtual ~hkBaseObject();
    u16 size; s16 ref;
    static void* operator new(unsigned int n, int tag) {
        void* p = func_00552A30(D_00872F58, n, tag);
        ((u16*)p)[2] = n;
        return p;
    }
};
class hkReferencedObject : public hkBaseObject { public: hkReferencedObject() { ref = 1; } virtual ~hkReferencedObject(); };
class hkpShape : public hkReferencedObject { public: hkpShape(int t) { m8 = 0; mC = t; } virtual ~hkpShape(); int m8; int mC; };
class hkpPhantomCallbackShape : public hkpShape { public: hkpPhantomCallbackShape(int t) : hkpShape(t) {} virtual ~hkpPhantomCallbackShape(); };
class C_0084F560 : public hkpPhantomCallbackShape { public: C_0084F560(void* s) : hkpPhantomCallbackShape(0x1D) { m10 = s; } virtual ~C_0084F560(); void* m10; };
class CC_hkpBvShape : public hkBaseObject { public: char pad[0x14]; CC_hkpBvShape(void* a, hkBaseObject* b); };
class CC_005D16F0 { public: char pad04[4]; CC_hkpBvShape* m4; char pad08[0xA8]; u8 mB0; char padB1[0xF]; CC_005D16F0(); };
class CC_hkpRigidBody : public hkBaseObject { public: char pad[0x1F8]; CC_hkpRigidBody(CC_005D16F0* x); };
class UnkVirt_001FB590 {
public:
    virtual void v0(void*); virtual void v1(void*); virtual void v2(void*); virtual void v3(void*);
    char pad[0x30]; hkBaseObject* m34; void* m38;
};
extern "C" void func_001FBBA0(UnkVirt_001FB590* s, CC_hkpRigidBody* p);
extern "C" void func_005F4340(CC_hkpRigidBody* p);
static inline void rel(hkBaseObject* p) {
    if (p->size) {
        if (--p->ref == 0) delete p;
    }
}
extern "C" void func_001FB590(UnkVirt_001FB590* s, void* a, void* b) {
    s->m38 = a;
    C_0084F560* o1 = new (0x26) C_0084F560(s);
    CC_hkpBvShape* o2 = new (0x26) CC_hkpBvShape(a, o1);
    rel(o1);
    s->m34 = o1;
    CC_005D16F0 x;
    x.m4 = o2;
    x.mB0 = 1;
    CC_hkpRigidBody* o3 = new (0x2C) CC_hkpRigidBody(&x);
    rel(o2);
    func_001FBBA0(s, o3);
    func_005F4340(o3);
    s->v3(b);
}
