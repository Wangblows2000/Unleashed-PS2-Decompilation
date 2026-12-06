#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000D6BF0(void*);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" void func_001ECFC0(void*, void*);
extern "C" void func_000DA190(void*);
extern "C" void func_00997960(void*);
extern void* D_00872F48;
extern s32 D_008743FC;
extern s8 D_008743F8;
extern "C" u8 D_009A00D0[];
struct M2 { u8 b0; char p1[3]; void* p4; };
extern M2* D_00873264;
extern s8 D_008743D0;
extern "C" u8 D_0099FDB0[];
extern "C" u8 D_009A0100[];
static inline M2* Mgr2() {
    if (!D_00873264) {
        if (!D_008743D0) {
            func_002C2510(D_0099FDB0);
            __register_global_object(D_0099FDB0, (void*)func_002C2570, D_009A0100);
            D_008743D0 = 1;
        }
        D_00873264 = (M2*)D_0099FDB0;
    }
    return D_00873264;
}
struct CVector_LANCER { f32 x, y, z; virtual ~CVector_LANCER() {} };
struct CD_NNTexList { char pad[0x20]; ~CD_NNTexList(); };
struct CD_NNMotionObject { char pad[0x10]; ~CD_NNMotionObject(); };
struct CD_DisplayerBase { char pad[0x10]; ~CD_DisplayerBase(); };
struct V5 { virtual void v0(); virtual void v1(); };
struct D5 { virtual ~D5(); };
struct H { virtual ~H(); u16 h4; s16 h6; };
struct B1 { char pad[0x1C];
    virtual ~B1(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
struct B2 { char pad[0x28]; virtual void w0(); };
struct CD_CGameObject3D : B1, B2 { ~CD_CGameObject3D(); };
static inline void rel(H* p) {
    if (p->h4) {
        if (--p->h6 == 0) delete p;
    }
}
class BossEggLancerRock : public CD_CGameObject3D {
public:
    u8 b4C; char p4D[3]; u8 b50; char p51[7]; H* p58; D5* p5C;
    char p60[0xA4 - 0x60];
    CD_DisplayerBase mA4; char pB4[0xD0 - 0xB4];
    CD_NNMotionObject mD0; char pE0[0x210 - 0xE0];
    CD_NNTexList m210;
    CVector_LANCER v230; char p240[0x250 - 0x240];
    CVector_LANCER v250; CVector_LANCER v260; CVector_LANCER v270; CVector_LANCER v280;
    char p290[4]; s32 w294;
    ~BossEggLancerRock();
    void operator delete(void* p) { func_000D6BF0(p); }
};
BossEggLancerRock::~BossEggLancerRock() {
    s32 h = w294;
    if (h != -1) {
        M2* m = Mgr2();
        if (m && m->b0 && m->p4) func_002C5000(m->p4, h, -1, -1);
    }
    if (p5C) {
        func_001ECFC0(D_00872F48, p5C);
        delete p5C;
    }
    if (p58) {
        rel(p58);
        p58 = 0;
    }
    if (p58) rel(p58);
    func_000DA190(&m210);
    ((V5*)&mD0)->v1();
    if (b50) {
        if (D_008743FC > 0) {
            if (--D_008743FC == 0) {
                func_00997960(D_009A00D0);
                D_008743F8 = 0;
            }
            b50 = 0;
        }
    }
}
