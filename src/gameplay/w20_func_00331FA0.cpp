// When func_00217530 accepts the member at +0x1A4, calls func_00218350 on it and then MnResult_SendMsgScenarioStageFinishAction on the object.
// Names unknown.
#include "common.h"
extern "C" u8 D_007D4FA0[], D_007D4FB0[], D_007D4FB8[];
extern "C" int func_00217530(void* o, void* a, void* b);
extern "C" void func_00218350(void* o, void* a, void* b);
extern "C" void MnResult_SendMsgScenarioStageFinishAction(void* o);
struct O { u8 p[0x1A4]; u8 x[4]; };
extern "C" void func_00331FA0(O* o) {
    if (func_00217530(o->x, D_007D4FA0, D_007D4FB0)) {
        func_00218350(o->x, D_007D4FA0, D_007D4FB8);
        MnResult_SendMsgScenarioStageFinishAction(o);
    }
}
