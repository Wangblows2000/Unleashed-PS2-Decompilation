#include "common.h"
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* pool, u32 n, int tag);
class C_0084AE90 {
public:
    C_0084AE90() {}
    virtual ~C_0084AE90();
    u16 size; s16 ref;
    static void* operator new(unsigned int n, int tag) {
        void* p = func_00552A30(D_00872F58, n, tag);
        ((u16*)p)[2] = n;
        return p;
    }
};
class C_0085DB50 : public C_0084AE90 { public: C_0085DB50() { ref = 1; } virtual ~C_0085DB50(); };
class C_0085FE10 : public C_0085DB50 { public: C_0085FE10(int t) { m8 = 0; mC = t; } virtual ~C_0085FE10(); int m8; int mC; };
class C_0085FDA0 : public C_0085FE10 { public: C_0085FDA0(int t) : C_0085FE10(t) {} virtual ~C_0085FDA0(); };
class C_0084F560 : public C_0085FDA0 { public: C_0084F560(void* s) : C_0085FDA0(0x1D) { m10 = s; } virtual ~C_0084F560(); void* m10; };
class CC_005A53C0 : public C_0084AE90 { public: char pad[0x14]; CC_005A53C0(void* a, C_0084AE90* b); };
class CC_005D16F0 { public: char pad04[4]; CC_005A53C0* m4; char pad08[0xA8]; u8 mB0; char padB1[0xF]; CC_005D16F0(); };
class CC_005D07D0 : public C_0084AE90 { public: char pad[0x1F8]; CC_005D07D0(CC_005D16F0* x); };
class UnkVirt_001FB590 {
public:
    virtual void v0(void*); virtual void v1(void*); virtual void v2(void*); virtual void v3(void*);
    char pad[0x30]; C_0084AE90* m34; void* m38;
};
extern "C" void func_001FBBA0(UnkVirt_001FB590* s, CC_005D07D0* p);
extern "C" void func_005F4340(CC_005D07D0* p);
static inline void rel(C_0084AE90* p) {
    if (p->size) {
        if (--p->ref == 0) delete p;
    }
}
extern "C" void func_001FB590(UnkVirt_001FB590* s, void* a, void* b) {
    s->m38 = a;
    C_0084F560* o1 = new (0x26) C_0084F560(s);
    CC_005A53C0* o2 = new (0x26) CC_005A53C0(a, o1);
    rel(o1);
    s->m34 = o1;
    CC_005D16F0 x;
    x.m4 = o2;
    x.mB0 = 1;
    CC_005D07D0* o3 = new (0x2C) CC_005D07D0(&x);
    rel(o2);
    func_001FBBA0(s, o3);
    func_005F4340(o3);
    s->v3(b);
}
