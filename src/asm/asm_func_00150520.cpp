/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00120E30(void);
extern "C" void func_00135B70(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0014DF20(void);
extern "C" void func_00157010(void);
extern "C" void func_001575E0(void);
extern "C" void func_001576B0(void);
#pragma schedule off
extern "C" asm void func_00150520(void) {
    addiu sp, sp, -0x90
    lui v0, 0x100
    sd ra, 0x50(sp)
    ori v1, v0, 0x1
    sq s4, 0x40(sp)
    addiu v0, zero, -0x1
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, zero, zero
    sw zero, 0x7C(sp)
    beq a2, v0, L001505EC
    sw v1, 0x78(sp)
    lw a0, 0x34(s3)
    lui v0, 0x800
    lw v1, 0x18(s3)
    ori v0, v0, 0x4000
    addu a0, a0, a2
    sll a0, a0, 3
    addu a0, v1, a0
    lw v1, 0x0(a0)
    beql v1, v0, L001505EC
    lw s1, 0x4(a0)
    jal func_0014DF20
    lw a0, 0x0(a0)
    lui a1, 0x7B
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00135B70
    addiu a1, a1, -0x3CC0
    lw v1, 0x78(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001508C8
    daddu v0, zero, zero
    lw v1, 0x7C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001505E0
    sw v0, 0x4(v1)
    lw a0, 0x7C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001505E0:
    daddu v0, zero, zero
    b L001508C8
    nop
L001505EC:
    addiu v0, zero, 0xFF
    beql a3, v0, L0015067C
    lw s4, 0x80(s3)
    lw v0, 0x34(s3)
    lui v1, 0x800
    lw a0, 0x18(s3)
    lw a1, 0x78(sp)
    addu a2, v0, a3
    sll a2, a2, 3
    lw v0, 0x7C(sp)
    addu a0, a0, a2
    lwc1 $f0, 0x4(a0)
    swc1 $f0, 0x7C(sp)
    lw a0, 0x0(a0)
    and v1, a0, v1
    beqz v1, L00150640
    sw a0, 0x78(sp)
    lw a0, 0x7C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L00150640:
    lui v1, 0x800
    and v1, a1, v1
    beqz v1, L00150678
    nop
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00150678
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150678:
    lw s4, 0x80(s3)
L0015067C:
    jal func_0013EAD0
    addiu a0, zero, 0x5C
    daddu s0, v0, zero
    beql s0, zero, L001506A4
    lui v0, 0x800
    daddu a1, s4, zero
    daddu a2, s1, zero
    jal func_00120E30
    daddu a0, s0, zero
    lui v0, 0x800
L001506A4:
    sw s0, 0x6C(sp)
    ori v1, v0, 0x4000
    and v0, v1, v0
    beqz v0, L001506C4
    sw v1, 0x68(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L001506C4:
    lwc1 $f1, 0x4(s2)
    lw a0, 0x0(s2)
    lwc1 $f0, 0x6C(sp)
    lw v1, 0x68(sp)
    lui v0, 0x800
    swc1 $f1, 0x88(sp)
    swc1 $f0, 0x4(s2)
    and v0, v1, v0
    beqz v0, L001506FC
    sw v1, 0x0(s2)
    lw v1, 0x4(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001506FC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00150734
    lw v1, 0x68(sp)
    lw a0, 0x88(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00150730
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150730:
    lw v1, 0x68(sp)
L00150734:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0015076C
    lw v1, 0x4(s2)
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00150768
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150768:
    lw v1, 0x4(s2)
L0015076C:
    lui v0, 0x100
    ori v0, v0, 0x1
    lw v1, 0x38(v1)
    lw v1, 0x88(v1)
    beql v1, v0, L00150818
    lw a2, 0x4(s2)
    sw v0, 0x70(sp)
    daddu a0, s3, zero
    daddu a1, s2, zero
    jal func_001576B0
    sw zero, 0x74(sp)
    daddu a0, s3, zero
    jal func_001576B0
    addiu a1, sp, 0x78
    lw v1, 0x4(s2)
    daddu a0, s3, zero
    lw v0, 0x30(s3)
    addiu a2, zero, 0x2
    addiu t0, sp, 0x70
    daddu t1, zero, zero
    lw v1, 0x38(v1)
    addiu a3, v0, -0x2
    jal func_00157010
    addiu a1, v1, 0x88
    daddu a0, s3, zero
    jal func_001575E0
    addiu a1, zero, 0x2
    lw v1, 0x70(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150814
    nop
    lw v1, 0x74(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150814
    sw v0, 0x4(v1)
    lw a0, 0x74(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150814:
    lw a2, 0x4(s2)
L00150818:
    lwc1 $f0, 0x7C(sp)
    lui v0, 0x800
    lwc1 $f1, 0x48(a2)
    lw a0, 0x44(a2)
    addiu a1, a2, 0x44
    swc1 $f0, 0x48(a2)
    lw v1, 0x78(sp)
    swc1 $f1, 0x84(sp)
    and v0, v1, v0
    beqz v0, L00150854
    sw v1, 0x44(a2)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00150854:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0015088C
    lw v1, 0x78(sp)
    lw a0, 0x84(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00150888
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150888:
    lw v1, 0x78(sp)
L0015088C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001508C8
    addiu v0, zero, 0x1
    lw v1, 0x7C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001508C4
    sw v0, 0x4(v1)
    lw a0, 0x7C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001508C4:
    addiu v0, zero, 0x1
L001508C8:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

