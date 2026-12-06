#include "common.h"
extern "C" void func_001F94C0(void* v);
class CVector_ENM_NIGH { public: f32 x, y, z; CVector_ENM_NIGH() { func_001F94C0(this); } virtual ~CVector_ENM_NIGH() {} };
class CC_008DD340 { public: CC_008DD340(); virtual void v0(); s32 a; };
class CC_008DD360 { public: CC_008DD360(); char pad[8]; };
class CStateSleep : public CC_008DD340 { public: CStateSleep() {} virtual void v0(); char pad[0x4]; };
class CStateIdle : public CC_008DD340 { public: CStateIdle() {} virtual void v0(); char pad[0x14]; };
class CStateOutOfSight : public CC_008DD340 { public: CStateOutOfSight() {} virtual void v0(); char pad[0x8]; CVector_ENM_NIGH v; };
class CStateLooking : public CC_008DD340 { public: CStateLooking() {} virtual void v0(); };
class CStateSpawn : public CC_008DD340 { public: CStateSpawn() {} virtual void v0(); };
class CStateCreepOut : public CC_008DD340 { public: CStateCreepOut() {} virtual void v0(); char pad[0x4]; };
class CStateChase : public CC_008DD340 { public: CStateChase() {} virtual void v0(); };
class CStateRunning : public CC_008DD340 { public: CStateRunning() {} virtual void v0(); };
class CStateAttack : public CC_008DD340 { public: CStateAttack() {} virtual void v0(); char pad[0xC]; };
class CStateDamage : public CC_008DD340 { public: CStateDamage() {} virtual void v0(); char pad[0x8]; CVector_ENM_NIGH v; };
class CStatePiyori : public CC_008DD340 { public: CStatePiyori() {} virtual void v0(); char pad[0x4]; };
class CStateJoy : public CC_008DD340 { public: CStateJoy() {} virtual void v0(); };
class CStateGuard : public CC_008DD340 { public: CStateGuard() {} virtual void v0(); };
class CStateRunaway : public CC_008DD340 { public: CStateRunaway() {} virtual void v0(); char pad[0x8]; };
class CStateFormation : public CC_008DD340 { public: CStateFormation() {} virtual void v0(); char pad[0x18]; };
class CStateDeath : public CC_008DD340 { public: CStateDeath() {} virtual void v0(); char pad[0x4]; };
class CStateCatched : public CC_008DD340 { public: CStateCatched() {} virtual void v0(); };
class CStateReleased : public CC_008DD340 { public: CStateReleased() {} virtual void v0(); };
class CStateOrder : public CC_008DD340 { public: CStateOrder() {} virtual void v0(); char pad[0x4]; };
class CStateEscape : public CC_008DD340 { public: CStateEscape() {} virtual void v0(); char pad[0x8]; };
class CStateReactiveArmor : public CC_008DD340 { public: CStateReactiveArmor() {} virtual void v0(); };
class X_008DCF40 : public CC_008DD360 {
public:
    X_008DCF40();
    CStateSleep m8;
    CStateIdle m14;
    CStateOutOfSight m30;
    CStateLooking m50;
    CStateSpawn m58;
    CStateCreepOut m60;
    CStateChase m6C;
    CStateRunning m74;
    CStateAttack m7C;
    CStateDamage m90;
    CStatePiyori mB0;
    CStateJoy mBC;
    CStateGuard mC4;
    CStateRunaway mCC;
    CStateFormation mDC;
    CStateDeath mFC;
    CStateCatched m108;
    CStateReleased m110;
    CStateOrder m118;
    CStateEscape m124;
    CStateReactiveArmor m134;
    s32 f13C;
    s32 f140;
};
X_008DCF40::X_008DCF40() {
    f13C = 0x15;
    f140 = 0;
}
