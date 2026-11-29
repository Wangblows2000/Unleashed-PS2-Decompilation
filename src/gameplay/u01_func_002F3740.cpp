/* ASM FALLBACK: MW gives beql+separate store block; original bnel to the jr delay slot store */
#include "common.h"
#pragma schedule off
extern "C" asm void func_002F3740(void) {
    addiu v1, zero, 0x1
    bnel a1, v1, L002F374C
    daddu v1, zero, zero
L002F374C:
    jr ra
    sw v1, 0x0(a0)
}
