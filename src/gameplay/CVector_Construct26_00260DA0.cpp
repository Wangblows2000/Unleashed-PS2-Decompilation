#include "common.h"
extern "C" u8 D_00851980[];
extern "C" u8 D_0084FA40[];
extern "C" u8 D_0084A2C0[];
class CStateMachine_CPlayerSpeedPosture2DCommon { public: virtual void v0(); virtual void v1(); virtual void v2(void*); };
extern "C" void func_00170040(void*);
extern "C" void CStateMachineBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" char* CVector_Construct26(char* self) {
    func_00170040(self);
    char* m = self + 0x60;
    *(void**)self = D_00851980;
    self[0x5C] = 0;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0084FA40;
    *(void**)(self + 0xCC) = D_0084A2C0;
    func_001F94C0(self + 0xC0);
    ((CStateMachine_CPlayerSpeedPosture2DCommon*)(self + 0x60))->v2(self);
    return self;
}
/* CVector_Construct26 was func_00260DA0 (address 0x00260DA0); evidence: analysis/naming/names.csv */
