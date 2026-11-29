/* ASM FALLBACK: global flag lbu scheduled above the prologue saves into v1; C places it after (C otherwise matches) */
#include "common.h"
extern "C" f32 D_008709B0;
extern "C" u8 D_00873474;
extern "C" void func_00216E60();
extern "C" void func_00218440();
#pragma schedule off
extern "C" asm void func_003B3290(void) {
    addiu sp, sp, -0x30
    lbu v1, D_00873474
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 f20, 0x0(sp)
    daddu s0, a0, zero
    beqz v1, L_003B3300
    mov.s f20, f12
    lwc1 f2, 0xA78(s0)
    mtc1 zero, f1
    nop
    c.le.s f2, f1
    bc1tl L_003B32E4
    addiu a0, s0, 0x474
    lwc1 f0, D_008709B0
    sub.s f0, f2, f0
    c.lt.s f0, f1
    bc1f L_003B32E0
    swc1 f0, 0xA78(s0)
    swc1 f1, 0xA78(s0)
L_003B32E0:
    addiu a0, s0, 0x474
L_003B32E4:
    jal func_00216E60
    nop
    beql v0, zero, L_003B3304
    ld ra, 0x20(sp)
    addiu a0, s0, 0x474
    jal func_00218440
    mov.s f12, f20
L_003B3300:
    ld ra, 0x20(sp)
L_003B3304:
    lwc1 f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x30
}
