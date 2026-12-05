/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00135B70(void);
extern "C" void func_0013EB80(void);
extern "C" void func_00149EE0(void);
extern "C" void func_0014E080(void);
extern "C" void func_00681230(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_001360E0(void) {
    addiu sp, sp, -0x60
    lui v0, 0x500
    sd ra, 0x30(sp)
    ori v1, v0, 0x4
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw a0, 0x0(a1)
    beq a0, v1, L00136174
    daddu s0, a1, zero
    ori v0, v0, 0x2
    beql a0, v0, L00136134
    lw a0, 0x80(s2)
    lui v1, 0x800
    ori v0, v1, 0x10
    beql a0, v0, L0013624C
    lw v0, 0x4(s0)
    b L001361C4
    sw a0, 0x48(sp)
L00136134:
    jal func_00149EE0
    addiu a1, zero, 0x33
    lw a2, 0x4(s0)
    lui a1, 0x7B
    daddu a0, v0, zero
    jal func_00681230
    addiu a1, a1, -0x48A0
    lw a0, 0x80(s2)
    jal func_00149EE0
    addiu a1, zero, -0x1
    lw a0, 0x80(s2)
    daddu a1, v0, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    b L00136250
    lui v1, 0x800
L00136174:
    lw a0, 0x80(s2)
    jal func_00149EE0
    addiu a1, zero, 0x33
    lwc1 $f12, 0x4(s0)
    jal func_00688688
    daddu s0, v0, zero
    lui a1, 0x7B
    daddu a0, s0, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, -0x4898
    lw a0, 0x80(s2)
    jal func_00149EE0
    addiu a1, zero, -0x1
    lw a0, 0x80(s2)
    daddu a1, v0, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    b L0013624C
    nop
L001361C4:
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4C(sp)
    lw v0, 0x48(sp)
    and v0, v0, v1
    beql v0, zero, L001361F0
    addiu a0, sp, 0x48
    lw v1, 0x4C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    addiu a0, sp, 0x48
L001361F0:
    jal func_0014E080
    nop
    lw a0, 0x80(s2)
    daddu a1, v0, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    lw v1, 0x48(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0013624C
    daddu v0, s0, zero
    lw v1, 0x4C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00136248
    sw v0, 0x4(v1)
    lw a0, 0x4C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00136248:
    daddu v0, s0, zero
L0013624C:
    lui v1, 0x800
L00136250:
    sw v0, 0x5C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00136270
    sw a0, 0x58(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00136270:
    lw a0, 0x0(s1)
    lui v0, 0x500
    ori v1, v0, 0x4
    beql a0, v1, L001362E8
    lw a0, 0x80(s2)
    ori v0, v0, 0x2
    beql a0, v0, L001362A8
    lw a0, 0x80(s2)
    lui v1, 0x800
    ori v0, v1, 0x10
    beql a0, v0, L001363BC
    lw v0, 0x4(s1)
    b L00136334
    sw a0, 0x40(sp)
L001362A8:
    jal func_00149EE0
    addiu a1, zero, 0x33
    lw a2, 0x4(s1)
    lui a1, 0x7B
    daddu a0, v0, zero
    jal func_00681230
    addiu a1, a1, -0x48A0
    lw a0, 0x80(s2)
    jal func_00149EE0
    addiu a1, zero, -0x1
    lw a0, 0x80(s2)
    daddu a1, v0, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    b L001363C0
    lui v1, 0x800
L001362E8:
    jal func_00149EE0
    addiu a1, zero, 0x33
    lwc1 $f12, 0x4(s1)
    jal func_00688688
    daddu s0, v0, zero
    lui a1, 0x7B
    daddu a0, s0, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, -0x4898
    lw a0, 0x80(s2)
    jal func_00149EE0
    addiu a1, zero, -0x1
    lw a0, 0x80(s2)
    daddu a1, v0, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    b L001363BC
    nop
L00136334:
    lwc1 $f0, 0x4(s1)
    swc1 $f0, 0x44(sp)
    lw v0, 0x40(sp)
    and v0, v0, v1
    beql v0, zero, L00136360
    addiu a0, sp, 0x40
    lw v1, 0x44(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    addiu a0, sp, 0x40
L00136360:
    jal func_0014E080
    nop
    lw a0, 0x80(s2)
    daddu a1, v0, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    lw v1, 0x40(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001363BC
    daddu v0, s0, zero
    lw v1, 0x44(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001363B8
    sw v0, 0x4(v1)
    lw a0, 0x44(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001363B8:
    daddu v0, s0, zero
L001363BC:
    lui v1, 0x800
L001363C0:
    sw v0, 0x54(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001363E0
    sw a0, 0x50(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001363E0:
    lw v1, 0x5C(sp)
    lui a1, 0x7B
    lw v0, 0x54(sp)
    daddu a0, s2, zero
    addiu a1, a1, -0x4860
    addiu a2, v1, 0x1C
    jal func_00135B70
    addiu a3, v0, 0x1C
    lw a0, 0x50(sp)
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L0013643C
    lw a0, 0x58(sp)
    lw a0, 0x54(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00136438
    sw v1, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00136438:
    lw a0, 0x58(sp)
L0013643C:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00136474
    ld ra, 0x30(sp)
    lw a0, 0x5C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00136470
    sw v1, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00136470:
    ld ra, 0x30(sp)
L00136474:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

