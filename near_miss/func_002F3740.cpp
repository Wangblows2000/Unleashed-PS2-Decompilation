// near miss: 2/5, MW duplicates tail store (beql) instead of bnel delay-slot
#include "common.h"
extern "C" void func_002F3740(s32* p, s32 v) {
    s32 r = 1;
    if (v != 1) r = 0;
    *p = r;
}
