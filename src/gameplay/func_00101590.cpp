/*
 * func_00101590 -- SLUS_218.46, 0x00101590, 116 bytes. Names are placeholders; original source file unknown.
 * Splats the last element of a float array (values[count-1]) into lanes 0-3 selected by flag bits 0-3, and
 * optionally reports flag bit 4 through a fifth int argument ($t0).
 * Register-proven: values=$a1, count=$a2, flags=$a3, outFlag=$t0 (5th integer argument); $a0 is not read.
 * TENTATIVE: parameter types and names; $a0 being an unused 'this'.
 */
#include "common.h"
extern "C" void func_00101590(void* self, f32* values, s32 count, u32 flags, s32* outFlag) {
    if (outFlag != 0) {
        if (flags & 0x10) {
            *outFlag = 1;
        } else {
            *outFlag = 0;
        }
    }
    if (count != 0) {
        f32 v = values[count - 1];
        if (flags & 1) values[0] = v;
        if (flags & 2) values[1] = v;
        if (flags & 4) values[2] = v;
        if (flags & 8) values[3] = v;
    }
}
