/* ASM FALLBACK: C attempts did not reproduce the original (branch-likely selection in copy loop and global test) */
#include "common.h"
extern "C" void func_000DF900(void);
extern "C" void func_000FC7F0(void);
extern "C" void func_0051F240(void);
extern "C" void func_0051F3C0(void);
extern "C" void func_0051F3F0(void);
extern "C" void func_0051F680(void);
extern "C" void func_005202E0(void);
extern "C" void func_005202F0(void);
#pragma schedule off
extern "C" asm void func_000DFFB0(void) {
    addiu sp, sp, -0x120
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a2, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a1, zero
    swc1 $f20, 0x0(sp)
    lbu v1, 0xA04(a0)
    mov.s $f21, $f12
    bnez v1, L000E02A8
    mov.s $f20, $f13
    jal func_0051F240
    nop
    addiu a0, zero, 0x7
L000E0004:
    sll v0, a0, 2
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v1, s1, v0
    sb zero, 0x4(v1)
    slti v0, a0, 0x1F
    bnez v0, L000E0004
    sw zero, 0x0(v1)
    lw a0, 0xA00(s1)
    beqz a0, L000E0078
    daddu v0, zero, zero
    lw v1, 0x54(a0)
    lw a1, 0x50(a0)
    b L000E0070
    addiu a2, sp, 0xB0
L000E0044:
    bnel a0, zero, L000E0054
    dsll32 v1, v1, 0
    b L000E0078
    nop
L000E0054:
    addiu a1, a1, -0x1
    dsra32 v1, v1, 0
    addiu v0, v0, 0x1
    lw a0, 0x0(v1)
    sw a0, 0x0(a2)
    addiu v1, v1, 0x4
    addiu a2, a2, 0x4
L000E0070:
    bgtzl a1, L000E0044
    slti a0, v0, 0x18
L000E0078:
    daddu a3, zero, zero
    addiu a1, zero, 0x1
    b L000E00CC
    addiu a0, zero, 0x6
L000E0088:
    beqz v1, L000E00AC
    daddu a2, zero, zero
    sll a2, a3, 2
    lw v1, 0x48(v1)
    addu a2, a2, sp
    lw a2, 0xB0(a2)
    sll a2, a2, 2
    addu v1, v1, a2
    lw a2, 0x0(v1)
L000E00AC:
    sll v1, a3, 2
    addu v1, v1, a3
    sll v1, v1, 4
    addiu a3, a3, 0x1
    addu v1, s1, v1
    sb a1, 0x234(v1)
    sw a0, 0x230(v1)
    sw a2, 0x23C(v1)
L000E00CC:
    slt v1, a3, v0
    bnel v1, zero, L000E0088
    lw v1, 0xA00(s1)
    lw v1, -0x5208(gp)
    beqz v1, L000E00EC
    daddu v0, zero, zero
    jal func_000FC7F0
    daddu a0, zero, zero
L000E00EC:
    beql v0, zero, L000E0104
    daddu s5, zero, zero
    lw v0, 0xDC(v0)
    jal func_005202E0
    addiu a0, v0, 0x100
    daddu s5, zero, zero
L000E0104:
    daddu s4, zero, zero
    b L000E01F4
    addiu s3, zero, 0x2
L000E0110:
    addu v0, v0, s3
    sll v0, v0, 4
    addu a0, s1, v0
    lbu v0, 0x4(a0)
    beql v0, zero, L000E01F4
    addiu s3, s3, 0x1
    lui v0, 0x7A
    sll v1, s5, 2
    addiu v0, v0, 0x6D00
    addu v0, v0, v1
    lw s2, 0x0(v0)
    lw v1, 0x0(a0)
    addiu v0, zero, 0x2
    beql v1, v0, L000E01AC
    addiu a1, a0, 0xC
    addiu v0, zero, 0x1
    beql v1, v0, L000E0198
    lwc1 $f12, 0xC(a0)
    addiu v0, zero, 0x6
    beql v1, v0, L000E016C
    daddu a1, a0, zero
    b L000E01F0
    nop
L000E016C:
    daddu a2, s2, zero
    daddu a0, s1, zero
    daddu a3, s0, zero
    mov.s $f12, $f21
    daddu t0, s6, zero
    jal func_000DF900
    mov.s $f13, $f20
    bnel v0, zero, L000E01D0
    addiu s5, s5, 0x1
    b L000E01F0
    nop
L000E0198:
    lwc1 $f14, 0x14(a0)
    jal func_0051F3C0
    lwc1 $f13, 0x10(a0)
    b L000E01F0
    daddiu s4, zero, 0x1
L000E01AC:
    beqz a1, L000E01F0
    nop
    lw a2, 0x8(a0)
    jal func_0051F680
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_0051F3F0
    addiu a1, zero, 0x1
    addiu s5, s5, 0x1
L000E01D0:
    lui v1, 0x7A
    addiu v1, v1, 0x6D00
    sll a0, s5, 2
    addu v1, v1, a0
    addiu v0, zero, 0x8
    lw v1, 0x0(v1)
    beq v1, v0, L000E0200
    nop
L000E01F0:
    addiu s3, s3, 0x1
L000E01F4:
    slti v0, s3, 0x20
    bnel v0, zero, L000E0110
    sll v0, s3, 2
L000E0200:
    bnez s5, L000E0280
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
L000E0280:
    bnez s4, L000E0298
    nop
    lwc1 $f13, 0x10(s1)
    lwc1 $f14, 0x14(s1)
    jal func_0051F3C0
    lwc1 $f12, 0xC(s1)
L000E0298:
    jal func_005202F0
    nop
    addiu v1, zero, 0x1
    sb v1, 0xA04(s1)
L000E02A8:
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
    addiu sp, sp, 0x120
}
#pragma schedule on

