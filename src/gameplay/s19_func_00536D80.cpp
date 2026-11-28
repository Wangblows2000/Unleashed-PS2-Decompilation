#include "common.h"
typedef int V __attribute__((mode(TI)));
extern "C" void func_00536D80(s32* p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    *(V*)p = 0;
    *(V*)(p + 4) = 0;
    p[1] = (c << 15) | 0x30004000;
    p[2] = 0x412;
    p[4] = a; p[5] = b;
    p[8] = d; p[9] = e; p[10] = f; p[11] = g;
}
