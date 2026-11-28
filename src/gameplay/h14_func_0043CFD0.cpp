/*
 * func_0043CFD0 -- SLUS_218.46, 72 bytes. Returns 1 when word *(s32*)self equals 2, else 0.
 */
#include "common.h"
extern "C" u8 func_0043CFD0(void* self) {
    u8 r;
    if (*(s32*)self == 2) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
