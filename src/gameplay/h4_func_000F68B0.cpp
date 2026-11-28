/*
 * func_000F68B0 -- SLUS_218.46, 0x000F68B0, 56 bytes. Names are placeholders.
 * Returns early when x < 0; otherwise adds x*y to float at self+0x1DC and y to float at self+0x1E0.
 * TENTATIVE: parameter types and names; float argument register assignment.
 */
#include "common.h"
extern "C" void func_000F68B0(u8* self, f32 x, f32 y) {
    if (x < 0.0f) {
        return;
    }
    *(f32*)(self + 0x1DC) = *(f32*)(self + 0x1DC) + x * y;
    *(f32*)(self + 0x1E0) = *(f32*)(self + 0x1E0) + y;
}
