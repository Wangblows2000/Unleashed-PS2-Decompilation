#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void* func_000E5540(void*, s32);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, s32);
extern "C" void func_00109F00(void*, s32, void*);
extern void* D_00872CD8;
extern s8 D_008743DC;
extern "C" u8 D_0099FFF0[];
extern "C" u8 D_009A00E0[];
extern void* D_00872D88;
extern s8 D_008743C8;
extern "C" u8 D_0099FD40[];
extern "C" u8 D_009A00F0[];
static inline void* Mgr3() {
    if (!D_00872CD8) {
        if (!D_008743DC) {
            TMainTask_Construct(D_0099FFF0);
            __register_global_object(D_0099FFF0, (void*)TMainTask_Destruct, D_009A00E0);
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
            __register_global_object(D_0099FD40, (void*)CMessageManager_Destruct, D_009A00F0);
            D_008743C8 = 1;
        }
        D_00872D88 = D_0099FD40;
    }
    return D_00872D88;
}
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
struct CVector_LANCER {
    f32 x, y, z;
    CVector_LANCER() { func_001F94C0(this); }
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" const M D_007C2DE0;
extern "C" const CVector_LANCER D_007C2DD0;
struct CO_000D2930_000D2850 { char pad[0x10]; CO_000D2930_000D2850(); ~CO_000D2930_000D2850(); };
struct CO_000DACB0_000DAD50 { char pad[0x10]; CO_000DACB0_000DAD50(); ~CO_000DACB0_000DAD50(); };
struct CO_000DA100_000DA130 { char pad[0x18]; CO_000DA100_000DA130(); ~CO_000DA100_000DA130(); };
struct D5 { virtual ~D5(); };
struct H { virtual ~H(); u16 h4; s16 h6; };
struct B1 { char pad[0x1C];
    virtual ~B1(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
struct B2 { char pad[0x28]; virtual void w0(); };
struct CC_CGameObject3D : B1, B2 { CC_CGameObject3D(void*); };
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void Vec3_Normalize(CVector_LANCER*);
extern "C" s32 func_00680488();
extern "C" double func_00689008(s32);
extern "C" double func_00688A58(double, double);
extern "C" double func_00688D68(double, double);
extern "C" f32 func_00689188(double);
extern "C" void func_001F94D0(CVector_LANCER*, f32);
extern "C" CVector_LANCER func_001F9D00(const M*);
extern "C" CVector_LANCER func_009865F0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_001F9D70(M*, const CVector_LANCER*);
class BossEggLancerRock : public CC_CGameObject3D {
public:
    u8 b4C[4]; u8 b50; char p51[3]; s32 w54; H* p58; D5* p5C;
    M m60; s32 wA0;
    CO_000D2930_000D2850 mA4; char pB4[0xD0 - 0xB4];
    CO_000DACB0_000DAD50 mD0; char pE0[0x210 - 0xE0];
    CO_000DA100_000DA130 m210; s32 w228; char p22C[4];
    CVector_LANCER v230; const M* w240; s32 w244; s32 w248; char p24C[4];
    CVector_LANCER v250; CVector_LANCER v260; CVector_LANCER v270; CVector_LANCER v280;
    s32 w290; s32 w294;
    BossEggLancerRock(const CVector_LANCER& p, const M* m, s32 a, s32 b, s32 c, const CVector_LANCER* q);
};
BossEggLancerRock::BossEggLancerRock(const CVector_LANCER& p, const M* m, s32 a, s32 b, s32 c, const CVector_LANCER* q)
    : CC_CGameObject3D(func_000E5540(Mgr3(), 7)), b50(0), w54(0), p58(0), p5C(0), m60(D_007C2DE0), wA0(0),
      w228(0), w240(m), w244(a), w248(b), v250(D_007C2DD0), v260(p), v270(D_007C2DD0), v280(D_007C2DD0), w290(c) {
    func_00109F00(Mgr4(), 1, (B2*)this);
    if (q) {
        func_00985EE0(v230, *q);
        func_00985EE0(v280, *q);
        Vec3_Normalize(&v280);
        double d;
        if (w290) {
            d = -0.1f;
        } else {
            d = func_00688D68(-func_00688A58(30.0, func_00689008(func_00680488() % 31)), 100.0);
        }
        func_001F94D0(&v280, func_00689188(d));
    } else {
        func_00985EE0(v230, CVector_LANCER(0.0f, 0.0f, 0.0f));
    }
    CVector_LANCER t = func_001F9D00(m);
    func_001F9D70(&m60, &func_009865F0(t, p));
}
