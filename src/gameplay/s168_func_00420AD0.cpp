#include "common.h"
extern "C" void func_00420AD0(u8* p, u32 n, int set) {
    if (set) {
        p[n >> 3] |= (u8)(1 << (n & 7));
    } else {
        p[n >> 3] &= (u8)~(1 << (n & 7));
    }
}
