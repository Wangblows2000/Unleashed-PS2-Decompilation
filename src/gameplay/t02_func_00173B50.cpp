#include "common.h"
extern "C" u8 D_0084BBA0[];
extern "C" u8 D_0084BBE0[];
class CStateMachine_CPlayerSpeedPosture3DStandard { public: virtual void v0(); virtual void v1(); virtual void v2(void*); };
extern "C" void func_001733B0(void*);
extern "C" void CStateMachineBase_Construct(void*);
extern "C" char* func_00173B50(char* self) {
    func_001733B0(self);
    char* m = self + 0x5C;
    *(void**)self = D_0084BBA0;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0084BBE0;
    ((CStateMachine_CPlayerSpeedPosture3DStandard*)(self + 0x5C))->v2(self);
    return self;
}
