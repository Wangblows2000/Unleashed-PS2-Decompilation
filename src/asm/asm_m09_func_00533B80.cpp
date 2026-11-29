/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_005184C0(void);
extern "C" void func_0051E640(void);
extern "C" void func_00522D90(void);
extern "C" void func_0052BAA0(void);
extern "C" void func_0052BEB0(void);
extern "C" void func_0052C090(void);
extern "C" void func_0052C140(void);
extern "C" void func_0052CF60(void);
extern "C" void func_0052F940(void);
extern "C" void func_005331C0(void);
extern "C" void func_00536A60(void);
#pragma schedule off
extern "C" asm void func_00533B80(void) {
    addiu sp, sp, -0x140
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t0, zero
    sq s6, 0x60(sp)
    daddu s7, a3, zero
    sq s5, 0x50(sp)
    daddu s6, a0, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x4(a1)
    lw s3, 0x8(a1)
    sw a2, 0xB8(sp)
    sw t1, 0xB4(sp)
    sw a1, 0xBC(sp)
    blez v1, L00533F80
    sw zero, 0xA0(sp)
L00533BD4:
    lw v0, 0xA0(sp)
    lui a0, 0x8A
    lui v1, 0x8A
    sw v0, -0x377C(a0)
    lw v0, 0x10(s3)
    sw v0, -0x3780(v1)
    lw v0, 0xBC(sp)
    lw a1, 0x0(v0)
    jal func_0052BEB0
    daddu a0, zero, zero
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x3790(v0)
    lui a3, 0x8A
    lui a1, 0x8A
    lui a2, 0x8A
    sw a0, -0x378C(v1)
    lui v0, 0x8A
    lw t1, 0x18(s3)
    lui a0, 0x8A
    lw t0, -0x3788(v0)
    lui v1, 0x8A
    sw t1, -0x3790(a3)
    lw a3, 0x14(s6)
    lui v0, 0x8A
    lw v0, -0x36DC(v0)
    sll t1, t1, 3
    sw t0, -0x3784(a1)
    addu a1, a3, t1
    andi v0, v0, 0x2
    sw a1, -0x3774(a2)
    lw a1, 0x1C(s3)
    sw a1, -0x3788(a0)
    lw a0, 0x1C(s6)
    sll a1, a1, 3
    addu a0, a0, a1
    beqz v0, L00533D48
    sw a0, -0x3770(v1)
    jal func_0052C090
    nop
    blez fp, L00533F58
    daddu s2, zero, zero
    lw s1, 0xB8(sp)
    daddu s5, s7, zero
    daddu s0, s1, zero
L00533C88:
    lw v1, 0xB4(sp)
    beqz v1, L00533CA0
    nop
    b L00533CB0
    daddu s4, s1, zero
    nop
L00533CA0:
    lw s4, 0x0(s0)
    beqz s4, L00533F40
    nop
    nop
L00533CB0:
    lui v0, 0x8A
    bnez s7, L00533CC4
    sw s4, -0x3768(v0)
    b L00533CC8
    daddu v1, zero, zero
L00533CC4:
    lw v1, 0x0(s5)
L00533CC8:
    lui v0, 0x8A
    beqz v1, L00533CEC
    sw v1, -0x3764(v0)
    lui v0, 0x8A
    lw v0, -0x3780(v0)
    sll v0, v0, 2
    addu v0, v1, v0
    b L00533CF0
    lw a0, 0x0(v0)
L00533CEC:
    daddu a0, zero, zero
L00533CF0:
    jal func_005331C0
    nop
    bnez v0, L00533F40
    nop
    lui v0, 0x8A
    lw v1, 0x20(s3)
    lw a0, -0x3770(v0)
    daddu a2, s4, zero
    lw a3, 0x14(s3)
    sll v1, v1, 3
    lw v0, 0x24(s6)
    jal func_0052C140
    addu a1, v0, v1
    addiu s2, s2, 0x1
    addiu s1, s1, 0x40
    slt v1, s2, fp
    addiu s0, s0, 0x4
    bnez v1, L00533C88
    addiu s5, s5, 0x4
    b L00533F58
    nop
    nop
L00533D48:
    lui v0, 0x8A
    lui a0, 0x8A
    sw zero, -0x3758(v0)
    jal func_00522D90
    addiu a0, a0, -0x3790
    beqz v0, L00533F58
    nop
    lui v1, 0x8A
    lui a0, 0x8A
    lw a1, -0x36CC(v1)
    daddu s2, zero, zero
    lw a0, -0x36C8(a0)
    lui v1, 0x8A
    or a0, a1, a0
    b L00533F48
    sw a0, -0x36CC(v1)
L00533D88:
    lw v1, 0xB4(sp)
    beqz v1, L00533DA8
    nop
    lw v0, 0xB8(sp)
    sll v1, s2, 6
    b L00533DC0
    addu s0, v0, v1
    nop
L00533DA8:
    lw v1, 0xB8(sp)
    sll a0, s2, 2
    addu v1, v1, a0
    lw s0, 0x0(v1)
    beqz s0, L00533F40
    nop
L00533DC0:
    lui v0, 0x8A
    bnez s7, L00533DD4
    sw s0, -0x3768(v0)
    b L00533DE0
    daddu v1, zero, zero
L00533DD4:
    sll v0, s2, 2
    addu v0, s7, v0
    lw v1, 0x0(v0)
L00533DE0:
    lui v0, 0x8A
    beqz v1, L00533E04
    sw v1, -0x3764(v0)
    lui v0, 0x8A
    lw v0, -0x3780(v0)
    sll v0, v0, 2
    addu v0, v1, v0
    b L00533E08
    lw a0, 0x0(v0)
L00533E04:
    daddu a0, zero, zero
L00533E08:
    jal func_005331C0
    nop
    bnez v0, L00533F40
    nop
    lui v0, 0x8A
    lw v0, -0x36EC(v0)
    bnez v0, L00533E48
    nop
    lui a1, 0x77
    addiu a0, sp, 0xC0
    addiu a1, a1, -0x7410
    jal func_005184C0
    daddu a2, s0, zero
    jal func_0052BAA0
    addiu a0, sp, 0xC0
    nop
L00533E48:
    lui a1, 0x8A
    addiu a0, sp, 0x100
    addiu a1, a1, -0x3920
    jal func_005184C0
    daddu a2, s0, zero
    addiu a0, zero, 0x1
    jal func_00536A60
    addiu a1, sp, 0x100
    lui v0, 0x8A
    addiu a1, zero, 0x2
    lw v0, -0x36C8(v0)
    andi v1, v0, 0x1F
    beq v1, a1, L00533EF0
    nop
    addiu v0, zero, 0x3
    beq v1, v0, L00533ED8
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L00533EC8
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L00533EB0
    nop
    b L00533F00
    nop
    nop
L00533EB0:
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s0, zero
    b L00533F00
    nop
    nop
L00533EC8:
    jal func_0051E640
    daddu a0, s0, zero
    b L00533F00
    nop
L00533ED8:
    daddu a1, v0, zero
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s0, zero
    b L00533F00
    nop
L00533EF0:
    daddu a0, s0, zero
    jal func_0051E640
    addiu a1, zero, 0x3
    nop
L00533F00:
    lui v0, 0x8A
    lw a0, -0x3770(v0)
    lw v1, 0x0(a0)
    lui v0, 0xFF
    and v0, v1, v0
    beqz v0, L00533F38
    nop
    lw v1, 0x20(s3)
    lw v0, 0x24(s6)
    sll v1, v1, 3
    jal func_0052F940
    addu a1, v0, v1
    b L00533F40
    nop
L00533F38:
    jal func_0052CF60
    nop
L00533F40:
    addiu s2, s2, 0x1
    nop
L00533F48:
    slt v1, s2, fp
    bnez v1, L00533D88
    nop
    nop
L00533F58:
    lw v1, 0xA0(sp)
    addiu v1, v1, 0x1
    sw v1, 0xA0(sp)
    lw v1, 0xBC(sp)
    lw a0, 0x4(v1)
    lw v1, 0xA0(sp)
    slt v1, v1, a0
    bnez v1, L00533BD4
    addiu s3, s3, 0x24
    nop
L00533F80:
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

