#include "common.h"
class CVector_LANCER {
public:
    f32 x, y, z;
    virtual ~CVector_LANCER() {}
};
extern "C" void func_000D6BF0(void*);
class CD_00992D80 { public: virtual ~CD_00992D80(); };
class CStateMachine_BossEggLancer_CState : public CD_00992D80 { public: virtual ~CStateMachine_BossEggLancer_CState() {} };
class BossEggLancer_CStateSpawn : public CStateMachine_BossEggLancer_CState {
public:
    char p0[0x80 - 0x4];
    CVector_LANCER m80;
    CVector_LANCER m90;
    char p1[0x10];
    CVector_LANCER mb0;
    CVector_LANCER mc0;
    CVector_LANCER md0;
    CVector_LANCER me0;
    char p2[0x10];
    CVector_LANCER m100;
    CVector_LANCER m110;
    virtual ~BossEggLancer_CStateSpawn();
    void operator delete(void* p) { func_000D6BF0(p); }
};
BossEggLancer_CStateSpawn::~BossEggLancer_CStateSpawn() {}
