#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
class RCB { public: virtual ~RCB(); };
class RC : public RCB { public: u16 h4; s16 h6; };
class CD_003221C0 { public: u8 b[4]; ~CD_003221C0(); };
class M5A0 { public: virtual void a0(); virtual void a1(); };
class CD_NNOptMotionObject { public: virtual void a0(); virtual void a1(); virtual ~CD_NNOptMotionObject(); u8 pad[0x14C]; };
class CD_NNTexList { public: u8 b[0x38]; ~CD_NNTexList(); };
class CD_00991BA0 { public: u8 b[0x20]; ~CD_00991BA0(); };
class CD_002A34F0 { public: char pad[8]; virtual ~CD_002A34F0(); char pad2[0x14]; };
struct W20 { CVector_PHOENIX c; };
class CNutsPhoenixParam : public CD_002A34F0 {
public:
    W20 d20; u8 p30[0x10]; CD_00991BA0 d40[6]; u8 pE00[0x230 - 0x100];
    virtual ~CNutsPhoenixParam() {}
};
struct SBE0 { u8 pad[0x20]; CVector_PHOENIX c; };
class B1 {
public:
    char b1pad[0x1C];
    virtual ~B1(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
class B2 {
public:
    char b2pad[0x28];
    virtual void w0();
};
class CD_EnemyOpt : public B1, public B2 {
public:
    char p0[0x594 - 0x4C]; s32 u594; u8 p598[8]; M5A0 m5A0; u8 p5A4[0x990 - 0x5A4]; u8 u990; u8 p991[0x9A0 - 0x991];
    ~CD_EnemyOpt();
};
class BossPhoenix : public CD_EnemyOpt {
public:
    CVector_PHOENIX m9A0; u8 p9B0[0xA18 - 0x9B0]; CD_003221C0* uA18[4]; u8 pA28[8];
    CVector_PHOENIX mA30; u8 pA40[0xAB0 - 0xA40]; RC* uAB0[7]; u8 pACC[0xAE0 - 0xACC];
    CVector_PHOENIX mAE0, mAF0, mB00, mB10, mB20; u8 pB30[0x10]; CVector_PHOENIX mB40, mB50, mB60;
    u8 pB70[0xBE0 - 0xB70]; SBE0 mBE0; u8 pC10[0xCA0 - 0xC10];
    CVector_PHOENIX mCA0, mCB0, mCC0; u8 pCD0[0x30]; CNutsPhoenixParam mD00;
    CVector_PHOENIX mF30, mF40, mF50, mF60; u8 pF70[0x10]; CD_NNOptMotionObject mF80; s32 u10D0; CD_NNTexList m10D4;
    RC* u110C; void* u1110; RCB* u1114;
    virtual ~BossPhoenix();
};
extern void* D_00872F48;
extern s32 D_008742E0;
extern s8 D_008742DC;
extern "C" u8 D_009A00C0[];
extern "C" void func_003221C0(CD_003221C0*, s32);
extern "C" void func_001ECFC0(void*, RCB*);
extern "C" void func_005F4340(void*);
extern "C" void func_009907A0(BossPhoenix*);
extern "C" void func_000DA190(CD_NNTexList*);
extern "C" void func_00985BC0(void*);
static inline void Release(RC*& p) {
    RC* o = p;
    if (o) {
        if (o->h4 && --o->h6 == 0) delete o;
        p = 0;
    }
}
template <class T> static inline void SafeDelete(T*& p) {
    if (p) { delete p; p = 0; }
}
BossPhoenix::~BossPhoenix() {
    for (u32 i = 0; i < 4; i++) {
        CD_003221C0*& p = uA18[i];
        if (p) { func_003221C0(p, 1); p = 0; }
    }
    for (u32 i = 0; i < 7; i++) Release(uAB0[i]);
    Release(u110C);
    if (u1114) { func_001ECFC0(D_00872F48, u1114); SafeDelete(u1114); }
    if (u1110) func_005F4340(u1110);
    func_009907A0(this);
    m5A0.a1();
    mF80.a1();
    func_000DA190(&m10D4);
    u10D0 = 0;
    u594 = 0;
    if (u990) {
        if (D_008742E0 > 0) {
            if (--D_008742E0 == 0) {
                func_00985BC0(D_009A00C0);
                D_008742DC = 0;
            }
            u990 = 0;
        }
    }
}
