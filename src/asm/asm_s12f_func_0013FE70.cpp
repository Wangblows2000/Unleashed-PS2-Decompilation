/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00135B70(void);
extern "C" void func_00149EE0(void);
extern "C" void func_0014AA80(void);
extern "C" void func_0014DF20(void);
#pragma schedule off
extern "C" asm void func_0013FE70(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    daddu s0, a2, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x8C
    addiu a2, zero, 0x4
    jalr ra, s0
    swc1 $f20, 0x0(sp)
    addiu v1, zero, 0x4
    beql v0, v1, L0013FED0
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L0013FED0:
    bnel v0, zero, L0013FEE0
    lw a0, 0x8C(sp)
    b L00140254
    daddu v0, zero, zero
L0013FEE0:
    lui v0, 0x100
    ori v0, v0, 0x1
    beql a0, v0, L001401BC
    lwc1 $f1, 0x4(s1)
    lui v0, 0x500
    ori v1, v0, 0x4
    beql a0, v1, L00140134
    daddu a0, s2, zero
    ori v0, v0, 0x2
    beql a0, v0, L001400AC
    daddu a0, s2, zero
    lui v0, 0x800
    ori v0, v0, 0x10
    beql a0, v0, L0013FF24
    daddu a0, s2, zero
    b L0014022C
    nop
L0013FF24:
    addiu a1, sp, 0x88
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L0013FF50
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L0013FF50:
    bnel v0, zero, L0013FF60
    lw s4, 0x88(sp)
    b L00140254
    daddu v0, zero, zero
L0013FF60:
    lw a0, 0x80(s3)
    jal func_00149EE0
    daddu a1, s4, zero
    beql s4, zero, L0013FFA8
    daddiu v0, zero, 0x1
    daddu a0, s2, zero
    daddu a1, v0, zero
    jalr ra, s0
    daddu a2, s4, zero
    beq s4, v0, L0013FFA4
    nop
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    b L0013FFA8
    daddu v0, zero, zero
L0013FFA4:
    daddiu v0, zero, 0x1
L0013FFA8:
    bnel v0, zero, L0013FFB8
    lw a0, 0x80(s3)
    b L00140254
    daddu v0, zero, zero
L0013FFB8:
    lw s2, 0x88(sp)
    jal func_00149EE0
    addiu a1, zero, -0x1
    lw s0, 0x80(s3)
    daddu a2, s2, zero
    lw a0, 0x14(s0)
    jal func_0014AA80
    daddu a1, v0, zero
    lui v1, 0x800
    sw s0, 0xC(v0)
    ori a0, v1, 0x10
    sw v0, 0x74(sp)
    and v1, a0, v1
    beqz v1, L00140000
    sw a0, 0x70(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00140000:
    lwc1 $f1, 0x4(s1)
    lw a0, 0x0(s1)
    lwc1 $f0, 0x74(sp)
    lw v1, 0x70(sp)
    lui v0, 0x800
    swc1 $f1, 0x7C(sp)
    swc1 $f0, 0x4(s1)
    and v0, v1, v0
    beqz v0, L00140038
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00140038:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00140070
    lw v1, 0x70(sp)
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014006C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014006C:
    lw v1, 0x70(sp)
L00140070:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00140254
    addiu v0, zero, 0x1
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00140250
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00140250
    nop
L001400AC:
    addiu a1, sp, 0x84
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L001400D8
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L001400D8:
    bnel v0, zero, L001400E8
    lw v1, 0x0(s1)
    b L00140254
    daddu v0, zero, zero
L001400E8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00140120
    lw s0, 0x84(sp)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00140120
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00140120:
    lui v0, 0x500
    sw s0, 0x4(s1)
    ori v0, v0, 0x2
    b L00140250
    sw v0, 0x0(s1)
L00140134:
    addiu a1, sp, 0x80
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140160
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00135B70
    addiu a1, a1, -0x43A0
    daddu v0, zero, zero
L00140160:
    bnel v0, zero, L00140170
    lw v1, 0x0(s1)
    b L00140254
    daddu v0, zero, zero
L00140170:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001401A8
    lwc1 $f20, 0x80(sp)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001401A8
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001401A8:
    lui v0, 0x500
    swc1 $f20, 0x4(s1)
    ori v0, v0, 0x4
    b L00140250
    sw v0, 0x0(s1)
L001401BC:
    lw a0, 0x0(s1)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x78(sp)
    swc1 $f0, 0x4(s1)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L001401F0
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001401F0:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L00140250
    nop
    lw a0, 0x78(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00140250
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00140250
    nop
L0014022C:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00135B70
    addiu a1, a1, -0x4320
    b L00140254
    daddu v0, zero, zero
L00140250:
    addiu v0, zero, 0x1
L00140254:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

