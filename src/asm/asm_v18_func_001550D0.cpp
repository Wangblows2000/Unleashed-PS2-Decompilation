/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0011C860(void);
extern "C" void func_00135B70(void);
extern "C" void func_00135CF0(void);
extern "C" void func_00136490(void);
extern "C" void func_0013EAE0(void);
extern "C" void func_001576B0(void);
#pragma schedule off
extern "C" asm void func_001550D0(void) {
    addiu sp, sp, -0x140
    lw v0, 0xF0(sp)
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq v0, 0xE0(sp)
    lw v0, 0xF4(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, t1, zero
    sq v0, 0xD0(sp)
    lw v0, 0x114(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a2, zero
    sq v0, 0xC0(sp)
    daddu s4, a0, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    lw v0, 0x11C(sp)
    sq s0, 0x0(sp)
    sq v0, 0xB0(sp)
    lw v0, 0x84(a0)
    addiu v0, v0, 0x1
    slti at, v0, 0x65
    bnez at, L00155158
    daddu s1, t0, zero
    lui a1, 0x7B
    jal func_00135B70
    addiu a1, a1, -0x3C70
    b L00155754
    daddu v0, zero, zero
L00155158:
    lw v0, 0x18(s3)
    blez v0, L0015516C
    nop
    bne v0, s5, L00155184
    nop
L0015516C:
    bgezl v0, L001551A0
    lw t1, 0x20(s3)
    negu v0, v0
    slt at, s5, v0
    beqz at, L0015519C
    nop
L00155184:
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3E60
    b L00155754
    daddu v0, zero, zero
L0015519C:
    lw t1, 0x20(s3)
L001551A0:
    beql t1, zero, L0015522C
    lw v0, 0x84(s4)
    daddu a1, zero, zero
    sll t0, s2, 3
    b L00155210
    addiu a0, zero, -0x1
L001551B8:
    sll v0, a1, 2
    addu v0, v1, v0
    lw a2, 0x0(v0)
    beql a2, a0, L00155210
    addiu a1, a1, 0x1
    lw a3, 0x18(s4)
    sll v0, a1, 3
    addu v1, a3, t0
    addu v0, v1, v0
    lw v0, 0x0(v0)
    and v0, v0, a2
    bnez v0, L0015520C
    nop
    addu v0, s2, a1
    sll v0, v0, 3
    addu v0, a3, v0
    lw a3, 0x0(v0)
    jal func_00136490
    daddu a0, s4, zero
    b L00155754
    daddu v0, zero, zero
L0015520C:
    addiu a1, a1, 0x1
L00155210:
    slt at, a1, s5
    beqz at, L00155228
    nop
    slt v0, a1, t1
    bnel v0, zero, L001551B8
    lw v1, 0x1C(s3)
L00155228:
    lw v0, 0x84(s4)
L0015522C:
    addiu v0, v0, 0x1
    sw v0, 0x84(s4)
    lw v1, 0x30(s4)
    lw v0, 0x1C(s4)
    addiu v1, v1, 0xA
    slt at, v0, v1
    beql at, zero, L001553AC
    lui v0, 0x100
    addiu s0, v0, 0x14
    lui v1, 0x100
    lw v0, 0x20(s4)
    ori v1, v1, 0x1
    sw zero, 0x12C(sp)
    sltu at, v0, s0
    beqz at, L00155290
    sw v1, 0x128(sp)
    beql s0, zero, L00155278
    addiu s6, zero, 0x4
    daddu s6, s0, zero
L00155278:
    lw a0, 0x18(s4)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s6, 3
    sw v0, 0x18(s4)
    sw s6, 0x20(s4)
L00155290:
    lw v0, 0x1C(s4)
    sltu at, v0, s0
    beql at, zero, L0015535C
    daddu s6, s0, zero
    lw a1, 0x128(sp)
    b L001552F4
    lui a0, 0x800
L001552AC:
    sll v1, v1, 3
    addu v1, v0, v1
    beql v1, zero, L001552EC
    lw v0, 0x1C(s4)
    lwc1 $f0, 0x12C(sp)
    sw a1, 0x0(v1)
    swc1 $f0, 0x4(v1)
    lw v0, 0x0(v1)
    and v0, v0, a0
    beqz v0, L001552E8
    nop
    lw v1, 0x4(v1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001552E8:
    lw v0, 0x1C(s4)
L001552EC:
    addiu v0, v0, 0x1
    sw v0, 0x1C(s4)
L001552F4:
    lw v1, 0x1C(s4)
    sltu v0, v1, s0
    bnel v0, zero, L001552AC
    lw v0, 0x18(s4)
    b L00155374
    lw v1, 0x128(sp)
L0015530C:
    sll v1, s6, 3
    addu a0, v0, v1
    beql a0, zero, L0015535C
    addiu s6, s6, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00155358
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00155358
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00155358:
    addiu s6, s6, 0x1
L0015535C:
    lw v0, 0x1C(s4)
    sltu v0, s6, v0
    bnel v0, zero, L0015530C
    lw v0, 0x18(s4)
    sw s0, 0x1C(s4)
    lw v1, 0x128(sp)
L00155374:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001553A8
    nop
    lw a0, 0x12C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001553A8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001553A8:
    lui v0, 0x100
L001553AC:
    addu v1, s2, s5
    ori v0, v0, 0x1
    lw s5, 0x30(s4)
    sw v0, 0x100(sp)
    lui v0, 0x800
    lw s6, 0x34(s4)
    ori v0, v0, 0x200
    sh zero, 0x120(sp)
    sw v0, 0xF8(sp)
    subu v0, s5, s6
    sw v1, 0x30(s4)
    sq v0, 0xA0(sp)
    lw v1, 0x34(s4)
    lw a0, 0x68(s4)
    lw v0, 0x64(s4)
    sh zero, 0x122(sp)
    subu fp, s2, v1
    bne v0, a0, L00155430
    sw s3, 0xFC(sp)
    sll s0, a0, 1
    sll v0, a0, 2
    addu v1, s0, a0
    addu v0, v0, s0
    sll v1, v1, 2
    sll v0, v0, 2
    addu v1, v1, a0
    addu v0, v0, s0
    lw a0, 0x60(s4)
    sll a1, v1, 2
    jal func_0011C860
    sll a2, v0, 2
    sw v0, 0x60(s4)
    sw s0, 0x68(s4)
L00155430:
    lw a0, 0x64(s4)
    lwc1 $f3, 0xF8(sp)
    lw v0, 0x60(s4)
    lwc1 $f2, 0xFC(sp)
    lwc1 $f1, 0x100(sp)
    addiu a1, zero, 0x1
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll a2, v1, 2
    lh a0, 0x120(sp)
    addu a2, v0, a2
    lh v1, 0x122(sp)
    lq v0, 0xE0(sp)
    lwc1 $f0, 0x104(sp)
    sw a2, 0x78(s4)
    sw v0, 0x0(a2)
    lq v0, 0xD0(sp)
    sw v0, 0x4(a2)
    swc1 $f3, 0x8(a2)
    lq v0, 0xA0(sp)
    swc1 $f2, 0xC(a2)
    swc1 $f1, 0x10(a2)
    swc1 $f0, 0x14(a2)
    sw zero, 0x18(a2)
    sw fp, 0x1C(a2)
    sw v0, 0x20(a2)
    lq v0, 0xC0(sp)
    sw v0, 0x24(a2)
    lq v0, 0xB0(sp)
    sw a1, 0x28(a2)
    sw v0, 0x2C(a2)
    sh a0, 0x30(a2)
    sh v1, 0x32(a2)
    lw v0, 0x64(s4)
    addiu v0, v0, 0x1
    sw v0, 0x64(s4)
    sw s2, 0x34(s4)
    lw fp, 0x2C(s3)
    b L001554EC
    daddu s0, zero, zero
L001554D8:
    sll v1, s0, 3
    daddu a0, s4, zero
    jal func_001576B0
    addu a1, v0, v1
    addiu s0, s0, 0x1
L001554EC:
    slt v0, s0, fp
    bnel v0, zero, L001554D8
    lw v0, 0x28(s3)
    lw v1, 0x34(s3)
    lui v0, 0x801
    bnel v1, v0, L00155588
    lw v0, 0x3C(s3)
    lw v1, 0x18(s4)
    sll a0, s2, 3
    lw a2, 0x38(s3)
    lui v0, 0x800
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    lwc1 $f0, 0x10(a2)
    swc1 $f1, 0x13C(sp)
    swc1 $f0, 0x4(a1)
    lw v1, 0xC(a2)
    and v0, v1, v0
    beqz v0, L00155550
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00155550:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L00155584
    nop
    lw a0, 0x13C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00155584
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00155584:
    lw v0, 0x3C(s3)
L00155588:
    jalr ra, v0
    daddu a0, s4, zero
    lw a0, 0x84(s4)
    addiu v1, zero, -0x29A
    addiu a0, a0, -0x1
    sw a0, 0x84(s4)
    bne v0, v1, L001555B4
    sb zero, 0x0(s7)
    addiu v1, zero, 0x1
    b L00155614
    sb v1, 0x0(s7)
L001555B4:
    bgez v0, L00155614
    nop
    sw s6, 0x34(s4)
    sw s5, 0x30(s4)
    lw v0, 0x64(s4)
    addiu v0, v0, -0x1
    beqz v0, L001555FC
    sw v0, 0x64(s4)
    addiu a0, v0, -0x1
    sll v1, a0, 1
    lw v0, 0x60(s4)
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    b L00155600
    sw v0, 0x78(s4)
L001555FC:
    sw zero, 0x78(s4)
L00155600:
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L00155754
    daddu v0, zero, zero
L00155614:
    beql v0, zero, L001556A4
    lwc1 $f1, 0x4(s1)
    lw a1, 0x30(s4)
    lwc1 $f0, 0x4(s1)
    lw v1, 0x18(s4)
    lui v0, 0x800
    lw a0, 0x0(s1)
    addiu a1, a1, -0x1
    sll a1, a1, 3
    swc1 $f0, 0x138(sp)
    addu v1, v1, a1
    lwc1 $f0, 0x4(v1)
    swc1 $f0, 0x4(s1)
    lw v1, 0x0(v1)
    and v0, v1, v0
    beqz v0, L00155668
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00155668:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00155710
    sw s6, 0x34(s4)
    lw a0, 0x138(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0015570C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015570C
    nop
L001556A4:
    lw a0, 0x0(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x134(sp)
    swc1 $f0, 0x4(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L001556D8
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001556D8:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0015570C
    nop
    lw a0, 0x134(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0015570C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0015570C:
    sw s6, 0x34(s4)
L00155710:
    sw s5, 0x30(s4)
    lw v0, 0x64(s4)
    addiu v0, v0, -0x1
    beqz v0, L0015574C
    sw v0, 0x64(s4)
    addiu a0, v0, -0x1
    sll v1, a0, 1
    lw v0, 0x60(s4)
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    b L00155750
    sw v0, 0x78(s4)
L0015574C:
    sw zero, 0x78(s4)
L00155750:
    addiu v0, zero, 0x1
L00155754:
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
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

