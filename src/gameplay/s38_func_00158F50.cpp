#include "common.h"
extern "C" s32 func_00159680(void* p, s32 a, s32 b, void* f);
extern "C" s32 D_007ACAF0[];
extern u8 D_00870AC8[8];
extern "C" s32 func_00158F50(void* f) {
    u8 c;
    if (func_00159680(&c, 1, 1, f) != 1) return 0;
    s32 v = c;
    if (v >= 0x80) {
        s32 n = D_007ACAF0[v >> 4];
        if (n == 0) return 0;
        s32 i = 0;
        s32 s0;
        v &= D_00870AC8[n];
        goto test;
    body:
        s0 = v << 6;
        if (func_00159680(&c, 1, 1, f) != 1) return 0;
        v = c;
        i++;
        v = s0 | (v & 0x3F);
    test:
        if (i < n - 1) goto body;
    }
    return v;
}
