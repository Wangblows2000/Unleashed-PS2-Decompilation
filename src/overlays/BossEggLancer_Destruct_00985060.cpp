#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_00987A70(void*, s32);
extern "C" void func_001EDFC0(void*, s32);
extern "C" void func_00988E30(void*, void*, s32, s32);
extern "C" void CVector_Destruct85(void*, s32);
extern "C" void func_009868E0(void*);
extern "C" void func_00997960(void*);
extern "C" void BossEggLancer_CNutsEventManager_Destruct_LANCER(void*, s32);
extern void* D_00872F48;
extern s32 D_008743C4;
extern s8 D_008743C0;
extern "C" u8 D_0099FD20[];
struct CVector_LANCER { f32 x, y, z; virtual ~CVector_LANCER() {} };
struct Y { char pad[0x10]; CVector_LANCER v; char pad2[0x20]; };
struct X { char pad[0x40]; Y y; };
struct CD_00984EC0 { virtual ~CD_00984EC0(); };
struct CStateMachine_BossEggLancer : CD_00984EC0 { virtual ~CStateMachine_BossEggLancer() {} };
struct CD_CSonicBossBatteryController { char pad[0x10]; ~CD_CSonicBossBatteryController(); };
struct CD_CSonicBossShotController { char pad[0x10]; ~CD_CSonicBossShotController(); };
struct CD_0099C760 { char pad[0x10]; ~CD_0099C760(); };
struct CD_00388DD0 { char pad[0x10]; ~CD_00388DD0(); };
struct CD_00992800 { char pad[0x10]; ~CD_00992800(); };
struct V5 { virtual void v0(); virtual void v1(); };
struct H { char pad[4]; u16 h4; };
struct B1 { char pad[0x1C];
    virtual ~B1(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
struct B2 { char pad[0x28]; virtual void w0(); };
struct CD_EnemyOpt : B1, B2 { ~CD_EnemyOpt(); };
class BossEggLancer : public CD_EnemyOpt {
public:
    char p4C[0x5A0 - 0x4C];
    char m5A0[0x990 - 0x5A0];
    u8 b990; char p991[3]; void* w994;
    char p998[0xA60 - 0x998];
    CStateMachine_BossEggLancer mA60; char pA64[0xAD0 - 0xA64];
    CVector_LANCER vAD0; char pAE0[0xB68 - 0xAE0];
    CD_CSonicBossBatteryController mB68; char pB78[0xBB0 - 0xB78];
    CD_CSonicBossShotController mBB0; char pBC0[0xC40 - 0xBC0];
    CD_0099C760 mC40; char pC50[0xCF0 - 0xC50];
    CVector_LANCER vCF0; char pD00[0xF70 - 0xD00];
    CD_00388DD0 mF70;
    X xF80; X x1000; X x1080;
    void* w1100; char p1104[0x1114 - 0x1104];
    char a1114[0x11A4 - 0x1114]; s32 w11A4; char p11A8[0x11BC - 0x11A8];
    H* a11BC[6]; char p11D4[0x11E0 - 0x11D4];
    CD_00992800 m11E0; char p11F0[0x1220 - 0x11F0];
    H* p1220;
    ~BossEggLancer();
    void operator delete(void* p) { func_000D6BF0(p); }
};
BossEggLancer::~BossEggLancer() {
    func_00987A70(this, 3);
    for (s32 i = 0; i < 6; i++) {
        if (a11BC[i]) {
            a11BC[i]->h4 |= 1;
            a11BC[i] = 0;
        }
    }
    func_001EDFC0(D_00872F48, 0);
    func_00988E30(this, a1114 + w11A4 * 12, 2, 0);
    if (w994) {
        CVector_Destruct85(w994, 1);
        w994 = 0;
    }
    func_009868E0(this);
    ((V5*)m5A0)->v1();
    if (b990) {
        if (D_008743C4 > 0) {
            if (--D_008743C4 == 0) {
                func_00997960(D_0099FD20);
                D_008743C0 = 0;
            }
            b990 = 0;
        }
    }
    if (p1220) p1220->h4 |= 1;
    if (w1100) {
        BossEggLancer_CNutsEventManager_Destruct_LANCER(w1100, 1);
        w1100 = 0;
    }
}
