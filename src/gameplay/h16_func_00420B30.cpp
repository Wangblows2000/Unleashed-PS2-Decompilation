#include "common.h"
extern "C" s32 func_00420B30(u8* p, u32 n) {
    return (p[n >> 3] & (1u << (n & 7))) != 0;
}
