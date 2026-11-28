#include "common.h"
extern "C" int func_004F7690(int x, u8* p, u32 n, int v) {
    if (!p || !n) return 0;
    int sum = 0;
    u32 i = 0;
    goto test;
body:
    sum += *p;
    i++;
    p++;
test:
    if (i < n) goto body;
    return (v + sum) == 0;
}
