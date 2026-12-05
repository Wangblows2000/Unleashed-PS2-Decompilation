/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00518230(void);
extern "C" void func_005182D0(void);
extern "C" void func_005182E0(void);
extern "C" void func_00518590(void);
extern "C" void func_00518850(void);
extern "C" void func_005188A0(void);
extern "C" void func_00518910(void);
extern "C" void func_00518AB0(void);
extern "C" void func_0051A470(void);
extern "C" void func_00520C30(void);
extern "C" void func_005294F0(void);
extern "C" void func_00529650(void);
#pragma schedule off
extern "C" asm void func_00527500(void) {
    addiu sp, sp, -0x200
    sll t2, a2, 3
    sd ra, 0xA0(sp)
    addu t2, t2, a2
    sq fp, 0x90(sp)
    sll t1, a2, 1
    sq s7, 0x80(sp)
    addu t1, t1, a2
    sq s6, 0x70(sp)
    sll t2, t2, 4
    sq s5, 0x60(sp)
    sll t1, t1, 4
    sq s4, 0x50(sp)
    daddu s6, zero, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    addu s0, a3, t1
    lw v0, 0x30(a1)
    addu s3, v0, t2
    lw t2, 0x0(s3)
    andi t1, t2, 0x2000
    beqz t1, L005275D8
    daddu s4, a0, zero
    lh t4, 0x6(s3)
    sll t1, t4, 3
    addu t1, t1, t4
    sll t1, t1, 4
    addu t3, v0, t1
    lw t2, 0x0(t3)
    andi t1, t2, 0x4000
    beqz t1, L005275A0
    addiu fp, sp, 0x140
    lh t0, 0x6(t3)
    daddu a0, t4, zero
    addiu s6, zero, 0x1
    b L0052779C
    daddu s5, t3, zero
L005275A0:
    lui t1, 0x1
    and t1, t2, t1
    beql t1, zero, L005277A0
    sll v0, v1, 1
    lh a0, 0x6(t3)
    daddu v1, t4, zero
    addiu s6, zero, 0x2
    sll t0, a0, 3
    addu t0, t0, a0
    sll t0, t0, 4
    addu s5, v0, t0
    lh t0, 0x6(s5)
    b L0052779C
    daddu s7, t3, zero
L005275D8:
    andi t0, t2, 0x4000
    beql t0, zero, L00527610
    andi v1, t2, 0x8000
    daddu a0, a2, zero
    lh t0, 0x6(s3)
    lh a2, 0x8(s3)
    daddu s5, s3, zero
    addiu fp, sp, 0x1C0
    addiu s6, zero, 0x1
    sll t1, a2, 3
    addu t1, t1, a2
    sll t1, t1, 4
    b L0052779C
    addu s3, v0, t1
L00527610:
    beql v1, zero, L00527658
    lui v1, 0x1
    lh v1, 0x8(s3)
    daddu a0, a2, zero
    lh t0, 0x6(s3)
    daddu s5, s3, zero
    addiu fp, sp, 0x1C0
    addiu s6, zero, 0x2
    sll a2, v1, 3
    addu a2, a2, v1
    sll a2, a2, 4
    addu s7, v0, a2
    lh a2, 0x8(s7)
    sll t1, a2, 3
    addu t1, t1, a2
    sll t1, t1, 4
    b L0052779C
    addu s3, v0, t1
L00527658:
    and v1, t2, v1
    beql v1, zero, L005276A4
    lh a2, 0x6(s3)
    daddu v1, a2, zero
    lh a0, 0x6(s3)
    lh a2, 0x8(s3)
    daddu s7, s3, zero
    addiu fp, sp, 0x180
    addiu s6, zero, 0x2
    sll t0, a2, 3
    addu t1, t0, a2
    sll t0, a0, 3
    sll t1, t1, 4
    addu t0, t0, a0
    sll t0, t0, 4
    addu s5, v0, t0
    lh t0, 0x6(s5)
    b L0052779C
    addu s3, v0, t1
L005276A4:
    addiu v0, zero, -0x1
    beql a2, v0, L005276C0
    lw a1, -0x4150(gp)
    jal func_00527500
    nop
    b L005276CC
    lwc1 $f12, 0x0(s0)
L005276C0:
    jal func_005182E0
    nop
    lwc1 $f12, 0x0(s0)
L005276CC:
    daddu a0, s4, zero
    lwc1 $f13, 0x4(s0)
    lwc1 $f14, 0x8(s0)
    jal func_005188A0
    daddu a1, s4, zero
    lw v1, 0x0(s3)
    andi v0, v1, 0x1000
    beql v0, zero, L00527704
    lui v0, 0x1C
    lw a1, -0x4150(gp)
    jal func_00518AB0
    daddu a0, s4, zero
    b L00527770
    daddu a0, s4, zero
L00527704:
    and v0, v1, v0
    beqz v0, L0052776C
    nop
    lui v0, 0x4
    and v0, v1, v0
    beql v0, zero, L00527730
    lw v1, 0x0(s3)
    daddu a0, s4, zero
    jal func_0051A470
    daddu a1, zero, zero
    lw v1, 0x0(s3)
L00527730:
    lui v0, 0x8
    and v0, v1, v0
    beql v0, zero, L00527750
    lw v1, 0x0(s3)
    daddu a0, s4, zero
    jal func_0051A470
    addiu a1, zero, 0x1
    lw v1, 0x0(s3)
L00527750:
    lui v0, 0x10
    and v0, v1, v0
    beqz v0, L0052776C
    nop
    daddu a0, s4, zero
    jal func_0051A470
    addiu a1, zero, 0x2
L0052776C:
    daddu a0, s4, zero
L00527770:
    daddu a1, s4, zero
    jal func_00518590
    addiu a2, s0, 0x10
    lwc1 $f12, 0x20(s0)
    daddu a0, s4, zero
    lwc1 $f13, 0x24(s0)
    lwc1 $f14, 0x28(s0)
    jal func_00518850
    daddu a1, s4, zero
    b L005279FC
    ld ra, 0xA0(sp)
L0052779C:
    sll v0, v1, 1
L005277A0:
    sll t1, a0, 1
    addu v0, v0, v1
    addu a0, t1, a0
    sll v0, v0, 4
    sll v1, a0, 4
    addu s1, a3, v0
    addu s2, a3, v1
    sll v0, a2, 1
    addiu a0, sp, 0x1C0
    addu v0, v0, a2
    sll v0, v0, 4
    daddu a2, t0, zero
    jal func_00527500
    addu s0, a3, v0
    jal func_00520C30
    addiu a0, sp, 0x100
    lwc1 $f12, 0x0(s2)
    addiu a0, sp, 0x100
    lwc1 $f13, 0x4(s2)
    lwc1 $f14, 0x8(s2)
    jal func_005188A0
    daddu a1, a0, zero
    addiu a0, sp, 0x100
    addiu a2, s2, 0x10
    jal func_00518590
    daddu a1, a0, zero
    lwc1 $f12, 0x20(s2)
    addiu a0, sp, 0x100
    lwc1 $f13, 0x24(s2)
    lwc1 $f14, 0x28(s2)
    jal func_00518850
    daddu a1, a0, zero
    addiu v0, zero, 0x1
    bne s6, v0, L005278D4
    lwc1 $f20, 0x84(s5)
    jal func_00520C30
    addiu a0, sp, 0x140
    lwc1 $f12, 0x0(s0)
    addiu a0, sp, 0x140
    lwc1 $f13, 0x4(s0)
    lwc1 $f14, 0x8(s0)
    jal func_005188A0
    daddu a1, a0, zero
    addiu a0, sp, 0x140
    addiu a2, s0, 0x10
    jal func_00518590
    daddu a1, a0, zero
    lwc1 $f12, 0x20(s0)
    addiu a0, sp, 0x140
    lwc1 $f13, 0x24(s0)
    lwc1 $f14, 0x28(s0)
    jal func_00518850
    daddu a1, a0, zero
    addiu a0, sp, 0xB0
    jal func_005182D0
    addiu a1, sp, 0x140
    lw a1, -0x4150(gp)
    addiu a0, sp, 0xB0
    jal func_00518230
    daddu a2, a0, zero
    addiu a0, sp, 0x140
    jal func_00518910
    addiu a1, sp, 0xB0
    mov.s $f12, $f20
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x100
    jal func_005294F0
    addiu a2, sp, 0x140
    lw v0, 0x0(s3)
    andi v0, v0, 0x1000
    beql v0, zero, L005279F0
    daddu a0, s4, zero
    lw a1, -0x4150(gp)
    jal func_00518AB0
    addiu a0, sp, 0x140
    b L005279EC
    nop
L005278D4:
    addiu v0, zero, 0x2
    bne s6, v0, L005279EC
    nop
    jal func_00520C30
    addiu a0, sp, 0xC0
    lwc1 $f12, 0x0(s1)
    addiu a0, sp, 0x180
    lwc1 $f13, 0x4(s1)
    lwc1 $f14, 0x8(s1)
    jal func_005188A0
    daddu a1, a0, zero
    addiu a0, sp, 0x180
    addiu a2, s1, 0x10
    jal func_00518590
    daddu a1, a0, zero
    lwc1 $f12, 0x20(s1)
    addiu a0, sp, 0x180
    lwc1 $f13, 0x24(s1)
    lwc1 $f14, 0x28(s1)
    jal func_00518850
    daddu a1, a0, zero
    jal func_00520C30
    addiu a0, sp, 0x140
    lwc1 $f12, 0x0(s0)
    addiu a0, sp, 0x140
    lwc1 $f13, 0x4(s0)
    lwc1 $f14, 0x8(s0)
    jal func_005188A0
    daddu a1, a0, zero
    addiu a0, sp, 0x140
    addiu a2, s0, 0x10
    jal func_00518590
    daddu a1, a0, zero
    lwc1 $f12, 0x20(s0)
    addiu a0, sp, 0x140
    lwc1 $f13, 0x24(s0)
    lwc1 $f14, 0x28(s0)
    jal func_00518850
    daddu a1, a0, zero
    addiu a0, sp, 0xB0
    jal func_005182D0
    addiu a1, sp, 0x140
    lw a1, -0x4150(gp)
    addiu a0, sp, 0xB0
    jal func_00518230
    daddu a2, a0, zero
    addiu a0, sp, 0x140
    jal func_00518910
    addiu a1, sp, 0xB0
    lw v1, 0x0(s7)
    lui v0, 0x2
    and v0, v1, v0
    beql v0, zero, L005279B0
    daddu t1, zero, zero
    addiu t1, zero, 0x1
L005279B0:
    lwc1 $f13, 0x84(s7)
    addiu a0, sp, 0x1C0
    mov.s $f12, $f20
    addiu a1, sp, 0x100
    addiu a2, sp, 0x180
    addiu a3, sp, 0xC0
    jal func_00529650
    addiu t0, sp, 0x140
    lw v0, 0x0(s3)
    andi v0, v0, 0x1000
    beqz v0, L005279EC
    nop
    lw a1, -0x4150(gp)
    jal func_00518AB0
    addiu a0, sp, 0x140
L005279EC:
    daddu a0, s4, zero
L005279F0:
    jal func_005182E0
    daddu a1, fp, zero
    ld ra, 0xA0(sp)
L005279FC:
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x200
}
#pragma schedule on

