#include "common.h"
extern "C" u64* func_005381A0(u64* p, u32 size, s32 n) {
    if (size < (n << 4) + 0x10) return 0;
    p[0] = (s64)n | (0x8000 | ((u64)0x10000000 << 32));
    p[1] = 0xE;
    return p;
}
