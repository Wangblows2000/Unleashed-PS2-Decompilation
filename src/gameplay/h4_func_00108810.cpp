/*
 * func_00108810 -- SLUS_218.46, 0x00108810, 40 bytes. Names are placeholders.
 * Calls func_65F358 with a local out buffer; returns out[8] on zero status, else 0.
 * TENTATIVE: parameter type; meaning of the callee status and buffer.
 */
#include "common.h"
extern "C" s32 func_0065F358(s32 a, void* out);
extern "C" s32 func_00108810(s32 a) {
    u8 buf[0x40];
    if (func_0065F358(a, buf) != 0) {
        return 0;
    }
    return *(s32*)(buf + 8);
}
