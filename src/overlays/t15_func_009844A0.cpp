#include "common.h"
struct U { u8 p0[4]; s16 h4; };
struct Q { u8 b[16]; };
struct V4 { f32 x, y, z, w; };
struct CC_005D16F0 { u8 p0[4]; void* w4; u8 p8[0xA8]; u8 bB0; CC_005D16F0(); };
struct S1 { u8 p[0x20]; };
struct B2 { u8 q[0x4B0]; };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_CRigidBody_2 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*);
    u8 pad[0xCC];
    CC_CRigidBody_2(B2*, void*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S : S1, B2 { u8 u4D0[0xBB0 - 0x4D0]; void* wBB0; void* wBB4[5]; CC_CRigidBody_2* wBC8[5]; };
extern "C" void* D_00872F58;
extern "C" void* D_00872F48;
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpCapsuleShape_Construct(void*, V4*, V4*, f32);
extern "C" void* hkpRigidBody_Construct(void*, CC_005D16F0*);
extern "C" void func_00215630(CC_CRigidBody_2*, s32);
extern "C" void* func_001FE7A0(Q*, s32, s32);
extern "C" void* func_001FE6E0(Q*);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void func_002152F0(CC_CRigidBody_2*, void*);
extern "C" void func_001ECFB0(void*, CC_CRigidBody_2*);
extern "C" void func_00984640(S*);
extern "C" void func_009844A0(S* s) {
    CC_005D16F0 p;
    U* u = (U*)func_00552A30(D_00872F58, 0x40, 0x26);
    u->h4 = 0x40;
    void* r = u;
    if (u) {
        V4 a;
        V4 b;
        a.x = 0.0f;
        a.y = 1.2f;
        a.z = 0.0f;
        a.w = 0.0f;
        b.x = 0.0f;
        b.y = -1.2f;
        b.z = 0.0f;
        b.w = 0.0f;
        r = hkpCapsuleShape_Construct(u, &b, &a, 2.8f);
    }
    s->wBB0 = r;
    p.bB0 = 6;
    p.w4 = s->wBB0;
    for (u32 i = 0; i < 5; i++) {
        U* m = (U*)func_00552A30(D_00872F58, 0x200, 0x2C);
        m->h4 = 0x200;
        void* t = m;
        if (m) t = hkpRigidBody_Construct(m, &p);
        s->wBB4[i] = t;
        s->wBC8[i] = new CC_CRigidBody_2(s, s->wBB4[i]);
        func_00215630(s->wBC8[i], 1);
        Q qa;
        Q qb;
        s->wBC8[i]->v3(func_001FEE70(func_001FE7A0(&qa, 0x23, 8), func_001FE6E0(&qb)));
        func_002152F0(s->wBC8[i], s->u4D0);
        func_001ECFB0(D_00872F48, s->wBC8[i]);
    }
    func_00984640(s);
}
