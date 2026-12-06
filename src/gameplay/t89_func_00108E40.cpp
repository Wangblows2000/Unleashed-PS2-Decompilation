#include "common.h"
extern "C" void func_005D16F0(void*);
struct Desc {
    s32 f0; s32 f4; char pad8[0x88]; f32 x; char pad94[8]; f32 y; f32 z; char padA4[0xC]; u8 bB0; char padB1[0x17];
    Desc() { func_005D16F0(this); }
};
struct A0 { char pad[0x20]; };
struct B2 { char b[4]; };
struct Obj : A0, B2 { char pad24[0xDC]; char m100[4]; char m104[8]; char m10C[4]; char m110[4]; };
class CC_CRigidBody_2 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32);
    CC_CRigidBody_2(B2*, void*);
    char pad[0xCC];
};
extern "C" void* func_00552A30(s32, s32, s32);
extern "C" void* hkpRigidBody_Construct(void*, Desc*);
extern "C" void func_00215630(CC_CRigidBody_2*, s32);
extern "C" void func_002153F0(CC_CRigidBody_2*, void*);
extern "C" void func_001ECFB0(s32, CC_CRigidBody_2*);
extern "C" void List_InsertPtr(void*, void*, void*, void*);
extern s32 D_00872F58;
extern s32 D_00872F94;
extern s32 D_00872F48;
extern char D_007C2DD0[];
extern "C" s32 func_00108E40(Obj* o, s32 k, f32 x, f32 y, f32 z) {
    void* r;
    CC_CRigidBody_2* q;
    s32 h1;
    void* t1;
    s32 h2;
    void* t2;
    Desc d;
    d.bB0 = 1;
    d.f4 = k;
    d.x = x;
    d.y = y;
    d.z = z;
    void* p = func_00552A30(D_00872F58, 0x200, 0x2C);
    *(s16*)((char*)p + 4) = 0x200;
    if (p) p = hkpRigidBody_Construct(p, &d);
    r = p;
    q = new CC_CRigidBody_2(o, r);
    func_00215630(q, 1);
    q->v3(D_00872F94);
    func_002153F0(q, D_007C2DD0);
    func_001ECFB0(D_00872F48, q);
    t1 = o->m104;
    List_InsertPtr(&h1, o->m100, &t1, &r);
    t2 = o->m110;
    List_InsertPtr(&h2, o->m10C, &t2, &q);
    return 1;
}
