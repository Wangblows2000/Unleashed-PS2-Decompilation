#include "common.h"
extern "C" void func_000D6BF0(void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
struct CD_00983B80 {
    f32 x; f32 y; f32 z;
    virtual ~CD_00983B80();
};
struct A1 {
    char pad[0x1C];
    virtual ~A1();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
struct A2 { char pad[0x28]; virtual void b0(); };
struct V5A0 { virtual void v0(); virtual void v1(); char pad[0xC]; };
class CD_EnemyOpt : public A1, public A2 {
public:
    char p4C[0x5A0 - 0x4C];
    V5A0 m5A0;
    char p5B0[0x990 - 0x5B0];
    u8 u990;
    char p991[0xA10 - 0x991];
    ~CD_EnemyOpt();
};
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
struct RB { virtual ~RB(); };
struct R : public RB { u16 a; s16 c; };
struct V { virtual ~V(); };
struct CD_0029BB80 { char pad[0x80]; ~CD_0029BB80(); };
class CD_002A34F0 { public: char pad[8]; virtual ~CD_002A34F0(); };
class CNutsDarkGaiaThonicParam : public CD_002A34F0 {
public:
    char p0C[4];
    CVector_KEEPER v10;
    CD_00983B80 arr[2];
    virtual ~CNutsDarkGaiaThonicParam() {}
};
struct CD_CVector_56 { char pad[0x90]; ~CD_CVector_56(); };
struct S11C0 { char pad[0x20]; CVector_KEEPER v; };
struct E1128 { s32 flag; R* p; };
struct E12A0 { s32 id; s32 b; };
class CD_NNMotionObject { public: virtual ~CD_NNMotionObject(); virtual void v1(); char pad[0x14C]; };
class CD_NNOptMotionObject { public: virtual ~CD_NNOptMotionObject(); virtual void v1(); char pad[0x14C]; };
struct CD_NNTexList { char pad[0x10]; ~CD_NNTexList(); };
extern "C" void func_000DA190(CD_NNTexList*);
extern "C" void func_000D6C10(void*);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" s32 func_002AF860(void*, s32);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
extern "C" s32 D_008744B4;
extern "C" s8 D_008744B0;
extern "C" u8 D_0099F510[];
extern "C" void func_00992E20(void*);
static inline void rel(R* p) {
    if (p->a != 0) {
        if (--p->c == 0) delete p;
    }
}
class BossDarkGaiaThonic : public CD_EnemyOpt {
public:
    CD_0029BB80 mA10;
    CNutsDarkGaiaThonicParam mA90;
    char pAD0[0xD20 - 0xAD0];
    CVector_KEEPER vD20;
    CVector_KEEPER vD30;
    CVector_KEEPER vD40;
    CVector_KEEPER vD50;
    char pD60[0x10];
    CVector_KEEPER vD70;
    CVector_KEEPER vD80;
    CVector_KEEPER vD90;
    char pDA0[0x20];
    CD_CVector_56 aDC0[4];
    char p1000[0x50];
    CVector_KEEPER v1050;
    CVector_KEEPER v1060;
    CD_CVector_56 m1070;
    char p1100[0x28];
    E1128 a1128[9];
    R* m1170;
    V* m1174;
    char p1178[8];
    CVector_KEEPER v1180;
    CVector_KEEPER v1190;
    char p11A0[0x20];
    S11C0 m11C0;
    char p11F0[0x10];
    CVector_KEEPER v1200;
    char p1210[0x24];
    R* m1234;
    char p1238[0x14];
    void* m124C;
    CVector_KEEPER v1250;
    CVector_KEEPER v1260;
    CVector_KEEPER v1270;
    char p1280[0x18];
    UnkSharedPtr m1298;
    E12A0 a12A0[10];
    char p12F0[0x10];
    CD_NNMotionObject m1300;
    CD_NNOptMotionObject m1450;
    CD_NNTexList m15A0;
    virtual ~BossDarkGaiaThonic();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
BossDarkGaiaThonic::~BossDarkGaiaThonic() {
    for (u32 i = 0; i < 10; i++) {
        if (func_002AF860(FxMgr(), a12A0[i].id)) {
            func_002AFBD0(FxMgr(), a12A0[i].id);
            a12A0[i].id = -1;
            a12A0[i].b = 0;
        }
    }
    for (u32 j = 0; j < 9; j++) {
        E1128* e = &a1128[j];
        if (e->flag) {
            e->flag = 0;
            e->p->a |= 1;
        }
    }
    if (m1234) {
        rel(m1234);
        m1234 = 0;
    }
    if (m1174) {
        if (m1170) {
            rel(m1170);
            m1170 = 0;
        }
        delete m1174;
        m1174 = 0;
    }
    if (m124C) {
        func_000D6C10(m124C);
        m124C = 0;
    }
    func_000DA190(&m15A0);
    m1450.v1();
    m1300.v1();
    m5A0.v1();
    if (u990) {
        if (D_008744B4 > 0) {
            if (--D_008744B4 == 0) {
                func_00992E20(D_0099F510);
                D_008744B0 = 0;
            }
            u990 = 0;
        }
    }
}
