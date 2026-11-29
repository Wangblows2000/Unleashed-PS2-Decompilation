#include "common.h"
struct E12 { u8 on; u8 pad[3]; s32 val; s32 key; };
extern E12 D_0089B370[8];
extern "C" void func_00672BB0(s32 v);
extern "C" void func_00502740(void) {
    for (int i = 0; i < 8; i++) {
        if (D_0089B370[i].on && D_0089B370[i].key == -2) {
            func_00672BB0(D_0089B370[i].val);
            return;
        }
    }
}
