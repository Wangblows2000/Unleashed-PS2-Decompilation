#include "common.h"
struct H { char pad[4]; s16 sz; };
struct Q { f32 x, y, z, w; Q(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct V4 { f32 d[4]; };
struct R16 { char b[16]; };
struct V3 { f32 x, y, z, w; V3() {} V3(char* p) { f32 c = *(f32*)(p + 8); f32 b = *(f32*)(p + 4); f32 a = *(f32*)p; x = a; y = b; z = c; w = 0; } };
struct Q4 { f32 a, b, c, d; Q4() {} Q4(char* p) { f32 e = *(f32*)(p + 12); f32 c1 = *(f32*)(p + 8); f32 b1 = *(f32*)(p + 4); f32 a1 = *(f32*)p; a = a1; b = b1; c = c1; d = e; } };
struct Lo { char a0[4]; void* p; char a1[8]; V3 f; Q4 g; char a2[0x80]; char c; char a3[0xF]; };
extern "C" void func_00517E30(void*, void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0(void* s) { func_00517E30(this, s); } virtual ~C_0084A2C0() {} };
class O { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
extern void* D_00872F58;
extern void* D_00872F48;
extern void* D_00872FA0;
extern "C" f32 D_008711E0;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpBoxShape_Construct(f32 f, H* o, Q* q);
extern "C" void func_005D16F0(void*);
extern "C" void* hkpRigidBody_Construct(H* o, void* s);
extern "C" void* func_000D6BD0(int);
extern "C" void* CRigidBody_Construct2(void*, void*, void*);
extern "C" void func_001FA0A0(void*);
extern "C" void func_00516E40(R16*, void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_001ECFB0(void*, void*);
extern "C" void func_003C2E40(char* t) {
    Q q(0.5f * *(f32*)(t + 0x1BC), 0.5f * *(f32*)(t + 0x1C0), 0.5f * *(f32*)(t + 0x1C4), 0.0f);
    H* p = func_00552A30(D_00872F58, 0x30, 0x26);
    p->sz = 0x30;
    if (p) p = (H*)hkpBoxShape_Construct(D_008711E0, p, &q);
    *(void**)(t + 0x1D4) = p;
    Lo lo;
    func_005D16F0(&lo);
    lo.c = 7;
    lo.p = *(void**)(t + 0x1D4);
    lo.f = V3(t + 0x178);
    lo.g = Q4(t + 0x184);
    H* p2 = func_00552A30(D_00872F58, 0x200, 0x2C);
    p2->sz = 0x200;
    if (p2) p2 = (H*)hkpRigidBody_Construct(p2, &lo);
    *(void**)(t + 0x1D0) = p2;
    char* o = (char*)func_000D6BD0(0xD0);
    if (o) {
        char* m = t;
        if (t) m = t + 0x20;
        o = (char*)CRigidBody_Construct2(o, m, *(void**)(t + 0x1D0));
    }
    *(void**)(t + 0x1CC) = o;
    ((O*)o)->v3(D_00872FA0);
    char u[0x40];
    func_001FA0A0(u);
    R16 r;
    func_00516E40(&r, t + 0x184);
    func_001F9E80(u, &r);
    {
        C_0084A2C0 v(t + 0x178);
        func_001FA0B0(u, &v);
    }
    func_002152F0(*(void**)(t + 0x1CC), u);
    func_001ECFB0(D_00872F48, *(void**)(t + 0x1CC));
}
