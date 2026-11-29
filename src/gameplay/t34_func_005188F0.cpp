#include "common.h"
#pragma schedule off
extern "C" asm void func_005188F0(void) {
    ldl t0, 0x7(a1)
    ldr t0, 0x0(a1)
    lw t1, 0x8(a1)
    sd t0, 0x30(a0)
    jr ra
    sw t1, 0x38(a0)
}
