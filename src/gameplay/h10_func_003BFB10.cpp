#include "common.h"
extern "C" s32 func_003BFB10(u8* self) {
    s32 cnt = 0;
    for (u32 i = 0; i < 16; i++) {
        if (*(s32*)(self + 0x254 + 4 * i) == 1) {
            cnt++;
        }
    }
    return cnt;
}
