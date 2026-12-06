/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00118A50(void);
extern "C" void SQInstance_Construct2(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0014B490(void);
extern "C" void func_00156A50(void);
extern "C" void func_00156B00(void);
extern "C" void func_001572A0(void);
extern "C" void SQVM_Push(void);
#pragma schedule off
extern "C" asm void func_00156480(void) {
    addiu sp, sp, -0xC0
    lui v0, 0x100
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    ori a2, v0, 0x1
    sq s0, 0x0(sp)
    lui a0, 0x800
    sw zero, 0xAC(sp)
    ori v0, a0, 0x40
    sw zero, 0xA4(sp)
    sw a2, 0xA8(sp)
    sw a2, 0xA0(sp)
    lw a1, 0x0(a1)
    beql a1, v0, L00156840
    lw s1, 0x4(s4)
    lui v0, 0xA00
    ori v1, v0, 0x8000
    beql a1, v1, L001565D8
    lw s2, 0x4(s4)
    ori v0, v0, 0x20
    beql a1, v0, L00156500
    lw a0, 0x4(s4)
    b L001569B0
    and v0, a2, a0
L00156500:
    jal func_0014B490
    nop
    lui v1, 0xA00
    sw v0, 0x9C(sp)
    ori a0, v1, 0x20
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00156530
    sw a0, 0x98(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00156530:
    lw a0, 0x98(sp)
    lui v1, 0x800
    lw a2, 0xA0(sp)
    lw v0, 0xA4(sp)
    lw a1, 0x9C(sp)
    and v1, a0, v1
    sw a0, 0xA0(sp)
    beqz v1, L00156560
    sw a1, 0xA4(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L00156560:
    lui v1, 0x800
    and v1, a2, v1
    beql v1, zero, L0015659C
    lw v1, 0x98(sp)
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00156598
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156598:
    lw v1, 0x98(sp)
L0015659C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156714
    lw v0, 0xA4(sp)
    lw a0, 0x9C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00156710
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00156710
    nop
L001565D8:
    lw a0, 0x1C(s2)
    lw v0, 0x24(a0)
    beqz v0, L001565F0
    lw s6, 0x80(s5)
    b L001565F4
    addiu v0, v0, -0x1
L001565F0:
    daddu v0, zero, zero
L001565F4:
    sll v1, v0, 3
    lw v0, 0x58(a0)
    addiu v0, v0, 0x34
    addu s1, v0, v1
    jal func_0013EAD0
    daddu a0, s1, zero
    daddu s0, v0, zero
    beql s0, zero, L00156630
    lw v0, 0x1C(s2)
    daddu a1, s6, zero
    daddu a0, s0, zero
    daddu a2, s2, zero
    jal SQInstance_Construct2
    daddu a3, s1, zero
    lw v0, 0x1C(s2)
L00156630:
    lw v0, 0x58(v0)
    beql v0, zero, L0015664C
    lui v0, 0xA00
    subu v0, s1, v0
    addu v0, s0, v0
    sw v0, 0x20(s0)
    lui v0, 0xA00
L0015664C:
    sw s0, 0x94(sp)
    ori v1, v0, 0x8000
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00156670
    sw v1, 0x90(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L00156670:
    lw a0, 0x90(sp)
    lui v1, 0x800
    lw a2, 0xA0(sp)
    lw v0, 0xA4(sp)
    lw a1, 0x94(sp)
    and v1, a0, v1
    sw a0, 0xA0(sp)
    beqz v1, L001566A0
    sw a1, 0xA4(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L001566A0:
    lui v1, 0x800
    and v1, a2, v1
    beql v1, zero, L001566DC
    lw v1, 0x90(sp)
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001566D8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001566D8:
    lw v1, 0x90(sp)
L001566DC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00156710
    nop
    lw a0, 0x94(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00156710
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156710:
    lw v0, 0xA4(sp)
L00156714:
    lw v0, 0x18(v0)
    beql v0, zero, L00156754
    lwc1 $f1, 0x4(s3)
    daddu a0, s5, zero
    jal SQVM_Push
    addiu a1, sp, 0xA0
    daddu a1, s4, zero
    jal SQVM_Push
    daddu a0, s5, zero
    lw a1, 0xA4(sp)
    daddu a0, s5, zero
    addiu a2, zero, 0xC
    addiu a3, zero, 0x2
    jal func_001572A0
    addiu t0, sp, 0xA8
    lwc1 $f1, 0x4(s3)
L00156754:
    lw a0, 0x0(s3)
    lwc1 $f0, 0xA4(sp)
    lui v0, 0x800
    swc1 $f1, 0xB4(sp)
    swc1 $f0, 0x4(s3)
    lw v1, 0xA0(sp)
    and v0, v1, v0
    beqz v0, L00156788
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00156788:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001567C0
    lw v1, 0xA0(sp)
    lw a0, 0xB4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001567BC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001567BC:
    lw v1, 0xA0(sp)
L001567C0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001567FC
    lw v1, 0xA8(sp)
    lw v1, 0xA4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001567F8
    sw v0, 0x4(v1)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001567F8:
    lw v1, 0xA8(sp)
L001567FC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156A1C
    addiu v0, zero, 0x1
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00156834
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156834:
    addiu v0, zero, 0x1
    b L00156A1C
    nop
L00156840:
    jal func_00156B00
    daddu a0, s1, zero
    lw a0, 0x14(s1)
    jal func_00156A50
    daddu a1, v0, zero
    daddu s0, v0, zero
    addiu a1, s1, 0x18
    jal func_00118A50
    addiu a0, s0, 0x18
    lui v0, 0x800
    sw s0, 0x8C(sp)
    ori v1, v0, 0x40
    and v0, v1, v0
    beqz v0, L00156888
    sw v1, 0x88(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L00156888:
    lwc1 $f1, 0x4(s3)
    lw a0, 0x0(s3)
    lwc1 $f0, 0x8C(sp)
    lw v1, 0x88(sp)
    lui v0, 0x800
    swc1 $f1, 0xB0(sp)
    swc1 $f0, 0x4(s3)
    and v0, v1, v0
    beqz v0, L001568C0
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001568C0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L001568F8
    lw v1, 0x88(sp)
    lw a0, 0xB0(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001568F4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001568F4:
    lw v1, 0x88(sp)
L001568F8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156930
    lw v1, 0xA0(sp)
    lw a0, 0x8C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0015692C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0015692C:
    lw v1, 0xA0(sp)
L00156930:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0015696C
    lw v1, 0xA8(sp)
    lw v1, 0xA4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00156968
    sw v0, 0x4(v1)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156968:
    lw v1, 0xA8(sp)
L0015696C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156A1C
    addiu v0, zero, 0x1
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001569A4
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001569A4:
    addiu v0, zero, 0x1
    b L00156A1C
    nop
L001569B0:
    beql v0, zero, L001569E0
    lw v1, 0xA8(sp)
    lw v0, 0x4(zero)
    addiu v0, v0, -0x1
    bnez v0, L001569DC
    sw v0, 0x4(zero)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001569DC:
    lw v1, 0xA8(sp)
L001569E0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156A1C
    daddu v0, zero, zero
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00156A18
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156A18:
    daddu v0, zero, zero
L00156A1C:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

