#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099C5C0[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            __register_global_object(D_0099C5D0, (void*)func_002AF400, D_0099C5C0);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    return D_00873234;
}
struct L {
    s32 u0; s32 u4; s32 u8; s32 uC; s32 u10; f32 x14, y18, z1C; s32 i20, i24, i28;
    L() { char* q = (char*)this; int n = 0x2C; if (q) { do { *q++ = 0; } while (--n); } }
};
struct M { u8 b[0x40]; };
struct CVector_DRAGOON { f32 x, y, z; virtual ~CVector_DRAGOON() {} };
struct H { char pad[4]; s16 sz; };
struct CC_00989530 { f32 x, y, z, w; CC_00989530(f32 a, f32 b, f32 c, f32 d); };
struct CO_00989500_00985050 { f32 x, y, z; u32 w; CO_00989500_00985050(f32 a, f32 b, f32 c); ~CO_00989500_00985050(); };
struct CO_0098B680_0098C4C0 { char pad[0xC]; CO_0098B680_0098C4C0(const char* s); ~CO_0098B680_0098C4C0(); };
struct CC_009894F0 { u8 b[0x40]; CC_009894F0(); };
struct CC_009894C0 { u8 b[0x10]; CC_009894C0(const void*); };
struct B16 { u8 b[0x10]; };
struct CC_001FE730 : B16 { CC_001FE730(s32); };
struct CC_001FE6E0 : B16 { CC_001FE6E0(); };
struct CC_001FE960 : B16 { CC_001FE960(s32); };
struct Q { f32 x, y, z, w; };
struct CC_hkpCapsuleShape;
struct CC_CCharacterProxy;
struct E { s32 w0; char name[0x20]; f32 f24, f28, f2C, f30, f34, f38, f3C; u8 p40[0x10]; s32 w50; };
struct S0 { u8 p0[0x20]; };
struct SB { u8 b[0x4D0 - 0x20]; };
struct S : S0, SB {
    M m4D0; u8 p510[0x530 - 0x510]; Q q530; u8 p540[0x594 - 0x540];
    void* p594; u8 p598[0x998 - 0x598]; s32 w998; u8 p99C[0xBA0 - 0x99C]; u8 uBA0[0xFEC - 0xBA0];
    s32 aFEC[2]; CC_hkpCapsuleShape* aFF4[2]; s32 aFFC[2]; CC_hkpCapsuleShape* p1004; CC_CCharacterProxy* p1008; u8 p100C[0x1080 - 0x100C];
    u8 u1080[4]; s32 u1084; L* u1088;
};
extern "C" void func_0098C600(void*, L*, s32, L*);
extern "C" char D_0099A2C0[];
extern "C" char D_0099A310[];
extern "C" char D_0099A320[];
extern "C" char D_0099A330[];
extern "C" char D_0099A340[];
extern "C" char D_0099A350[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DC0[];
extern "C" u8 D_007C2DE0[];
extern "C" u8 D_00999FA0[];
extern "C" E D_0099A010[];
extern void* D_00872FA4;
extern u8* D_00872CE8;
extern "C" void func_001FA490(void*, const void*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_0039CCF0(void*, const char*, M*, M*);
extern "C" void func_001F7BD0(S*, s32, s32);
extern "C" void* func_00989550(u32);
extern "C" void* func_000D6BD0(u32);
extern "C" s32 func_00989520();
struct CC_hkpCapsuleShape {
    u8 pad[0x40];
    CC_hkpCapsuleShape(const CC_00989530&, const CC_00989530&, f32);
    void* operator new(unsigned int n) { return func_00989550(n); }
};
struct CC_CCharacterProxy {
    u8 pad[0x1B0];
    CC_CCharacterProxy(SB*, CC_hkpCapsuleShape*, const void*, const void*, void*, s32);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_00213000(void*, f32);
extern "C" void func_002115A0(void*, const CO_00989500_00985050&);
extern "C" void func_00211700(void*, const void*);
extern "C" CVector_DRAGOON func_001F9D00(const M*);
extern "C" void func_0023AD20(S*);
extern "C" void func_00989490(CC_009894F0*, const void*);
extern "C" void func_00989460(CC_009894C0*, const void*);
extern "C" void func_00985630(S*, E*, CC_009894F0*);
extern "C" s32 func_001FEE70(const B16&, const B16&);
extern "C" s32 func_0023AD70(S*, const CO_0098B680_0098C4C0&, CC_hkpCapsuleShape*, s32, CC_009894F0*);
extern "C" void func_0023B100(S*, s32, s32, s32);
extern "C" void func_0023B0A0(S*, s32);
extern "C" void func_00987610(S*, s32, s32);
extern "C" void func_0098E510(S*);
extern "C" void func_001F80B0(S*);
extern "C" void func_00989980(S*, s32, s32, f32);
extern "C" void func_00989590(S*, s32, s32, s32, void*);
extern "C" void func_00994750(s32);
extern "C" void func_001F8AC0(Q*, const void*, s32);
static inline void attach(S* s, char* name, s32 id) {
    M m;
    if (s->p594 == 0 || !func_00681890(name, D_0099A2C0) || !func_0039CCF0(s->p594, name, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    L l;
    l.u0 = (s32)name;
    l.uC = func_002AF780(mgr(), id, &m, 0, 0);
    l.u10 = id;
    l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
    l.i20 = 0; l.i24 = 0; l.i28 = 0;
    func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
}
static inline void setupParts(S* s) {
    CC_009894F0 m2;
    CC_009894C0 v(D_007C2DC0);
    E* e = D_0099A010;
    for (u32 i = 0; i < 2; i++, e++) {
        func_00989490(&m2, D_007C2DE0);
        func_00989460(&v, D_007C2DC0);
        func_00985630(s, e, &m2);
        s32 q;
        if (e->w50) q = func_001FEE70(CC_001FE730(0x23), CC_001FE6E0());
        else q = func_001FEE70(CC_001FE730(0x12), CC_001FE960(0x10));
        CC_00989530 lo(e->f24, e->f28, e->f2C, 0.0f);
        CC_00989530 hi(e->f30, e->f34, e->f38, 0.0f);
        s->aFF4[e->w0] = new CC_hkpCapsuleShape(lo, hi, e->f3C);
        s->aFEC[e->w0] = func_0023AD70(s, CO_0098B680_0098C4C0(e->name), s->aFF4[e->w0], q, &m2);
        func_0023B100(s, 1, s->aFEC[e->w0], 0);
        s->aFFC[e->w0] = 1;
    }
}
extern "C" void func_00988A30(S* s) {
    func_001F7BD0(s, 2, 0x10003E8);
    s->p1004 = new CC_hkpCapsuleShape(CC_00989530(0.0f, 0.0f, 0.0f, 0.0f), CC_00989530(0.0f, 1.0f, 0.0f, 0.0f), 0.01f);
    void* g = D_00872FA4;
    CC_CCharacterProxy* p = new CC_CCharacterProxy(s, s->p1004, D_007C2DD0, D_007C2DC0, g, func_00989520());
    s->p1008 = p;
    func_00213000(p, 0.1f);
    func_002115A0(s->p1008, CO_00989500_00985050(0.0f, 0.0f, 0.0f));
    func_00211700(s->p1008, D_007C2DC0);
    { CVector_DRAGOON fwd = func_001F9D00(&s->m4D0); }
    func_0023AD20(s);
    setupParts(s);
    Q r;
    func_0023B0A0(s, 1);
    func_00987610(s, 0, 0);
    func_0098E510(s);
    func_001F80B0(s);
    func_00989980(s, 0, 1, 0.0f);
    func_00989980(s, 1, 1, 0.0f);
    {
    M m;
    if (s->p594 == 0 || !func_00681890(D_0099A310, D_0099A2C0) || !func_0039CCF0(s->p594, D_0099A310, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    L l;
    l.u0 = (s32)D_0099A310;
    l.uC = func_002AF780(mgr(), 0xC7, &m, 0, 0);
    l.u10 = 0xC7;
    l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
    l.i20 = 0; l.i24 = 0; l.i28 = 0;
    func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    {
    M m;
    if (s->p594 == 0 || !func_00681890(D_0099A320, D_0099A2C0) || !func_0039CCF0(s->p594, D_0099A320, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    L l;
    l.u0 = (s32)D_0099A320;
    l.uC = func_002AF780(mgr(), 0xB9, &m, 0, 0);
    l.u10 = 0xB9;
    l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
    l.i20 = 0; l.i24 = 0; l.i28 = 0;
    func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    {
    M m;
    if (s->p594 == 0 || !func_00681890(D_0099A330, D_0099A2C0) || !func_0039CCF0(s->p594, D_0099A330, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    L l;
    l.u0 = (s32)D_0099A330;
    l.uC = func_002AF780(mgr(), 0xB9, &m, 0, 0);
    l.u10 = 0xB9;
    l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
    l.i20 = 0; l.i24 = 0; l.i28 = 0;
    func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    {
    M m;
    if (s->p594 == 0 || !func_00681890(D_0099A340, D_0099A2C0) || !func_0039CCF0(s->p594, D_0099A340, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    L l;
    l.u0 = (s32)D_0099A340;
    l.uC = func_002AF780(mgr(), 0xBE, &m, 0, 0);
    l.u10 = 0xBE;
    l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
    l.i20 = 0; l.i24 = 0; l.i28 = 0;
    func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    {
    M m;
    if (s->p594 == 0 || !func_00681890(D_0099A350, D_0099A2C0) || !func_0039CCF0(s->p594, D_0099A350, &m, &s->m4D0)) {
        func_001FA490(&m, &s->m4D0);
    }
    L l;
    l.u0 = (s32)D_0099A350;
    l.uC = func_002AF780(mgr(), 0xBF, &m, 0, 0);
    l.u10 = 0xBF;
    l.x14 = 0.0f; l.y18 = 0.0f; l.z1C = 0.0f;
    l.i20 = 0; l.i24 = 0; l.i28 = 0;
    func_0098C600(s->u1080, &s->u1088[s->u1084], 1, &l);
    }
    func_00989590(s, 0x1B24AE, 3, 7, s->uBA0);
    if (*(s16*)(D_00872CE8 + 0x6E)) func_00994750(s->w998);
    func_001F8AC0(&r, D_00999FA0, -0x3FFF);
    s->q530 = r;
}
