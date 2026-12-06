#include "common.h"
extern "C" const u8 D_00871A88 __attribute__((section(".sdata")));
struct G { char pad[0x38]; s32 n38; };
extern "C" G* D_00872F48;
extern "C" void SendMsgScenarioStageFinishAction(void* s, s32 m);
struct S { char pad[0x80]; s32 n80; };
static inline bool Check() {
    if (D_00871A88) { s32 b = D_00872F48->n38 == 1; if (b) return true; return false; } return true;
}
extern "C" void func_00336560(S* s) {
    if (Check()) {
        SendMsgScenarioStageFinishAction(s, 3);
    } else {
        SendMsgScenarioStageFinishAction(s, 0);
    }
    s32* p = &s->n80;
    if (*p >= 0) *p = *p + 1;
}
