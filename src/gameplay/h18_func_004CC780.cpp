#include "common.h"
extern "C" s32 func_004CC780(u8* self, s32 k) {
    self[k + 0x10] = 1;
    if (self[0x10] != 0 && self[0x11] != 0) {
        *(s32*)(self + 0x8) = *(s32*)(self + 0x8) + 1;
        self[0x10] = 0;
        self[0x11] = 0;
        return 1;
    }
    return 0;
}
