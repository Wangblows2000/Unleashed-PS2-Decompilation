/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001ED970(void);
extern "C" void func_003A2060(void);
extern "C" void func_004751D0(void);
extern "C" void func_004CC9D0(void);
extern "C" void func_0067EB10(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_004CCC00(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x2F3(a0)
    beqz v1, L004CD144
    daddu s1, a0, zero
    lwc1 $f0, 0x2E8(s1)
    add.s $f0, $f0, $f12
    swc1 $f0, 0x2E8(s1)
    lwc1 $f0, 0x2EC(s1)
    add.s $f0, $f0, $f12
    swc1 $f0, 0x2EC(s1)
    lbu a1, 0x2F0(s1)
    lbu v1, 0x2F1(s1)
    slt at, a1, v1
    beqz at, L004CCDAC
    daddu s0, zero, zero
    lw v1, 0x2D4(s1)
    bnel v1, zero, L004CCDB0
    lw a1, 0x2D0(s1)
    lui v1, 0x88
    lw v1, -0x3CCC(v1)
    lwc1 $f1, 0x2EC(s1)
    sll v1, v1, 1
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    c.lt.s $f1, $f0
    bc1tl L004CCC8C
    lwc1 $f1, 0x2E8(s1)
    jal func_004CC9D0
    sw zero, 0x2EC(s1)
    andi s0, v0, 0xFF
    lwc1 $f1, 0x2E8(s1)
L004CCC8C:
    lwc1 $f0, 0x2E4(s1)
    c.lt.s $f1, $f0
    bc1fl L004CCCAC
    lw v1, 0x2D4(s1)
    lw v1, 0x2D4(s1)
    beqz v1, L004CCDAC
    nop
    lw v1, 0x2D4(s1)
L004CCCAC:
    addiu a3, zero, 0x1
    beql v1, a3, L004CCD1C
    addiu a2, zero, 0x8
    beql v1, zero, L004CCCD8
    addiu a3, zero, 0x9
    addiu v0, zero, -0x1
    beq v1, v0, L004CCCD4
    nop
    b L004CCD5C
    lw a0, -0x4790(gp)
L004CCCD4:
    addiu a3, zero, 0x9
L004CCCD8:
    addiu v0, zero, 0x8
    sw a3, 0x2D0(s1)
    addiu a0, zero, -0x1
    lw a2, 0x0(s1)
    addiu v1, zero, 0x1
    lw a1, 0x0(a2)
    sw a1, 0x4(a2)
    sw a3, 0x0(a2)
    lw a2, 0x4(s1)
    lw a1, 0x0(a2)
    sw a1, 0x4(a2)
    sw v0, 0x0(a2)
    lw v0, 0x0(s1)
    sw a0, 0xC(v0)
    lw v0, 0x4(s1)
    b L004CCD58
    sw v1, 0xC(v0)
L004CCD1C:
    addiu v0, zero, 0x9
    sw a2, 0x2D0(s1)
    addiu v1, zero, -0x1
    lw a1, 0x0(s1)
    lw a0, 0x0(a1)
    sw a0, 0x4(a1)
    sw a2, 0x0(a1)
    lw a1, 0x4(s1)
    lw a0, 0x0(a1)
    sw a0, 0x4(a1)
    sw v0, 0x0(a1)
    lw v0, 0x0(s1)
    sw a3, 0xC(v0)
    lw v0, 0x4(s1)
    sw v1, 0xC(v0)
L004CCD58:
    lw a0, -0x4790(gp)
L004CCD5C:
    jal func_004751D0
    addiu a1, zero, -0x1
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, 0x1578
    sw zero, 0x50(sp)
    sw v0, 0x5C(sp)
    lui v0, 0x80
    addiu v0, v0, 0x43A0
    sw v0, 0x60(sp)
    lui v0, 0x80
    addiu v0, v0, 0x43A8
    jal func_001ED970
    sw v0, 0x64(sp)
    daddu a0, v0, zero
    jal func_003A2060
    addiu a1, sp, 0x50
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    sw v1, 0x5C(sp)
L004CCDAC:
    lw a1, 0x2D0(s1)
L004CCDB0:
    sltiu at, a1, 0xD
    beql at, zero, L004CD148
    ld ra, 0x20(sp)
    lui a0, 0x80
    sll v1, a1, 2
    addiu a0, a0, 0x43C0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    lw a0, 0x0(s1)
    lbu v1, 0x12(a0)
    beqz v1, L004CCDFC
    daddu a1, zero, zero
    lw v1, 0x4(s1)
    lbu v1, 0x12(v1)
    beqz v1, L004CCDFC
    nop
    daddiu a1, zero, 0x1
L004CCDFC:
    beql a1, zero, L004CCE64
    lw v1, 0x0(s1)
    addiu v1, zero, 0x1
    sw v1, 0x4(a0)
    sw v1, 0x0(a0)
    lw v0, 0x4(s1)
    sw v1, 0x4(v0)
    sw v1, 0x0(v0)
    lw v0, 0x0(s1)
    sw zero, 0x8(v0)
    lw v0, 0x0(s1)
    sb zero, 0x12(v0)
    lw v0, 0x4(s1)
    sb zero, 0x12(v0)
    lw a0, -0x4790(gp)
    jal func_004751D0
    addiu a1, zero, 0x5
    addiu a0, zero, 0xB
    sw a0, 0x2D0(s1)
    lw v1, 0x0(s1)
    sw a0, 0x4(v1)
    sw a0, 0x0(v1)
    lw v1, 0x4(s1)
    sw a0, 0x4(v1)
    sw a0, 0x0(v1)
    lw v1, 0x0(s1)
L004CCE64:
    sw zero, 0x8(v1)
    sw zero, 0x2E8(s1)
    b L004CD144
    sw zero, 0x2EC(s1)
    lw v1, 0x0(s1)
    addiu a0, v1, 0x12
    lbu v1, 0x12(v1)
    beqz v1, L004CCE9C
    daddu a1, zero, zero
    lw v1, 0x4(s1)
    lbu v1, 0x12(v1)
    beqz v1, L004CCE9C
    nop
    daddiu a1, zero, 0x1
L004CCE9C:
    beqz a1, L004CD144
    nop
    sb zero, 0x0(a0)
    lw v1, 0x4(s1)
    sb zero, 0x12(v1)
    lw v1, 0x2D0(s1)
    addiu v1, v1, 0x1
    sw v1, 0x2D0(s1)
    lw a0, 0x0(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x0(a0)
    lw a0, 0x4(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x0(a0)
    lw a0, 0x0(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    sw v1, 0x0(a0)
    lw a0, 0x4(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    b L004CD144
    sw v1, 0x0(a0)
    beqz s0, L004CD144
    nop
    addiu v1, a1, 0x1
    sw v1, 0x2D0(s1)
    lw a0, 0x0(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x0(a0)
    lw a0, 0x4(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    addiu v1, v1, 0x1
    b L004CD144
    sw v1, 0x0(a0)
    lw v1, 0x0(s1)
    lbu v1, 0x12(v1)
    sltu v1, zero, v1
    beqz v1, L004CCF64
    nop
    lw v1, 0x4(s1)
    lbu v1, 0x12(v1)
    sltu v1, zero, v1
L004CCF64:
    beqz v1, L004CD144
    nop
    addiu a1, zero, 0x1
    sw a1, 0x2D0(s1)
    lw a0, 0x0(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    sw a1, 0x0(a0)
    lw a0, 0x4(s1)
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
    sw a1, 0x0(a0)
    lw v1, 0x0(s1)
    sb zero, 0x12(v1)
    lw v1, 0x4(s1)
    b L004CD144
    sb zero, 0x12(v1)
    lw a0, 0x0(s1)
    lbu v1, 0x12(a0)
    beql v1, zero, L004CD038
    lw v1, 0x4(s1)
    addiu v0, zero, 0xA
    sw v0, 0x4(a0)
    sw v0, 0x0(a0)
    lw v0, 0x0(s1)
    sb zero, 0x12(v0)
    lw v1, 0x2D8(s1)
    lw v0, 0x2D4(s1)
    addu v0, v1, v0
    slti at, v0, 0x4
    bnez at, L004CCFF0
    sw v0, 0x2D8(s1)
    addiu v0, zero, 0x3
    b L004CCFFC
    sw v0, 0x2D8(s1)
L004CCFF0:
    bgezl v0, L004CD000
    lw v0, -0x4790(gp)
    sw zero, 0x2D8(s1)
L004CCFFC:
    lw v0, -0x4790(gp)
L004CD000:
    addiu a0, s1, 0x290
    daddu a1, zero, zero
    lw s0, 0x6DC(v0)
    jal func_0067ECC8
    addiu a2, zero, 0x40
    lbu v1, 0x2F1(s1)
    addiu a0, s1, 0x290
    lw v0, 0x2D8(s1)
    sll a2, v1, 2
    mult v0, v0, v1
    sll v0, v0, 2
    jal func_0067EB10
    addu a1, s0, v0
    lw v1, 0x4(s1)
L004CD038:
    lbu v1, 0x12(v1)
    beqz v1, L004CD144
    nop
    lw a0, 0x0(s1)
    addiu v1, zero, 0xA
    sb zero, 0x12(a0)
    lw a0, 0x4(s1)
    sb zero, 0x12(a0)
    b L004CD144
    sw v1, 0x2D0(s1)
    sb zero, 0x2F3(s1)
    addiu a0, zero, 0xA
    lw v1, 0x0(s1)
    sw a0, 0x4(v1)
    sw a0, 0x0(v1)
    lw v1, 0x4(s1)
    sw a0, 0x4(v1)
    b L004CD144
    sw a0, 0x0(v1)
    lw v1, -0x4634(gp)
    bnel v1, zero, L004CD0E8
    lw v1, 0x0(s1)
    addiu v0, zero, 0xC
    lui a0, 0x85
    sw v0, 0x2D0(s1)
    lui v1, 0x80
    sw zero, 0x2E8(s1)
    addiu a0, a0, 0x1578
    sw a0, 0x3C(sp)
    lui v0, 0x80
    lw a0, -0x5028(gp)
    addiu v1, v1, 0x43A0
    addiu v0, v0, 0x43B0
    sw v1, 0x40(sp)
    sw v0, 0x44(sp)
    jal func_001ED970
    sw zero, 0x30(sp)
    daddu a0, v0, zero
    jal func_003A2060
    addiu a1, sp, 0x30
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    sw v1, 0x3C(sp)
    lw v1, 0x0(s1)
L004CD0E8:
    sw zero, 0x8(v1)
    b L004CD144
    sw zero, 0x2EC(s1)
    lbu v1, 0x2F2(s1)
    addiu v1, v1, 0x1
    sb v1, 0x2F2(s1)
    lbu v1, 0x2F2(s1)
    slti at, v1, 0x10
    bnel at, zero, L004CD144
    sw zero, 0x2EC(s1)
    lw v1, 0x0(s1)
    addiu a0, zero, 0x1
    sw a0, 0x4(v1)
    sw a0, 0x0(v1)
    lw v1, 0x4(s1)
    sw a0, 0x4(v1)
    sw a0, 0x0(v1)
    lw v1, 0x0(s1)
    sw zero, 0x8(v1)
    sw a0, 0x2D0(s1)
    sw zero, 0x2E8(s1)
    sb zero, 0x2F2(s1)
    sw zero, 0x2EC(s1)
L004CD144:
    ld ra, 0x20(sp)
L004CD148:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

