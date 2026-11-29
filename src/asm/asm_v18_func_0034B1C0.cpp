/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010B540(void);
extern "C" void func_0034B8B0(void);
extern "C" void func_0034BA30(void);
extern "C" void func_0034BB40(void);
extern "C" void func_0034C480(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0034B1C0(void) {
    addiu sp, sp, -0x190
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x150(sp)
    sw a1, 0x160(sp)
    sw a2, 0x170(sp)
    sw a3, 0x180(sp)
    lw v1, 0x170(sp)
    beqz v1, L0034B878
    nop
    lw v0, 0x150(sp)
    sw v0, 0x114(sp)
    lui v0, 0x333
    ori v0, v0, 0x3333
    sw v0, 0x110(sp)
    lw v0, 0x110(sp)
    sw v0, 0x10C(sp)
    lw v0, 0x10C(sp)
    sw v0, 0x108(sp)
    lw v0, 0x108(sp)
    sw v0, 0x14C(sp)
    lw v1, 0x170(sp)
    lw v0, 0x14C(sp)
    sltu at, v0, v1
    bnez at, L0034B268
    nop
    lw v0, 0x150(sp)
    lw a0, 0x4(v0)
    lw v1, 0x14C(sp)
    lw v0, 0x170(sp)
    subu v0, v1, v0
    sltu at, v0, a0
    beqz at, L0034B28C
    nop
L0034B268:
    lui v0, 0x78
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    lui a1, 0x7D
    addiu a1, a1, 0x5840
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L0034B28C:
    lw v0, 0x150(sp)
    sw v0, 0x104(sp)
    lw v0, 0x104(sp)
    lw v0, 0x0(v0)
    sw v0, 0x100(sp)
    lw v0, 0x150(sp)
    lw v1, 0x4(v0)
    lw v0, 0x170(sp)
    addu v1, v1, v0
    lw v0, 0x100(sp)
    sltu at, v0, v1
    bnez at, L0034B550
    nop
    lw v0, 0x150(sp)
    addiu v0, v0, 0x8
    sw v0, 0xFC(sp)
    lw v0, 0x150(sp)
    lw v1, 0x4(v0)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0xFC(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0xF8(sp)
    lw s0, 0xF8(sp)
    lw v0, 0x160(sp)
    subu v1, s0, v0
    addiu v0, zero, 0x50
    div v1, v0
    mflo v0
    sw v0, 0x148(sp)
    lw s5, 0x180(sp)
    lw v1, 0x170(sp)
    lw v0, 0x148(sp)
    sltu at, v0, v1
    beqz at, L0034B424
    nop
    daddu s4, s0, zero
    b L0034B38C
    nop
L0034B330:
    lw v0, 0x150(sp)
    sw v0, 0xF4(sp)
    addiu a0, zero, 0x50
    daddu a1, s4, zero
    jal func_0010B540
    nop
    sw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    beqz v0, L0034B36C
    nop
    lw a0, 0xF0(sp)
    lw a1, 0x180(sp)
    jal func_0034BB40
    nop
    sw v0, 0xF0(sp)
L0034B36C:
    addiu s4, s4, 0x50
    lw v0, 0x170(sp)
    addiu v0, v0, -0x1
    sw v0, 0x170(sp)
    lw v1, 0x150(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0034B38C:
    lw v1, 0x170(sp)
    lw v0, 0x148(sp)
    sltu at, v0, v1
    bnez at, L0034B330
    nop
    lw v0, 0x160(sp)
    sw v0, 0x144(sp)
    b L0034B40C
    nop
L0034B3B0:
    lw v0, 0x150(sp)
    sw v0, 0xEC(sp)
    addiu a0, zero, 0x50
    daddu a1, s4, zero
    jal func_0010B540
    nop
    sw v0, 0xE8(sp)
    lw v0, 0xE8(sp)
    beqz v0, L0034B3EC
    nop
    lw a0, 0xE8(sp)
    lw a1, 0x144(sp)
    jal func_0034BB40
    nop
    sw v0, 0xE8(sp)
L0034B3EC:
    lw v0, 0x144(sp)
    addiu v0, v0, 0x50
    sw v0, 0x144(sp)
    addiu s4, s4, 0x50
    lw v1, 0x150(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0034B40C:
    lw v0, 0x144(sp)
    sltu v0, v0, s0
    bnez v0, L0034B3B0
    nop
    b L0034B534
    nop
L0034B424:
    lw v1, 0x170(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 4
    subu v0, s0, v0
    sw v0, 0x140(sp)
    sw s0, 0x13C(sp)
    b L0034B4AC
    nop
L0034B448:
    lw v0, 0x150(sp)
    sw v0, 0xE4(sp)
    addiu a0, zero, 0x50
    lw a1, 0x13C(sp)
    jal func_0010B540
    nop
    sw v0, 0xE0(sp)
    lw v0, 0xE0(sp)
    beqz v0, L0034B484
    nop
    lw a0, 0xE0(sp)
    lw a1, 0x140(sp)
    jal func_0034BB40
    nop
    sw v0, 0xE0(sp)
L0034B484:
    lw v0, 0x140(sp)
    addiu v0, v0, 0x50
    sw v0, 0x140(sp)
    lw v0, 0x13C(sp)
    addiu v0, v0, 0x50
    sw v0, 0x13C(sp)
    lw v1, 0x150(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0034B4AC:
    lw v0, 0x140(sp)
    sltu v0, v0, s0
    bnez v0, L0034B448
    nop
    lw v1, 0x148(sp)
    lw v0, 0x170(sp)
    subu v1, v1, v0
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 4
    subu v0, s0, v0
    sltu at, s5, v0
    bnez at, L0034B504
    nop
    sltu at, s5, s0
    beqz at, L0034B504
    nop
    lw v1, 0x170(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 4
    addu s5, s5, v0
L0034B504:
    lw v1, 0x148(sp)
    lw v0, 0x170(sp)
    subu v1, v1, v0
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x160(sp)
    addu a1, v0, v1
    lw a0, 0x160(sp)
    daddu a2, s0, zero
    jal func_0034BA30
    nop
L0034B534:
    lw a0, 0x160(sp)
    lw a1, 0x170(sp)
    daddu a2, s5, zero
    jal func_0034B8B0
    nop
    b L0034B878
    nop
L0034B550:
    lw v0, 0x150(sp)
    sw v0, 0xDC(sp)
    lw v0, 0xDC(sp)
    sw v0, 0x130(sp)
    sw zero, 0xA0(sp)
    sw zero, 0xA4(sp)
    sw zero, 0xA8(sp)
    lw v0, 0x150(sp)
    lw v1, 0x4(v0)
    lw v0, 0x170(sp)
    addu v0, v1, v0
    sw v0, 0x138(sp)
    lw v0, 0x150(sp)
    sw v0, 0xD8(sp)
    lw v0, 0xD8(sp)
    lw v0, 0x0(v0)
    beqz v0, L0034B5B4
    nop
    lw v0, 0x150(sp)
    sw v0, 0xD4(sp)
    lw v0, 0xD4(sp)
    lw v0, 0x0(v0)
    sw v0, 0xD0(sp)
    b L0034B5BC
    nop
L0034B5B4:
    addiu v0, zero, 0x1
    sw v0, 0xD0(sp)
L0034B5BC:
    lw s3, 0xD0(sp)
    b L0034B5F0
    nop
L0034B5C8:
    lw v1, 0x14C(sp)
    addiu v0, zero, 0x2
    srl v0, v1, 1
    sltu at, s3, v0
    beqz at, L0034B5EC
    nop
    sll s3, s3, 1
    b L0034B5F0
    nop
L0034B5EC:
    lw s3, 0x14C(sp)
L0034B5F0:
    lw v0, 0x138(sp)
    sltu at, s3, v0
    bnez at, L0034B5C8
    nop
    addiu v0, sp, 0xA0
    sw v0, 0x12C(sp)
    sll v0, s3, 2
    addu v0, v0, s3
    sll a0, v0, 4
    jal func_000D6BD0
    nop
    sw v0, 0x124(sp)
    lw v0, 0x124(sp)
    bnez v0, L0034B650
    nop
    lui v0, 0x78
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    lui a1, 0x7D
    addiu a1, a1, 0x5880
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L0034B650:
    lw v0, 0x124(sp)
    sw v0, 0x128(sp)
    lw v0, 0x128(sp)
    sw v0, 0xA8(sp)
    addiu v0, sp, 0xA0
    sw v0, 0xCC(sp)
    lw v0, 0xCC(sp)
    sw s3, 0x0(v0)
    lw s1, 0xA8(sp)
    lw v0, 0x150(sp)
    addiu v0, v0, 0x8
    sw v0, 0xC8(sp)
    lw v0, 0xC8(sp)
    lw v0, 0x0(v0)
    sw v0, 0xC4(sp)
    lw s2, 0xC4(sp)
    lw v0, 0x150(sp)
    addiu v0, v0, 0x8
    sw v0, 0xC0(sp)
    lw v0, 0x150(sp)
    lw v1, 0x4(v0)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0xC0(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0xBC(sp)
    lw v0, 0xBC(sp)
    sw v0, 0x134(sp)
    b L0034B71C
    nop
L0034B6D0:
    addiu v0, sp, 0xA0
    sw v0, 0xB8(sp)
    addiu a0, zero, 0x50
    daddu a1, s1, zero
    jal func_0010B540
    nop
    daddu fp, v0, zero
    beqz fp, L0034B708
    nop
    daddu a0, fp, zero
    daddu a1, s2, zero
    jal func_0034BB40
    nop
    daddu fp, v0, zero
L0034B708:
    addiu s2, s2, 0x50
    addiu s1, s1, 0x50
    lw v0, 0xA4(sp)
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0034B71C:
    lw v0, 0x160(sp)
    sltu v0, s2, v0
    bnez v0, L0034B6D0
    nop
    b L0034B788
    nop
L0034B734:
    addiu v0, sp, 0xA0
    sw v0, 0xB4(sp)
    addiu a0, zero, 0x50
    daddu a1, s1, zero
    jal func_0010B540
    nop
    daddu s7, v0, zero
    beqz s7, L0034B76C
    nop
    daddu a0, s7, zero
    lw a1, 0x180(sp)
    jal func_0034BB40
    nop
    daddu s7, v0, zero
L0034B76C:
    addiu s1, s1, 0x50
    lw v0, 0x170(sp)
    addiu v0, v0, -0x1
    sw v0, 0x170(sp)
    lw v0, 0xA4(sp)
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0034B788:
    lw v0, 0x170(sp)
    bnez v0, L0034B734
    nop
    b L0034B7E8
    nop
L0034B79C:
    addiu v0, sp, 0xA0
    sw v0, 0xB0(sp)
    addiu a0, zero, 0x50
    daddu a1, s1, zero
    jal func_0010B540
    nop
    daddu s6, v0, zero
    beqz s6, L0034B7D4
    nop
    daddu a0, s6, zero
    daddu a1, s2, zero
    jal func_0034BB40
    nop
    daddu s6, v0, zero
L0034B7D4:
    addiu s2, s2, 0x50
    addiu s1, s1, 0x50
    lw v0, 0xA4(sp)
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0034B7E8:
    lw v0, 0x134(sp)
    sltu v0, s2, v0
    bnez v0, L0034B79C
    nop
    addiu v1, sp, 0xA0
    lw v0, 0x150(sp)
    beq v1, v0, L0034B868
    nop
    lw v0, 0xA0(sp)
    sw v0, 0x118(sp)
    lw v0, 0x150(sp)
    lw v0, 0x0(v0)
    sw v0, 0xA0(sp)
    lw v1, 0x118(sp)
    lw v0, 0x150(sp)
    sw v1, 0x0(v0)
    lw v0, 0xA8(sp)
    sw v0, 0x120(sp)
    lw v0, 0x150(sp)
    lw v0, 0x8(v0)
    sw v0, 0xA8(sp)
    lw v1, 0x120(sp)
    lw v0, 0x150(sp)
    sw v1, 0x8(v0)
    lw v0, 0xA4(sp)
    sw v0, 0x11C(sp)
    lw v0, 0x150(sp)
    lw v0, 0x4(v0)
    sw v0, 0xA4(sp)
    lw v1, 0x11C(sp)
    lw v0, 0x150(sp)
    sw v1, 0x4(v0)
L0034B868:
    addiu a0, sp, 0xA0
    addiu a1, zero, -0x1
    jal func_0034C480
    nop
L0034B878:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x190
    jr ra
    nop
}
#pragma schedule on

