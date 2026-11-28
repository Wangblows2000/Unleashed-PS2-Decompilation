#include "common.h"
extern "C" int func_004F7630(int x, u8* p, u32 n, int* out) {
    if (!p || !out || !n) return 0;
    int sum = 0;
    u32 i = 0;
    goto test;
body:
    sum += *p;
    i++;
    p++;
test:
    if (i < n) goto body;
    *out = ~sum + 1;
    return 1;
}
