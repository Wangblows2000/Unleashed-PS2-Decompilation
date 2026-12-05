/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6E10(void);
extern "C" void func_000DF900(void);
extern "C" void func_000DFEE0(void);
extern "C" void func_000DFF00(void);
extern "C" void func_000DFF20(void);
extern "C" void func_000DFF40(void);
extern "C" void func_000DFF50(void);
extern "C" void func_000DFF60(void);
extern "C" void func_000FC7F0(void);
extern "C" void func_0051F240(void);
extern "C" void func_0051F3C0(void);
extern "C" void func_0051F3F0(void);
extern "C" void func_0051F680(void);
extern "C" void func_005202E0(void);
extern "C" void func_005202F0(void);
#pragma schedule off
extern "C" asm void func_000DFAD0(void) {
    addiu sp, sp, -0x130
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a3, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a2, zero
    swc1 $f20, 0x0(sp)
    mov.s $f21, $f12
    jal func_0051F240
    mov.s $f20, $f13
    addiu a0, zero, 0x7
L000DFB1C:
    sll v0, a0, 2
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v1, s1, v0
    sb zero, 0x4(v1)
    slti v0, a0, 0x1F
    bnez v0, L000DFB1C
    sw zero, 0x0(v1)
    lw v0, -0x5208(gp)
    beqz v0, L000DFB58
    daddu s2, zero, zero
    jal func_000FC7F0
    daddu a0, zero, zero
    daddu s2, v0, zero
L000DFB58:
    bnez s3, L000DFB68
    nop
    beqz s2, L000DFCD8
    nop
L000DFB68:
    beql s3, zero, L000DFB94
    lwc1 $f1, 0x164(s2)
    lwc1 $f1, 0x0(s3)
    lwc1 $f0, 0x4(s3)
    swc1 $f1, 0xB0(sp)
    swc1 $f0, 0xB4(sp)
    lwc1 $f1, 0x8(s3)
    lwc1 $f0, 0xC(s3)
    swc1 $f1, 0xB8(sp)
    b L000DFBC4
    swc1 $f0, 0xBC(sp)
L000DFB94:
    lui v0, 0x437A
    mtc1 v0, $f3
    nop
    add.s $f0, $f3, $f1
    swc1 $f0, 0xB0(sp)
    sub.s $f0, $f1, $f3
    lwc1 $f2, 0x16C(s2)
    swc1 $f0, 0xB8(sp)
    add.s $f1, $f3, $f2
    sub.s $f0, $f2, $f3
    swc1 $f1, 0xB4(sp)
    swc1 $f0, 0xBC(sp)
L000DFBC4:
    lw v0, 0xA00(s1)
    beqz v0, L000DFC78
    daddu s4, zero, zero
    addiu a1, sp, 0xC0
    addiu a2, zero, 0x18
    sw a1, 0x12C(sp)
    lw s3, 0xA00(s1)
    jal func_000DFF60
    daddu a0, s3, zero
    daddu s4, v0, zero
    slti v0, s4, 0x18
    bnel v0, zero, L000DFC00
    lw v0, 0x12C(sp)
    b L000DFC78
    nop
L000DFC00:
    sll v1, s4, 2
    addiu a0, sp, 0x128
    addiu a1, s3, 0x34
    addu v0, v0, v1
    jal func_000DFF50
    sw v0, 0x12C(sp)
    b L000DFC38
    addiu a0, sp, 0x124
L000DFC20:
    jal func_000DFF40
    addiu a0, sp, 0x128
    sw zero, 0x14(v0)
    jal func_000DFF20
    addiu a0, sp, 0x128
    addiu a0, sp, 0x124
L000DFC38:
    jal func_000DFF00
    addiu a1, s3, 0x34
    addiu a0, sp, 0x128
    jal func_000DFEE0
    addiu a1, sp, 0x124
    bnez v0, L000DFC20
    nop
    daddu a0, s3, zero
    addiu v0, zero, 0x18
    subu s3, v0, s4
    addiu a1, sp, 0xB0
    addiu a2, sp, 0x12C
    jal func_000D6E10
    daddu a3, s3, zero
    subu v0, s3, v0
    addu s4, s4, v0
L000DFC78:
    daddu a2, zero, zero
    addiu a0, zero, 0x1
    b L000DFCCC
    addiu v1, zero, 0x6
L000DFC88:
    beqz v0, L000DFCAC
    daddu a1, zero, zero
    sll a1, a2, 2
    lw v0, 0x48(v0)
    addu a1, a1, sp
    lw a1, 0xC0(a1)
    sll a1, a1, 2
    addu v0, v0, a1
    lw a1, 0x0(v0)
L000DFCAC:
    sll v0, a2, 2
    addu v0, v0, a2
    sll v0, v0, 4
    addiu a2, a2, 0x1
    addu v0, s1, v0
    sb a0, 0x234(v0)
    sw v1, 0x230(v0)
    sw a1, 0x23C(v0)
L000DFCCC:
    slt v0, a2, s4
    bnel v0, zero, L000DFC88
    lw v0, 0xA00(s1)
L000DFCD8:
    beql s2, zero, L000DFCF0
    daddu s5, zero, zero
    lw v0, 0xDC(s2)
    jal func_005202E0
    addiu a0, v0, 0x100
    daddu s5, zero, zero
L000DFCF0:
    daddu s4, zero, zero
    b L000DFDFC
    addiu s3, zero, 0x2
L000DFCFC:
    addu v0, v0, s3
    sll v0, v0, 4
    addu a2, s1, v0
    lbu v0, 0x4(a2)
    beql v0, zero, L000DFDFC
    addiu s3, s3, 0x1
    lui v0, 0x7A
    sll a0, s5, 2
    addiu v0, v0, 0x6D00
    lw v1, 0x0(a2)
    addu a0, v0, a0
    lw s2, 0x0(a0)
    addiu v0, zero, 0x4
    beq v1, v0, L000DFDB0
    daddu a1, zero, zero
    addiu v0, zero, 0x3
    beql v1, v0, L000DFDB4
    addiu a1, a2, 0xC
    addiu v0, zero, 0x2
    beql v1, v0, L000DFDB4
    addiu a1, a2, 0xC
    addiu v0, zero, 0x1
    beql v1, v0, L000DFD9C
    lwc1 $f12, 0xC(a2)
    addiu v0, zero, 0x6
    beql v1, v0, L000DFD70
    daddu a1, a2, zero
    b L000DFDB4
    nop
L000DFD70:
    daddu a0, s1, zero
    daddu a2, s2, zero
    daddu a3, s0, zero
    mov.s $f12, $f21
    daddu t0, s6, zero
    jal func_000DF900
    mov.s $f13, $f20
    bnel v0, zero, L000DFDD8
    addiu s5, s5, 0x1
    b L000DFDF8
    nop
L000DFD9C:
    lwc1 $f14, 0x14(a2)
    jal func_0051F3C0
    lwc1 $f13, 0x10(a2)
    b L000DFDF8
    daddiu s4, zero, 0x1
L000DFDB0:
    addiu a1, a2, 0xC
L000DFDB4:
    beqz a1, L000DFDF8
    nop
    lw a2, 0x8(a2)
    jal func_0051F680
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_0051F3F0
    addiu a1, zero, 0x1
    addiu s5, s5, 0x1
L000DFDD8:
    lui v1, 0x7A
    addiu v1, v1, 0x6D00
    sll a0, s5, 2
    addu v1, v1, a0
    addiu v0, zero, 0x8
    lw v1, 0x0(v1)
    beq v1, v0, L000DFE08
    nop
L000DFDF8:
    addiu s3, s3, 0x1
L000DFDFC:
    slti v0, s3, 0x20
    bnel v0, zero, L000DFCFC
    sll v0, s3, 2
L000DFE08:
    bnez s5, L000DFE88
    nop
    lw a2, 0x58(s1)
    daddu a0, zero, zero
    jal func_0051F680
    addiu a1, s1, 0x5C
    daddu a0, zero, zero
    jal func_0051F3F0
    addiu a1, zero, 0x1
    lw v0, 0x5C(s1)
    addiu a0, zero, 0x1
    addiu a1, sp, 0x90
    addiu a2, zero, 0x100
    sw v0, 0x90(sp)
    lwc1 $f0, 0x60(s1)
    swc1 $f0, 0x94(sp)
    lwc1 $f0, 0x64(s1)
    swc1 $f0, 0x98(sp)
    lwc1 $f0, 0x68(s1)
    swc1 $f0, 0x9C(sp)
    lwc1 $f0, 0x6C(s1)
    swc1 $f0, 0xA0(sp)
    lwc1 $f0, 0x74(s1)
    swc1 $f0, 0xA4(sp)
    lwc1 $f0, 0x78(s1)
    swc1 $f0, 0xA8(sp)
    lwc1 $f0, 0x7C(s1)
    jal func_0051F680
    swc1 $f0, 0xAC(sp)
    addiu a0, zero, 0x1
    jal func_0051F3F0
    daddu a1, a0, zero
L000DFE88:
    bnez s4, L000DFEA0
    nop
    lwc1 $f13, 0x10(s1)
    lwc1 $f14, 0x14(s1)
    jal func_0051F3C0
    lwc1 $f12, 0xC(s1)
L000DFEA0:
    jal func_005202F0
    nop
    sb zero, 0xA04(s1)
    ld ra, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

