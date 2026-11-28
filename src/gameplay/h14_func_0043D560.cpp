/*
 * func_0043D560 -- SLUS_218.46, 72 bytes. Returns 1 when word *(s32*)((u8*)self + 0x30) equals 2, else 0.
 */
#include "common.h"
extern "C" u8 func_0043D560(void* self) {
    u8 r;
    if (*(s32*)((u8*)self + 0x30) == 2) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
