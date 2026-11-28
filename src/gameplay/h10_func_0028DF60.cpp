#include "common.h"
extern "C" s32 func_0028DF60(u8* self) {
    s32 n = *(s32*)(self + 0x24);
    s32 sum = 0;
    for (s32 i = 0; i < n; i++) {
        sum += *(s32*)(*(u8**)(self + 0x28) + i * 16);
    }
    return n * 16 + 0x48 + sum * 324;
}
