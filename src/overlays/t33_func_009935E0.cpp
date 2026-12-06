#include "common.h"
class C_0086DC28 {
public:
    f32 x, y, z;
    virtual ~C_0086DC28() {}
};
extern "C" void func_000D6BF0(void*);
class CD_00992D80 { public: virtual ~CD_00992D80(); };
class CStateMachine_BossEggLancer_CState : public CD_00992D80 { public: virtual ~CStateMachine_BossEggLancer_CState() {} };
class BossEggLancer_CStateSpawn : public CStateMachine_BossEggLancer_CState {
public:
    char p0[0x80 - 0x4];
    C_0086DC28 m80;
    C_0086DC28 m90;
    char p1[0x10];
    C_0086DC28 mb0;
    C_0086DC28 mc0;
    C_0086DC28 md0;
    C_0086DC28 me0;
    char p2[0x10];
    C_0086DC28 m100;
    C_0086DC28 m110;
    virtual ~BossEggLancer_CStateSpawn();
    void operator delete(void* p) { func_000D6BF0(p); }
};
BossEggLancer_CStateSpawn::~BossEggLancer_CStateSpawn() {}
