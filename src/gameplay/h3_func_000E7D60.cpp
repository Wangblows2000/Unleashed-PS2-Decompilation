/*
 * func_000E7D60 -- SLUS_218.46, 0x000E7D60, 88 bytes. Names are placeholders.
 * For i = 3..15: v = func_000E5920(); w = func_000E5540(v, i); if w != 0 call func_000E4710(w).
 * TENTATIVE: return types of the callees; meaning of the loop.
 */
#include "common.h"
extern "C" void* func_000E5920(void);
extern "C" void* func_000E5540(void* a, s32 b);
extern "C" void func_000E4710(void* self);
extern "C" void func_000E7D60(void) {
    for (s32 i = 3; i < 16; i++) {
        void* v = func_000E5920();
        void* w = func_000E5540(v, i);
        if (w != 0) {
            func_000E4710(w);
        }
    }
}
