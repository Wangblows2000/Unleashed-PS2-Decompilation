#include "common.h"
// Creates an object from a descriptor (TENTATIVE): fills a local descriptor (func_005D16F0, type 7, ref r),
// allocates a CC_hkpRigidBody from heap D_00872F58, releases one reference of r, registers the object
// (func_00214CB0, func_005F4340), calls virtual slot 3 with a, sets name D_007C6280 and notifies D_00872F48.
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872F48;
extern "C" char D_007C6280[];
class UnkVirt_0022CAD0_R {
public:
    virtual ~UnkVirt_0022CAD0_R();
    u16 h4;
    s16 h6;
};
struct T85Desc_0022CAD0 {
    char pad0[4];
    UnkVirt_0022CAD0_R* r;
    char pad8[0xA8];
    u8 type;
    char padB1[0xF];
};
struct CC_hkpRigidBody {
    u8 raw[0x200];
    CC_hkpRigidBody(T85Desc_0022CAD0* d);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x2C);
        ((u16*)p)[2] = n;
        return p;
    }
};
class UnkVirt_0022CAD0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* a);
};
extern "C" void func_005D16F0(T85Desc_0022CAD0* d);
extern "C" void func_00214CB0(UnkVirt_0022CAD0* s, CC_hkpRigidBody* o);
extern "C" void func_005F4340(CC_hkpRigidBody* o);
extern "C" void func_000DCC90(void* s, const char* t);
extern "C" void func_00201C40(UnkVirt_0022CAD0* s, void* n);
extern "C" void func_000D2760(void* s, s32 f);
extern "C" void func_001ECFB0(void* m, UnkVirt_0022CAD0* s);
extern "C" void func_0022CAD0(UnkVirt_0022CAD0* self, UnkVirt_0022CAD0_R* r, void* a) {
    char name[0x10];
    T85Desc_0022CAD0 d;
    func_005D16F0(&d);
    d.type = 7;
    d.r = r;
    CC_hkpRigidBody* o = new CC_hkpRigidBody(&d);
    if (r->h4 != 0) {
        if (--r->h6 == 0) delete r;
    }
    func_00214CB0(self, o);
    func_005F4340(o);
    self->v3(a);
    func_000DCC90(name, D_007C6280);
    func_00201C40(self, name);
    func_000D2760(name, -1);
    func_001ECFB0(D_00872F48, self);
}
