#include "common.h"
extern "C" int func_003E1D20(void*, int);
extern "C" int func_003E1720(void* s, int base, int dir) {
    u32 i = 1;
    goto test;
body:
    {
        int t = base + 8;
        int v;
        if (dir) v = t + i; else v = t - i;
        int k = v & 7;
        if (func_003E1D20(s, k)) return k;
        i++;
    }
test:
    if (i < 8) goto body;
    return -1;
}
