#include "common.h"
extern "C" s32 func_0029BE00(u8* self, s32 a1, u32 a2) {
    if (a1 == 0) {
        return 1;
    }
    s32 v = a1 + *(s32*)(self + 8);
    return (a2 & (1u << v)) != 0;
}
