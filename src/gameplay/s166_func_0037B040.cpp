#include "common.h"
struct O { char p[0x50]; s32 f50; s32 f54; s32 f58; s32 f5C; char p60[8]; s32 f68; };
extern "C" O* D_008733D0;
extern "C" void func_0037B040() {
    if (D_008733D0->f50 == 0) D_008733D0->f58 = 1;
    O* q = D_008733D0;
    q->f5C = 0;
    q->f68 = 0;
}
