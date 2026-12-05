/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_00135B70(void);
extern "C" void func_0013FC80(void);
#pragma schedule off
extern "C" asm void func_00140740(void) {
    addiu sp, sp, -0xB0
    lui v0, 0x5041
    sd ra, 0x60(sp)
    ori v0, v0, 0x5254
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw v1, 0x34(a0)
    daddu s0, a3, zero
    addiu a1, sp, 0x90
    addiu a2, zero, 0x4
    sw v1, 0xAC(sp)
    lw v1, 0x3C(a0)
    sw v1, 0xA8(sp)
    lw v1, 0x4C(a0)
    sw v1, 0xA4(sp)
    lw v1, 0x24(a0)
    sw v1, 0xA0(sp)
    lw v1, 0x2C(a0)
    sw v1, 0x9C(sp)
    lw v1, 0x54(a0)
    sw v1, 0x98(sp)
    lw v1, 0x44(a0)
    sw v1, 0x94(sp)
    daddu a0, s1, zero
    jalr ra, s0
    sw v0, 0x90(sp)
    addiu v1, zero, 0x4
    beql v0, v1, L001407E4
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L001407E4:
    bnel v0, zero, L001407F4
    daddu a0, s2, zero
    b L00140FAC
    daddu v0, zero, zero
L001407F4:
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_0013FC80
    addiu a3, s3, 0xC
    bnel v0, zero, L00140814
    daddu a0, s2, zero
    b L00140FAC
    daddu v0, zero, zero
L00140814:
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_0013FC80
    addiu a3, s3, 0x14
    bnel v0, zero, L00140834
    lui v0, 0x5041
    b L00140FAC
    daddu v0, zero, zero
L00140834:
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x8C
    sw v0, 0x8C(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L0014086C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L0014086C:
    bnel v0, zero, L0014087C
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L0014087C:
    addiu a1, sp, 0xAC
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L001408A8
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L001408A8:
    bnel v0, zero, L001408B8
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L001408B8:
    addiu a1, sp, 0xA8
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L001408E4
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L001408E4:
    bnel v0, zero, L001408F4
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L001408F4:
    addiu a1, sp, 0xA4
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140920
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140920:
    bnel v0, zero, L00140930
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L00140930:
    addiu a1, sp, 0xA0
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L0014095C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L0014095C:
    bnel v0, zero, L0014096C
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L0014096C:
    addiu a1, sp, 0x9C
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140998
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140998:
    bnel v0, zero, L001409A8
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L001409A8:
    addiu a1, sp, 0x98
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L001409D4
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L001409D4:
    bnel v0, zero, L001409E4
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L001409E4:
    addiu a1, sp, 0x94
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140A10
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140A10:
    bnel v0, zero, L00140A20
    lui v0, 0x5041
    b L00140FAC
    daddu v0, zero, zero
L00140A20:
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x88
    sw v0, 0x88(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140A58
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140A58:
    bnel v0, zero, L00140A90
    daddu s4, zero, zero
    b L00140FAC
    daddu v0, zero, zero
L00140A68:
    sll v1, s4, 3
    daddu a0, s2, zero
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_0013FC80
    addu a3, v0, v1
    bnel v0, zero, L00140A90
    addiu s4, s4, 0x1
    b L00140FAC
    daddu v0, zero, zero
L00140A90:
    lw v0, 0xAC(sp)
    slt v0, s4, v0
    bnel v0, zero, L00140A68
    lw v0, 0x38(s3)
    lui v0, 0x5041
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x84
    sw v0, 0x84(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140ADC
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140ADC:
    bnel v0, zero, L00140B14
    daddu s4, zero, zero
    b L00140FAC
    daddu v0, zero, zero
L00140AEC:
    sll v1, s4, 3
    daddu a0, s2, zero
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_0013FC80
    addu a3, v0, v1
    bnel v0, zero, L00140B14
    addiu s4, s4, 0x1
    b L00140FAC
    daddu v0, zero, zero
L00140B14:
    lw v0, 0xA8(sp)
    slt v0, s4, v0
    bnel v0, zero, L00140AEC
    lw v0, 0x40(s3)
    lui v0, 0x5041
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x80
    sw v0, 0x80(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140B60
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140B60:
    bnel v0, zero, L00140C0C
    daddu s5, zero, zero
    b L00140FAC
    daddu v0, zero, zero
L00140B70:
    lw v0, 0x50(s3)
    addu v1, v1, s5
    daddu a0, s1, zero
    sll s4, v1, 2
    addiu a2, zero, 0x4
    jalr ra, s0
    addu a1, v0, s4
    addiu v1, zero, 0x4
    beql v0, v1, L00140BAC
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140BAC:
    bnel v0, zero, L00140BBC
    lw v0, 0x50(s3)
    b L00140FAC
    daddu v0, zero, zero
L00140BBC:
    daddu a0, s2, zero
    daddu a1, s1, zero
    daddu a2, s0, zero
    addu v0, v0, s4
    jal func_0013FC80
    addiu a3, v0, 0xC
    bnel v0, zero, L00140BE4
    lw v0, 0x50(s3)
    b L00140FAC
    daddu v0, zero, zero
L00140BE4:
    daddu a0, s2, zero
    daddu a1, s1, zero
    daddu a2, s0, zero
    addu v0, v0, s4
    jal func_0013FC80
    addiu a3, v0, 0x4
    bnel v0, zero, L00140C0C
    addiu s5, s5, 0x1
    b L00140FAC
    daddu v0, zero, zero
L00140C0C:
    lw v0, 0xA4(sp)
    slt v0, s5, v0
    bnel v0, zero, L00140B70
    sll v1, s5, 2
    lui v0, 0x5041
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x7C
    sw v0, 0x7C(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140C58
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140C58:
    bnel v0, zero, L00140D50
    daddu s5, zero, zero
    b L00140FAC
    daddu v0, zero, zero
L00140C68:
    lw v0, 0x28(s3)
    addu v1, v1, s5
    daddu a0, s2, zero
    sll v1, v1, 2
    daddu a1, s1, zero
    addu s4, v0, v1
    daddu a2, s0, zero
    jal func_0013FC80
    daddu a3, s4, zero
    bnel v0, zero, L00140C9C
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L00140C9C:
    addiu a1, s4, 0x10
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140CC8
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140CC8:
    bnel v0, zero, L00140CD8
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L00140CD8:
    addiu a1, s4, 0x8
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140D04
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140D04:
    bnel v0, zero, L00140D14
    addiu a1, s4, 0xC
    b L00140FAC
    daddu v0, zero, zero
L00140D14:
    daddu a0, s1, zero
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140D40
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140D40:
    bnel v0, zero, L00140D50
    addiu s5, s5, 0x1
    b L00140FAC
    daddu v0, zero, zero
L00140D50:
    lw v0, 0xA0(sp)
    slt v0, s5, v0
    bnel v0, zero, L00140C68
    sll v1, s5, 2
    lui v0, 0x5041
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x78
    sw v0, 0x78(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140D9C
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140D9C:
    bnel v0, zero, L00140DAC
    lw v0, 0x9C(sp)
    b L00140FAC
    daddu v0, zero, zero
L00140DAC:
    daddu a0, s1, zero
    lw a1, 0x30(s3)
    sll s4, v0, 3
    jalr ra, s0
    daddu a2, s4, zero
    beql s4, v0, L00140DDC
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140DDC:
    bnel v0, zero, L00140DEC
    lui v0, 0x5041
    b L00140FAC
    daddu v0, zero, zero
L00140DEC:
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x74
    sw v0, 0x74(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140E24
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140E24:
    bnel v0, zero, L00140E34
    lw v0, 0x98(sp)
    b L00140FAC
    daddu v0, zero, zero
L00140E34:
    daddu a0, s1, zero
    addiu a1, s3, 0x58
    sll s4, v0, 3
    jalr ra, s0
    daddu a2, s4, zero
    beql s4, v0, L00140E64
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140E64:
    bnel v0, zero, L00140E74
    lui v0, 0x5041
    b L00140FAC
    daddu v0, zero, zero
L00140E74:
    daddu a0, s1, zero
    ori v0, v0, 0x5254
    addiu a1, sp, 0x70
    sw v0, 0x70(sp)
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140EAC
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140EAC:
    bnel v0, zero, L00140EE8
    daddu s4, zero, zero
    b L00140FAC
    daddu v0, zero, zero
L00140EBC:
    sll v1, s4, 3
    daddu a1, s2, zero
    daddu a2, s1, zero
    addu v0, v0, v1
    lw a0, 0x4(v0)
    jal func_00140740
    daddu a3, s0, zero
    bnel v0, zero, L00140EE8
    addiu s4, s4, 0x1
    b L00140FAC
    daddu v0, zero, zero
L00140EE8:
    lw v0, 0x94(sp)
    slt v0, s4, v0
    bnel v0, zero, L00140EBC
    lw v0, 0x48(s3)
    daddu a0, s1, zero
    addiu a1, s3, 0x1C
    jalr ra, s0
    addiu a2, zero, 0x4
    addiu v1, zero, 0x4
    beql v0, v1, L00140F28
    daddiu v0, zero, 0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140F28:
    bnel v0, zero, L00140F38
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L00140F38:
    addiu a1, s3, 0x20
    jalr ra, s0
    addiu a2, zero, 0x1
    addiu v1, zero, 0x1
    beql v0, v1, L00140F64
    andi v0, v1, 0xFF
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140F64:
    bnel v0, zero, L00140F74
    daddu a0, s1, zero
    b L00140FAC
    daddu v0, zero, zero
L00140F74:
    addiu a1, s3, 0x21
    jalr ra, s0
    addiu a2, zero, 0x1
    addiu v1, zero, 0x1
    beql v0, v1, L00140FA0
    andi v0, v1, 0xFF
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00135B70
    addiu a1, a1, -0x43D0
    daddu v0, zero, zero
L00140FA0:
    bnel v0, zero, L00140FAC
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00140FAC:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

