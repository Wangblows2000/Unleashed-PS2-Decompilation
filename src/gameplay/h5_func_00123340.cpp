/*
 * func_00123340 -- SLUS_218.46, 0x00123340, 44 bytes. Names are placeholders.
 * Walks the chain at self+0x1C (next pointer at +0x1C) until a node equals a1; returns 1 when found,
 * 0 when the chain ends.
 * TENTATIVE: parameter types and names; node layout.
 */
#include "common.h"
extern "C" s32 func_00123340(void* self, void* target) {
    void* n = *(void**)((u8*)self + 0x1C);
    while (n != 0) {
        if (n == target) {
            return 1;
        }
        n = *(void**)((u8*)n + 0x1C);
    }
    return 0;
}
