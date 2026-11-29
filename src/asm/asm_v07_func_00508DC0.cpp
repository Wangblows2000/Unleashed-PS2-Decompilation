/* ASM FALLBACK: C attempts did not reproduce the original (scheduling, register order, flag store sequences) */
#include "common.h"
extern "C" void func_005180C0(void);
extern "C" void func_00518310(void);
extern "C" void func_00522DF0(void);
extern "C" void func_005246B0(void);
extern "C" void func_0052AF30(void);
extern "C" void func_00536D00(void);
#pragma schedule off
extern "C" asm void func_00508DC0(void) {
    addiu sp, sp, -0xF0
    lui v0, 0x8A
    sd ra, 0x90(sp)
    lui v1, 0x8A
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, -0x3FB0(v0)
    lwc1 $f2, -0x3FAC(v1)
    lui v0, 0x8A
    swc1 $f0, 0xA0(sp)
    lwc1 $f1, -0x3FA8(v0)
    lwc1 $f0, -0x5704(gp)
    swc1 $f2, 0xA4(sp)
    swc1 $f1, 0xA8(sp)
    swc1 $f0, 0xAC(sp)
    lw a1, 0x18(a0)
    lw v0, 0x24(a0)
    sll v1, a1, 2
    addu v1, v1, a1
    lw v0, 0x3C(v0)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x100
    beqz v0, L00508E90
    daddu s0, a0, zero
    lw a2, 0x8(v1)
    addiu a0, sp, 0xB0
    lw a1, 0x14(s0)
    lw v0, 0x28(s0)
    sll v1, a1, 3
    addu v1, v1, a1
    sll v1, v1, 2
    addu v1, v1, a2
    lw v1, 0x14(v1)
    sll v1, v1, 6
    jal func_00518310
    addu a1, v0, v1
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xB0
    jal func_005180C0
    daddu a2, a0, zero
L00508E90:
    jal func_00536D00
    addiu a0, sp, 0xA0
    lw a2, 0x18(s0)
    lui a0, 0x1
    lw v0, 0x24(s0)
    lw a1, 0x14(s0)
    sll v1, a2, 2
    addu v1, v1, a2
    sll a3, v1, 2
    lw a2, 0x3C(v0)
    lw v1, 0x1C(v0)
    addu a3, a3, a2
    sll v0, a1, 3
    lw a2, 0x8(a3)
    addu v0, v0, a1
    sll a1, v0, 2
    addu a1, a1, a2
    lw v0, 0x0(a3)
    lw a1, 0x1C(a1)
    andi v0, v0, 0x100
    sll a1, a1, 3
    addu v1, a1, v1
    lw v1, 0x4(v1)
    lw a1, 0x0(v1)
    andi v1, a1, 0x3
    sll v1, v1, 11
    beqz v0, L00508F10
    or v1, a0, v1
    andi v0, a1, 0x8
    sll v0, v0, 28
    b L00508F1C
    or a0, v1, v0
L00508F10:
    andi v0, a1, 0x70
    sll v0, v0, 1
    or a0, v1, v0
L00508F1C:
    lui v0, 0x8A
    lui v1, 0x1
    lw a2, -0x36CC(v0)
    ori a1, v1, 0xC000
    lui v1, 0x8A
    lui v0, 0x8A
    sw a1, -0x36AC(v0)
    or v0, a2, a1
    jal func_00522DF0
    sw v0, -0x36CC(v1)
    lw a0, 0x1C(s0)
    addiu v0, zero, 0x400
    lw v1, 0x0(a0)
    beql v1, v0, L00508F60
    lw s5, 0x4(a0)
    b L00508F70
    lw v1, 0x34(s0)
L00508F60:
    addiu s4, s5, 0x44
    addiu s3, s5, 0x3C
    b L00508FA0
    addiu s2, s5, 0x48
L00508F70:
    addiu v0, zero, -0x3
    and v0, v1, v0
    beql v0, zero, L00508F90
    daddu a0, s0, zero
    jal func_0052AF30
    daddu a0, s0, zero
    b L00508F98
    nop
L00508F90:
    jal func_005246B0
    nop
L00508F98:
    b L005090A8
    ld ra, 0x90(sp)
L00508FA0:
    lwc1 $f20, 0x0(s5)
    lw s1, 0x0(s4)
    lwc1 $f21, 0x4(s5)
    lw s6, 0x0(s3)
    lwc1 $f22, 0x8(s5)
    lw s7, 0x0(s2)
    lwc1 $f23, 0xC(s5)
    lui a3, 0x3F80
    lui v0, 0xFFF9
    addiu a2, zero, -0x11
    ori a1, v0, 0xFFFF
    lui a0, 0x6
    sw zero, 0x0(s5)
    addiu v1, zero, -0x3000
    sw a3, 0x4(s5)
    addiu v0, zero, 0x40
    sw zero, 0x8(s5)
    lw a3, 0x0(s4)
    ori a3, a3, 0x40
    and a2, a3, a2
    sw a3, 0x0(s4)
    sw a2, 0x0(s4)
    lw a2, 0x0(s3)
    and a1, a2, a1
    or a0, a1, a0
    sw a1, 0x0(s3)
    and v1, a0, v1
    sw a0, 0x0(s3)
    sw v1, 0x0(s3)
    ori v1, v1, 0x1001
    sw v1, 0x0(s3)
    lw v1, 0x34(s0)
    andi v1, v1, 0x60
    beql v1, v0, L0050904C
    lui v0, 0x80
    addiu v0, zero, 0x60
    beql v1, v0, L00509040
    lui v0, 0x80
    b L00509058
    addiu v1, zero, 0x1
L00509040:
    ori v0, v0, 0x68
    b L00509054
    sw v0, 0x0(s2)
L0050904C:
    ori v0, v0, 0x62
    sw v0, 0x0(s2)
L00509054:
    addiu v1, zero, 0x1
L00509058:
    addiu v0, zero, -0x3
    sw v1, 0x38(s0)
    lw v1, 0x34(s0)
    and v0, v1, v0
    beql v0, zero, L00509080
    daddu a0, s0, zero
    jal func_0052AF30
    daddu a0, s0, zero
    b L0050908C
    swc1 $f20, 0x0(s5)
L00509080:
    jal func_005246B0
    nop
    swc1 $f20, 0x0(s5)
L0050908C:
    swc1 $f21, 0x4(s5)
    swc1 $f22, 0x8(s5)
    swc1 $f23, 0xC(s5)
    sw s1, 0x0(s4)
    sw s6, 0x0(s3)
    sw s7, 0x0(s2)
    ld ra, 0x90(sp)
L005090A8:
    lwc1 $f23, 0xC(sp)
    lq s7, 0x80(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

