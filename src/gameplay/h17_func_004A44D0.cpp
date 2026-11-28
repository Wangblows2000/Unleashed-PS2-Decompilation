/*
 * func_004A44D0 -- SLUS_218.46, 0x004A44D0, 52 bytes. Names are placeholders.
 * v = self->0x24; if v == -1 return -1.0f; else return the float at (self->0x30 + v*8).
 * TENTATIVE: field meanings and the element layout.
 */
#include "common.h"
extern "C" f32 func_004A44D0(char* self) {
    s32 v = *(s32*)(self + 0x24);
    if (v == -1) {
        return -1.0f;
    }
    char* base = *(char**)(self + 0x30);
    return *(f32*)(base + (v << 3));
}
