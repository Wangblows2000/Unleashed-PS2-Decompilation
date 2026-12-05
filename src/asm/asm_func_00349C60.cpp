/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010B540(void);
extern "C" void func_00349540(void);
extern "C" void func_00349A80(void);
extern "C" void func_0034BEF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00349C60(void) {
    addiu sp, sp, -0x1E0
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
    sw a0, 0x1A0(sp)
    sw a1, 0x1B0(sp)
    sw a2, 0x1C0(sp)
    sw a3, 0x1D0(sp)
    lw v1, 0x1C0(sp)
    beqz v1, L0034A508
    nop
    lw v1, 0x1A0(sp)
    sw v1, 0x148(sp)
    lui v1, 0x555
    ori a0, v1, 0x5555
    sw a0, 0x144(sp)
    lw v1, 0x144(sp)
    sw v1, 0x140(sp)
    lw a0, 0x140(sp)
    sw a0, 0x13C(sp)
    lw v1, 0x13C(sp)
    sw v1, 0x19C(sp)
    lw s6, 0x1C0(sp)
    lw s5, 0x19C(sp)
    sltu at, s5, s6
    bnez at, L00349D08
    nop
    lw v1, 0x1A0(sp)
    lw a1, 0x4(v1)
    lw a0, 0x19C(sp)
    lw v1, 0x1C0(sp)
    subu v1, a0, v1
    sltu at, v1, a1
    beqz at, L00349D2C
    nop
L00349D08:
    lui v0, 0x78
    lw a0, -0x8A0(v0)
    lw a0, 0xC(a0)
    lui a1, 0x7D
    addiu a1, a1, 0x5840
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L00349D2C:
    lw v1, 0x1A0(sp)
    sw v1, 0x138(sp)
    lw s5, 0x138(sp)
    lw v1, 0x0(s5)
    sw v1, 0x134(sp)
    lw v1, 0x1A0(sp)
    lw a0, 0x4(v1)
    lw v1, 0x1C0(sp)
    addu a0, a0, v1
    lw v1, 0x134(sp)
    sltu at, v1, a0
    bnez at, L0034A1B0
    nop
    lw a0, 0x1A0(sp)
    addiu v1, a0, 0x8
    sw v1, 0x130(sp)
    lw v1, 0x1A0(sp)
    lw a0, 0x4(v1)
    sll v1, a0, 1
    addu s6, v1, a0
    sll s5, s6, 4
    lw v1, 0x130(sp)
    lw v1, 0x0(v1)
    addu v1, v1, s5
    sw v1, 0x12C(sp)
    lw s4, 0x12C(sp)
    lw v1, 0x1B0(sp)
    subu a0, s4, v1
    addiu v1, zero, 0x30
    div a0, v1
    mflo v1
    sw v1, 0x198(sp)
    lw s0, 0x1D0(sp)
    lw a0, 0x1C0(sp)
    lw v1, 0x198(sp)
    sltu at, v1, a0
    beqz at, L00349EC4
    nop
    daddu fp, s4, zero
    b L00349E2C
    nop
L00349DD0:
    lw v0, 0x1A0(sp)
    sw v0, 0x128(sp)
    addiu a0, zero, 0x30
    daddu a1, fp, zero
    jal func_0010B540
    nop
    sw v0, 0x124(sp)
    lw v1, 0x124(sp)
    beqz v1, L00349E0C
    nop
    lw a0, 0x124(sp)
    lw a1, 0x1D0(sp)
    jal func_00349A80
    nop
    sw v0, 0x124(sp)
L00349E0C:
    addiu fp, fp, 0x30
    lw a0, 0x1C0(sp)
    addiu v1, a0, -0x1
    sw v1, 0x1C0(sp)
    lw a0, 0x1A0(sp)
    lw a1, 0x4(a0)
    addiu v1, a1, 0x1
    sw v1, 0x4(a0)
L00349E2C:
    lw a0, 0x1C0(sp)
    lw v1, 0x198(sp)
    sltu at, v1, a0
    bnez at, L00349DD0
    nop
    lw v1, 0x1B0(sp)
    sw v1, 0x194(sp)
    b L00349EAC
    nop
L00349E50:
    lw v0, 0x1A0(sp)
    sw v0, 0x120(sp)
    addiu a0, zero, 0x30
    daddu a1, fp, zero
    jal func_0010B540
    nop
    sw v0, 0x11C(sp)
    lw v1, 0x11C(sp)
    beqz v1, L00349E8C
    nop
    lw a0, 0x11C(sp)
    lw a1, 0x194(sp)
    jal func_00349A80
    nop
    sw v0, 0x11C(sp)
L00349E8C:
    lw v1, 0x194(sp)
    addiu v1, v1, 0x30
    sw v1, 0x194(sp)
    addiu fp, fp, 0x30
    lw a0, 0x1A0(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L00349EAC:
    lw v1, 0x194(sp)
    sltu v1, v1, s4
    bnez v1, L00349E50
    nop
    b L0034A0BC
    nop
L00349EC4:
    lw a0, 0x1C0(sp)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 4
    subu v1, s4, v1
    sw v1, 0x190(sp)
    sw s4, 0x18C(sp)
    b L00349F4C
    nop
L00349EE8:
    lw v0, 0x1A0(sp)
    sw v0, 0x118(sp)
    addiu a0, zero, 0x30
    lw a1, 0x18C(sp)
    jal func_0010B540
    nop
    sw v0, 0x114(sp)
    lw v1, 0x114(sp)
    beqz v1, L00349F24
    nop
    lw a0, 0x114(sp)
    lw a1, 0x190(sp)
    jal func_00349A80
    nop
    sw v0, 0x114(sp)
L00349F24:
    lw v1, 0x190(sp)
    addiu v1, v1, 0x30
    sw v1, 0x190(sp)
    lw v1, 0x18C(sp)
    addiu v1, v1, 0x30
    sw v1, 0x18C(sp)
    lw a0, 0x1A0(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L00349F4C:
    lw v1, 0x190(sp)
    sltu v1, v1, s4
    bnez v1, L00349EE8
    nop
    lw a0, 0x198(sp)
    lw v1, 0x1C0(sp)
    subu a0, a0, v1
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 4
    subu v1, s4, v1
    sltu at, s0, v1
    bnez at, L00349FA4
    nop
    sltu at, s0, s4
    beqz at, L00349FA4
    nop
    lw a0, 0x1C0(sp)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 4
    addu s0, s0, v1
L00349FA4:
    sw s4, 0x16C(sp)
    lw a0, 0x198(sp)
    lw v1, 0x1C0(sp)
    subu a0, a0, v1
    sll v1, a0, 1
    addu v1, v1, a0
    sll a0, v1, 4
    lw v1, 0x1B0(sp)
    addu v1, v1, a0
    sw v1, 0x170(sp)
    b L0034A0A8
    nop
L00349FD4:
    lw v1, 0x170(sp)
    addiu s1, v1, -0x30
    sw s1, 0x170(sp)
    lw v1, 0x16C(sp)
    addiu s3, v1, -0x30
    sw s3, 0x16C(sp)
    lbu v1, 0x0(s1)
    sb v1, 0x0(s3)
    lwc1 $f0, 0x4(s1)
    swc1 $f0, 0x4(s3)
    lwc1 $f0, 0x8(s1)
    swc1 $f0, 0x8(s3)
    lw v1, 0xC(s1)
    sw v1, 0xC(s3)
    lw v1, 0x10(s1)
    sw v1, 0x10(s3)
    lwc1 $f0, 0x14(s1)
    swc1 $f0, 0x14(s3)
    lwc1 $f0, 0x18(s1)
    swc1 $f0, 0x18(s3)
    lwc1 $f0, 0x1C(s1)
    swc1 $f0, 0x1C(s3)
    addiu a0, s3, 0x20
    addiu v1, s1, 0x20
    beq a0, v1, L0034A0A0
    nop
    addiu v0, s1, 0x28
    sw v0, 0x110(sp)
    lw v1, 0x24(s1)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x110(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0x10C(sp)
    addiu v0, s1, 0x28
    sw v0, 0x108(sp)
    lw v0, 0x108(sp)
    lw v0, 0x0(v0)
    sw v0, 0x104(sp)
    addiu v0, sp, 0x158
    addiu v1, sp, 0x15C
    lbu v0, 0x0(v0)
    sb v0, 0x0(v1)
    addiu a0, s3, 0x20
    lw a1, 0x104(sp)
    lw a2, 0x10C(sp)
    lb a3, 0x15C(sp)
    jal func_00349540
    nop
L0034A0A0:
    lw v1, 0x2C(s1)
    sw v1, 0x2C(s3)
L0034A0A8:
    lw a0, 0x170(sp)
    lw v1, 0x1B0(sp)
    sltu at, v1, a0
    bnez at, L00349FD4
    nop
L0034A0BC:
    lw v1, 0x1C0(sp)
    sw v1, 0x168(sp)
    lw s2, 0x1B0(sp)
    b L0034A19C
    nop
L0034A0D0:
    lbu v1, 0x0(s0)
    sb v1, 0x0(s2)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(s2)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(s2)
    lw v1, 0xC(s0)
    sw v1, 0xC(s2)
    lw v1, 0x10(s0)
    sw v1, 0x10(s2)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x14(s2)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0x18(s2)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0x1C(s2)
    addiu a0, s2, 0x20
    addiu v1, s0, 0x20
    beq a0, v1, L0034A184
    nop
    addiu v0, s0, 0x28
    sw v0, 0x100(sp)
    lw v1, 0x24(s0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x100(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0xFC(sp)
    addiu v0, s0, 0x28
    sw v0, 0xF8(sp)
    lw v0, 0xF8(sp)
    lw v0, 0x0(v0)
    sw v0, 0xF4(sp)
    addiu v0, sp, 0x150
    addiu v1, sp, 0x154
    lbu v0, 0x0(v0)
    sb v0, 0x0(v1)
    addiu a0, s2, 0x20
    lw a1, 0xF4(sp)
    lw a2, 0xFC(sp)
    lb a3, 0x154(sp)
    jal func_00349540
    nop
L0034A184:
    lw v1, 0x2C(s0)
    sw v1, 0x2C(s2)
    addiu s2, s2, 0x30
    lw v1, 0x168(sp)
    addiu v1, v1, -0x1
    sw v1, 0x168(sp)
L0034A19C:
    lw v1, 0x168(sp)
    bnez v1, L0034A0D0
    nop
    b L0034A508
    nop
L0034A1B0:
    lw v0, 0x1A0(sp)
    sw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    sw v0, 0x180(sp)
    sw zero, 0xA8(sp)
    sw zero, 0xAC(sp)
    sw zero, 0xB0(sp)
    lw v0, 0x1A0(sp)
    lw v1, 0x4(v0)
    lw v0, 0x1C0(sp)
    addu v0, v1, v0
    sw v0, 0x188(sp)
    lw v0, 0x1A0(sp)
    sw v0, 0xEC(sp)
    lw v0, 0xEC(sp)
    lw v0, 0x0(v0)
    beqz v0, L0034A214
    nop
    lw v0, 0x1A0(sp)
    sw v0, 0xE8(sp)
    lw v0, 0xE8(sp)
    lw v0, 0x0(v0)
    sw v0, 0xE4(sp)
    b L0034A21C
    nop
L0034A214:
    addiu v0, zero, 0x1
    sw v0, 0xE4(sp)
L0034A21C:
    lw s7, 0xE4(sp)
    b L0034A250
    nop
L0034A228:
    lw v1, 0x19C(sp)
    addiu v0, zero, 0x2
    srl v0, v1, 1
    sltu at, s7, v0
    beqz at, L0034A24C
    nop
    sll s7, s7, 1
    b L0034A250
    nop
L0034A24C:
    lw s7, 0x19C(sp)
L0034A250:
    lw v0, 0x188(sp)
    sltu at, s7, v0
    bnez at, L0034A228
    nop
    addiu v0, sp, 0xA8
    sw v0, 0x17C(sp)
    sll v0, s7, 1
    addu v0, v0, s7
    sll a0, v0, 4
    jal func_000D6BD0
    nop
    sw v0, 0x174(sp)
    lw v0, 0x174(sp)
    bnez v0, L0034A2B0
    nop
    lui v0, 0x78
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    lui a1, 0x7D
    addiu a1, a1, 0x58C0
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L0034A2B0:
    lw v0, 0x174(sp)
    sw v0, 0x178(sp)
    lw v0, 0x178(sp)
    sw v0, 0xB0(sp)
    addiu v0, sp, 0xA8
    sw v0, 0xE0(sp)
    lw v0, 0xE0(sp)
    sw s7, 0x0(v0)
    lw s5, 0xB0(sp)
    lw v0, 0x1A0(sp)
    addiu v0, v0, 0x8
    sw v0, 0xDC(sp)
    lw v0, 0xDC(sp)
    lw v0, 0x0(v0)
    sw v0, 0xD8(sp)
    lw s6, 0xD8(sp)
    lw v0, 0x1A0(sp)
    addiu v0, v0, 0x8
    sw v0, 0xD4(sp)
    lw v0, 0x1A0(sp)
    lw v1, 0x4(v0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0xD4(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0xD0(sp)
    lw v1, 0xD0(sp)
    sw v1, 0x184(sp)
    b L0034A388
    nop
L0034A330:
    addiu v1, sp, 0xA8
    sw v1, 0xCC(sp)
    addiu a0, zero, 0x30
    daddu a1, s5, zero
    jal func_0010B540
    nop
    daddu v1, v0, zero
    sw v1, 0xC8(sp)
    lw v1, 0xC8(sp)
    beqz v1, L0034A374
    nop
    lw a0, 0xC8(sp)
    daddu a1, s6, zero
    jal func_00349A80
    nop
    daddu v1, v0, zero
    sw v1, 0xC8(sp)
L0034A374:
    addiu s6, s6, 0x30
    addiu s5, s5, 0x30
    lw v1, 0xAC(sp)
    addiu a1, v1, 0x1
    sw a1, 0xAC(sp)
L0034A388:
    lw a0, 0x1B0(sp)
    sltu v1, s6, a0
    bnez v1, L0034A330
    nop
    b L0034A408
    nop
L0034A3A0:
    addiu v1, sp, 0xA8
    sw v1, 0xC4(sp)
    addiu a0, zero, 0x30
    daddu a1, s5, zero
    jal func_0010B540
    nop
    daddu a0, v0, zero
    sw a0, 0xC0(sp)
    lw a1, 0xC0(sp)
    beqz a1, L0034A3EC
    nop
    lw v0, 0xC0(sp)
    daddu a0, v0, zero
    lw v0, 0x1D0(sp)
    daddu a1, v0, zero
    jal func_00349A80
    nop
    daddu v1, v0, zero
    sw v1, 0xC0(sp)
L0034A3EC:
    addiu s5, s5, 0x30
    lw v1, 0x1C0(sp)
    addiu v1, v1, -0x1
    sw v1, 0x1C0(sp)
    lw a0, 0xAC(sp)
    addiu v1, a0, 0x1
    sw v1, 0xAC(sp)
L0034A408:
    lw a0, 0x1C0(sp)
    bnez a0, L0034A3A0
    nop
    b L0034A474
    nop
L0034A41C:
    addiu v1, sp, 0xA8
    sw v1, 0xBC(sp)
    addiu a0, zero, 0x30
    daddu a1, s5, zero
    jal func_0010B540
    nop
    daddu v1, v0, zero
    sw v1, 0xB8(sp)
    lw v1, 0xB8(sp)
    beqz v1, L0034A460
    nop
    lw a0, 0xB8(sp)
    daddu a1, s6, zero
    jal func_00349A80
    nop
    daddu v1, v0, zero
    sw v1, 0xB8(sp)
L0034A460:
    addiu s6, s6, 0x30
    addiu s5, s5, 0x30
    lw v1, 0xAC(sp)
    addiu v1, v1, 0x1
    sw v1, 0xAC(sp)
L0034A474:
    lw v1, 0x184(sp)
    sltu s4, s6, v1
    bnez s4, L0034A41C
    nop
    addiu v1, sp, 0xA8
    lw a0, 0x1A0(sp)
    beq v1, a0, L0034A4F4
    nop
    lw v1, 0xA8(sp)
    sw v1, 0x14C(sp)
    lw v1, 0x1A0(sp)
    lw s0, 0x0(v1)
    sw s0, 0xA8(sp)
    lw a0, 0x14C(sp)
    lw v1, 0x1A0(sp)
    sw a0, 0x0(v1)
    lw v0, 0xB0(sp)
    sw v0, 0x164(sp)
    lw a0, 0x1A0(sp)
    lw v0, 0x8(a0)
    sw v0, 0xB0(sp)
    lw v1, 0x164(sp)
    lw a0, 0x1A0(sp)
    sw v1, 0x8(a0)
    lw a1, 0xAC(sp)
    sw a1, 0x160(sp)
    lw v0, 0x1A0(sp)
    lw fp, 0x4(v0)
    sw fp, 0xAC(sp)
    lw a0, 0x160(sp)
    lw v1, 0x1A0(sp)
    sw a0, 0x4(v1)
L0034A4F4:
    addiu a0, sp, 0xA8
    addiu a1, zero, -0x1
    jal func_0034BEF0
    nop
    daddu v1, v0, zero
L0034A508:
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
    addiu sp, sp, 0x1E0
    jr ra
    nop
}
#pragma schedule on

