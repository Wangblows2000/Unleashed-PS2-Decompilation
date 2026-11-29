/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00518EE0(void);
extern "C" void func_00519600(void);
extern "C" void func_00519F50(void);
extern "C" void func_0051A4F0(void);
extern "C" void func_0051A7E0(void);
extern "C" void func_0051B010(void);
extern "C" void func_0051C500(void);
extern "C" void func_00522340(void);
extern "C" void func_005224D0(void);
extern "C" void func_00527C80(void);
#pragma schedule off
extern "C" asm void func_005226B0(void) {
    addiu sp, sp, -0x110
    addiu v1, zero, 0xC3F
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a1, zero
    sq s3, 0x40(sp)
    daddu s4, a2, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw s0, 0x4(a1)
    lw s3, 0x4(a0)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0xE8(sp)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0xEC(sp)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0xF0(sp)
    lw a0, 0x4(s0)
    sw a0, 0x10C(sp)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0x108(sp)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x104(sp)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x100(sp)
    lw a0, 0x0(a1)
    beq a0, v1, L005227BC
    mov.s $f20, $f12
    addiu v1, zero, 0x27F
    beql a0, v1, L00522798
    addiu a0, sp, 0xD8
    addiu v1, zero, 0x17F
    beql a0, v1, L00522774
    addiu a0, sp, 0xD8
    addiu v1, zero, 0xFF
    beql a0, v1, L0052275C
    addiu a0, sp, 0xD8
    b L005227DC
    lw v1, 0xC(s4)
L0052275C:
    addiu a1, s0, 0x20
    jal func_00527C80
    addiu a2, zero, 0xC
    lw v1, 0x2C(s0)
    b L005227D8
    sw v1, 0xFC(sp)
L00522774:
    addiu a1, s0, 0x20
    jal func_00527C80
    addiu a2, zero, 0xC
    addiu a1, s0, 0x2C
    addiu a0, sp, 0xB8
    jal func_00527C80
    addiu a2, zero, 0xC
    b L005227D8
    nop
L00522798:
    addiu a1, s0, 0x20
    jal func_00527C80
    addiu a2, zero, 0xC
    addiu a1, s0, 0x2C
    addiu a0, sp, 0xA8
    jal func_00527C80
    addiu a2, zero, 0xC
    b L005227D8
    nop
L005227BC:
    lw v1, 0x24(s0)
    sw v1, 0xC8(sp)
    lw v1, 0x28(s0)
    sw v1, 0xCC(sp)
    lw v1, 0x2C(s0)
    sw v1, 0xD0(sp)
    lw s6, 0x20(s0)
L005227D8:
    lw v1, 0xC(s4)
L005227DC:
    blez v1, L00522B58
    daddu s1, zero, zero
    daddu s0, zero, zero
L005227E8:
    lw v1, 0x10(s4)
    addu s2, v1, s0
    lwc1 $f0, 0xC(s2)
    c.lt.s $f20, $f0
    bc1t L00522B40
    nop
    lwc1 $f0, 0x10(s2)
    c.lt.s $f0, $f20
    bc1t L00522B40
    nop
    lw a1, 0x4(s2)
    lwc1 $f12, 0x14(s2)
    lwc1 $f13, 0x18(s2)
    addiu a0, sp, 0xF8
    jal func_00518EE0
    mov.s $f14, $f20
    beqz v0, L00522B40
    nop
    lw v1, 0x0(s2)
    andi a0, v1, 0x700
    beqz a0, L00522858
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    jal func_00519F50
    addiu a1, sp, 0xE8
    b L00522B40
    nop
L00522858:
    andi a0, v1, 0x7800
    beqz a0, L00522888
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0xC8
    addiu a2, sp, 0x90
    jal func_00519600
    daddu a3, s6, zero
    b L00522B40
    nop
    nop
L00522888:
    lui a0, 0x1C
    and a0, v1, a0
    beqz a0, L005228B0
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    jal func_005224D0
    addiu a1, sp, 0xD8
    b L00522B40
    nop
L005228B0:
    lui a0, 0x1000
    and a0, v1, a0
    beqz a0, L005228D8
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    jal func_00522340
    addiu a1, sp, 0x10C
    b L00522B40
    nop
L005228D8:
    lui a0, 0x20
    and a0, v1, a0
    beqz a0, L00522900
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    jal func_00522340
    addiu a1, sp, 0xFC
    b L00522B40
    nop
L00522900:
    lui a0, 0x1C0
    and a0, v1, a0
    beqz a0, L00522928
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    jal func_005224D0
    addiu a1, sp, 0xA8
    b L00522B40
    nop
L00522928:
    lui a0, 0xE00
    and a0, v1, a0
    beqz a0, L00522950
    nop
    lwc1 $f12, 0xF8(sp)
    daddu a0, s2, zero
    jal func_005224D0
    addiu a1, sp, 0xB8
    b L00522B40
    nop
L00522950:
    lui a0, 0x2000
    and a0, v1, a0
    beqz a0, L005229F8
    nop
    lw a2, 0x4(s2)
    lw a0, 0x24(s2)
    addiu v1, zero, 0x20
    lw a1, 0x1C(s2)
    andi a2, a2, 0xE77
    beq a2, v1, L005229E8
    lwc1 $f12, 0xF8(sp)
    addiu v1, zero, 0x10
    beq a2, v1, L005229D8
    nop
    addiu v1, zero, 0x4
    beq a2, v1, L005229C8
    nop
    addiu v1, zero, 0x2
    beq a2, v1, L005229B8
    nop
    addiu v1, zero, 0x1
    beq a2, v1, L00522B40
    nop
    b L00522B40
    nop
    nop
L005229B8:
    jal func_0051A7E0
    addiu a2, sp, 0x108
    b L00522B40
    nop
L005229C8:
    jal func_0051A4F0
    addiu a2, sp, 0x108
    b L00522B40
    nop
L005229D8:
    jal func_0051B010
    addiu a2, sp, 0x108
    b L00522B40
    nop
L005229E8:
    jal func_0051C500
    addiu a2, sp, 0x108
    b L00522B40
    nop
L005229F8:
    lui a0, 0x4000
    and a0, v1, a0
    beqz a0, L00522AA0
    nop
    lw a2, 0x4(s2)
    lw a0, 0x24(s2)
    addiu v1, zero, 0x20
    lw a1, 0x1C(s2)
    andi a2, a2, 0xE77
    beq a2, v1, L00522A90
    lwc1 $f12, 0xF8(sp)
    addiu v1, zero, 0x10
    beq a2, v1, L00522A80
    nop
    addiu v1, zero, 0x4
    beq a2, v1, L00522A70
    nop
    addiu v1, zero, 0x2
    beq a2, v1, L00522A60
    nop
    addiu v1, zero, 0x1
    beq a2, v1, L00522B40
    nop
    b L00522B40
    nop
    nop
L00522A60:
    jal func_0051A7E0
    addiu a2, sp, 0x104
    b L00522B40
    nop
L00522A70:
    jal func_0051A4F0
    addiu a2, sp, 0x104
    b L00522B40
    nop
L00522A80:
    jal func_0051B010
    addiu a2, sp, 0x104
    b L00522B40
    nop
L00522A90:
    jal func_0051C500
    addiu a2, sp, 0x104
    b L00522B40
    nop
L00522AA0:
    lui a0, 0x8000
    and v1, v1, a0
    beqz v1, L00522B40
    nop
    lw a2, 0x4(s2)
    lw a0, 0x24(s2)
    addiu v1, zero, 0x20
    lw a1, 0x1C(s2)
    andi a2, a2, 0xE77
    beq a2, v1, L00522B38
    lwc1 $f12, 0xF8(sp)
    addiu v1, zero, 0x10
    beq a2, v1, L00522B28
    nop
    addiu v1, zero, 0x4
    beq a2, v1, L00522B18
    nop
    addiu v1, zero, 0x2
    beq a2, v1, L00522B08
    nop
    addiu v1, zero, 0x1
    beq a2, v1, L00522B40
    nop
    b L00522B40
    nop
    nop
L00522B08:
    jal func_0051A7E0
    addiu a2, sp, 0x100
    b L00522B40
    nop
L00522B18:
    jal func_0051A4F0
    addiu a2, sp, 0x100
    b L00522B40
    nop
L00522B28:
    jal func_0051B010
    addiu a2, sp, 0x100
    b L00522B40
    nop
L00522B38:
    jal func_0051C500
    addiu a2, sp, 0x100
L00522B40:
    lw v1, 0xC(s4)
    addiu s1, s1, 0x1
    slt v1, s1, v1
    bnez v1, L005227E8
    addiu s0, s0, 0x28
    nop
L00522B58:
    addiu v1, zero, 0xC3F
    lwc1 $f0, 0xE8(sp)
    swc1 $f0, 0x14(s3)
    lwc1 $f0, 0xEC(sp)
    swc1 $f0, 0x18(s3)
    lwc1 $f0, 0xF0(sp)
    swc1 $f0, 0x1C(s3)
    lw a0, 0x10C(sp)
    sw a0, 0x4(s3)
    lwc1 $f0, 0x108(sp)
    swc1 $f0, 0xC(s3)
    lwc1 $f0, 0x104(sp)
    swc1 $f0, 0x10(s3)
    lwc1 $f0, 0x100(sp)
    swc1 $f0, 0x8(s3)
    lw a0, 0x0(s5)
    beql a0, v1, L00522C4C
    lw v1, 0xC8(sp)
    addiu v1, zero, 0x27F
    beql a0, v1, L00522C1C
    lwc1 $f0, 0xD8(sp)
    addiu v1, zero, 0x17F
    beql a0, v1, L00522BEC
    lwc1 $f0, 0xD8(sp)
    addiu v1, zero, 0xFF
    beql a0, v1, L00522BCC
    lwc1 $f0, 0xD8(sp)
    b L00522C64
    ld ra, 0x80(sp)
L00522BCC:
    swc1 $f0, 0x20(s3)
    lwc1 $f0, 0xDC(sp)
    swc1 $f0, 0x24(s3)
    lwc1 $f0, 0xE0(sp)
    swc1 $f0, 0x28(s3)
    lw v1, 0xFC(sp)
    b L00522C60
    sw v1, 0x2C(s3)
L00522BEC:
    swc1 $f0, 0x20(s3)
    lwc1 $f0, 0xDC(sp)
    swc1 $f0, 0x24(s3)
    lwc1 $f0, 0xE0(sp)
    swc1 $f0, 0x28(s3)
    lwc1 $f0, 0xB8(sp)
    swc1 $f0, 0x2C(s3)
    lwc1 $f0, 0xBC(sp)
    swc1 $f0, 0x30(s3)
    lwc1 $f0, 0xC0(sp)
    b L00522C60
    swc1 $f0, 0x34(s3)
L00522C1C:
    swc1 $f0, 0x20(s3)
    lwc1 $f0, 0xDC(sp)
    swc1 $f0, 0x24(s3)
    lwc1 $f0, 0xE0(sp)
    swc1 $f0, 0x28(s3)
    lwc1 $f0, 0xA8(sp)
    swc1 $f0, 0x2C(s3)
    lwc1 $f0, 0xAC(sp)
    swc1 $f0, 0x30(s3)
    lwc1 $f0, 0xB0(sp)
    b L00522C60
    swc1 $f0, 0x34(s3)
L00522C4C:
    sw v1, 0x24(s3)
    lw v1, 0xCC(sp)
    sw v1, 0x28(s3)
    lw v1, 0xD0(sp)
    sw v1, 0x2C(s3)
L00522C60:
    ld ra, 0x80(sp)
L00522C64:
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

