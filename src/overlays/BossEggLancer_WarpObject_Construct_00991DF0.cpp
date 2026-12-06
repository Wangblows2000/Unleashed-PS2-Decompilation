#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void* func_000E5540(void*, s32);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, s32);
extern "C" void func_00109ED0(void*, void*);
extern void* D_00872CD8;
extern s8 D_008743DC;
extern "C" u8 D_0099FFF0[];
extern "C" u8 D_0099FFE0[];
extern void* D_00872D88;
extern s8 D_008743C8;
extern "C" u8 D_0099FD40[];
extern "C" u8 D_0099FD30[];
static inline void* Mgr3() {
    if (!D_00872CD8) {
        if (!D_008743DC) {
            TMainTask_Construct(D_0099FFF0);
            __register_global_object(D_0099FFF0, (void*)TMainTask_Destruct, D_0099FFE0);
            D_008743DC = 1;
        }
        D_00872CD8 = D_0099FFF0;
    }
    return D_00872CD8;
}
static inline void* Mgr4() {
    if (!D_00872D88) {
        if (!D_008743C8) {
            CMessageManager_Construct(D_0099FD40);
            __register_global_object(D_0099FD40, (void*)CMessageManager_Destruct, D_0099FD30);
            D_008743C8 = 1;
        }
        D_00872D88 = D_0099FD40;
    }
    return D_00872D88;
}
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
struct CVector_LANCER {
    f32 x, y, z;
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
struct Q { f32 x, y, z; s32 w; };
extern "C" const M D_007C2DE0;
extern "C" const CVector_LANCER D_007C2DD0;
extern "C" u8 D_0099DA00[];
extern void* D_00872F58;
extern s32 D_00872FA4;
struct Bp {
    f32 a, b, c, d; CVector_LANCER v; u8 f; char pad[3]; f32 k0, k1, k2; s32 n0; s32 n1;
    Bp() : a(0.0f), b(0.0f), c(0.0f), d(0.0f), v(D_007C2DD0), f(1), k0(0.15f), k1(0.15f), k2(0.03f), n0(0), n1(7) {}
};
struct Ap {
    s32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9, w10, w11, w12, w13; f32 s; f32 t; Bp b;
    Ap() : w0(0), w1(0), w2(0), w3(0), w4(0), w5(0), w6(0), w7(0), w8(0), w9(0), w10(0), w11(0), w12(0), w13(0), s(1.0f), t(10.0f) {}
};
extern "C" void* func_00552A30(void*, u32, s32);
struct CC_hkpBoxShape {
    char pad[0x30];
    CC_hkpBoxShape(f32, const Q&);
    void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 0x26); *(u16*)((char*)p + 4) = n; return p; }
};
struct CO_00993B40_009968C0 { char pad[0x10]; CO_00993B40_009968C0(const u8*); ~CO_00993B40_009968C0(); };
struct B1 { char pad[0x1C];
    virtual ~B1(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
struct B2 { char pad[0x28]; virtual void w0(); };
struct CC_CGameObject3D : B1, B2 { CC_CGameObject3D(void*); };
extern "C" void func_001F9D70(M*, const CVector_LANCER*);
extern "C" void func_001FA070(M*, const CVector_LANCER*);
class BossEggLancer_WarpObject;
extern "C" void func_0023AD20(BossEggLancer_WarpObject*);
extern "C" s32 func_0023AD70(BossEggLancer_WarpObject*, const CO_00993B40_009968C0&, CC_hkpBoxShape*, s32, M*);
extern "C" void func_0023B100(BossEggLancer_WarpObject*, s32, s32, s32);
extern "C" void func_0023B0A0(BossEggLancer_WarpObject*, s32);
class BossEggLancer_WarpObject : public CC_CGameObject3D {
public:
    u8 b4C[4]; u8 b50; char p51[0x60 - 0x51];
    M m60; CVector_LANCER vA0;
    CC_hkpBoxShape* wB0; s32 wB4; s32 wB8; s32 wBC; s32 wC0; char pC4[0xC];
    CVector_LANCER vD0; f32 fE0; s32 wE4; char pE8[8];
    Ap aF0;
    void setup(const CVector_LANCER& p, f32 a, f32 b) {
        Q l;
        l.x = a; l.y = b; l.z = a; l.w = 0;
        M m(D_007C2DE0);
        func_001F9D70(&m60, &p);
        func_001FA070(&m60, &CVector_LANCER(a, b, a));
        wB0 = new CC_hkpBoxShape(0.05f, l);
    }
    BossEggLancer_WarpObject(const CVector_LANCER& p, const CVector_LANCER& q, f32 a, f32 b, f32 c);
};
BossEggLancer_WarpObject::BossEggLancer_WarpObject(const CVector_LANCER& p, const CVector_LANCER& q, f32 a, f32 b, f32 c)
    : CC_CGameObject3D(func_000E5540(Mgr3(), 7)), b50(0), m60(D_007C2DE0), vA0(p),
      wB0(0), wB4(0), wB8(0), wBC(0), wC0(1), vD0(q), fE0(c), wE4(0) {
    func_00109ED0(Mgr4(), (B2*)this);
    setup(p, a, b);
    func_0023AD20(this);
    {
        CO_00993B40_009968C0 n(D_0099DA00);
        wB4 = func_0023AD70(this, n, wB0, D_00872FA4, &m60);
    }
    func_0023B100(this, 1, wB4, 0);
    func_0023B0A0(this, 1);
}
