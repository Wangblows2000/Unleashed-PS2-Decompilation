/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00217990(void);
extern "C" void func_00217B10(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_0034E320(void);
extern "C" void func_00420340(void);
extern "C" void func_00420750(void);
extern "C" void func_00420770(void);
extern "C" void func_004FD360(void);
extern "C" void func_005150F0(void);
extern "C" void func_00515100(void);
extern "C" void func_00681230(void);
extern "C" void func_006FF150(void);
extern "C" void func_006FF170(void);
#pragma schedule off
extern "C" asm void func_005126A0(void) {
    addiu sp, sp, -0x2B0
    addiu v0, zero, 0x14
    sd ra, 0x90(sp)
    addiu v1, sp, 0x290
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    beqz v1, L00512700
    daddu s0, a2, zero
L005126E4:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L005126E4
    nop
L00512700:
    lui v0, 0x81
    lui v1, 0x81
    lw a1, 0x5F00(v0)
    lw a0, 0x5D98(v1)
    lui v0, 0x81
    sw a1, 0x290(sp)
    lw a2, 0x5DB0(v0)
    lui v1, 0x81
    lw v1, 0x5DC8(v1)
    addiu a1, sp, 0x270
    sw a0, 0x294(sp)
    lui v0, 0x81
    addiu a0, zero, 0x14
    lw v0, 0x5DE0(v0)
    sw a2, 0x298(sp)
    sw v1, 0x29C(sp)
    beqz a1, L00512764
    sw v0, 0x2A0(sp)
L00512748:
    sb zero, 0x0(a1)
    addiu a0, a0, -0x1
    addiu a1, a1, 0x1
    nop
    nop
    bnez a0, L00512748
    nop
L00512764:
    lui v0, 0x81
    lui v1, 0x81
    lw a2, 0x60C8(v0)
    lw a1, 0x5E58(v1)
    lui v0, 0x81
    sw a2, 0x270(sp)
    lw a0, 0x5E70(v0)
    lui v1, 0x81
    lw v1, 0x5E88(v1)
    lui a2, 0x77
    sw a1, 0x274(sp)
    addiu a2, a2, -0x74D0
    lui v0, 0x81
    sw a0, 0x278(sp)
    lw v0, 0x5EA0(v0)
    addiu a1, sp, 0x250
    addiu a0, zero, 0x3
    sw v1, 0x27C(sp)
    sw v0, 0x280(sp)
L005127B0:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L005127B0
    addiu a1, a1, 0x8
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    andi s7, s0, 0xFF
    daddu s0, v0, zero
    daddu a1, s7, zero
    jal func_006FF170
    daddu a0, s0, zero
    beql v0, zero, L00512984
    daddu a0, s0, zero
    lw a0, -0x4BF0(gp)
    addiu s0, zero, 0x1
    daddu a1, s7, zero
    addiu a2, sp, 0x220
    daddu s1, zero, zero
    jal func_0034E320
    daddu s6, s0, zero
    lw v0, 0x220(sp)
    lui a1, 0x81
    lw a2, 0x230(sp)
    addiu a0, sp, 0x160
    lw a3, 0x22C(sp)
    addiu a1, a1, 0x6870
    lw t0, 0x228(sp)
    lw t1, 0x234(sp)
    lw t2, 0x238(sp)
    lhu s4, 0x240(sp)
    lbu s5, 0x248(sp)
    lbu fp, 0x249(sp)
    jal func_00681230
    sq v0, 0xA0(sp)
    lui a1, 0x81
    daddu a2, s4, zero
    addiu a0, sp, 0x180
    jal func_00681230
    addiu a1, a1, 0x6890
    lui a1, 0x81
    daddu a2, s5, zero
    addiu a0, sp, 0x1A0
    jal func_00681230
    addiu a1, a1, 0x6898
    jal func_00420340
    nop
    jal func_00420770
    daddu a0, v0, zero
    lui a1, 0x81
    andi a2, v0, 0xFF
    addiu a0, sp, 0x1C0
    jal func_00681230
    addiu a1, a1, 0x6890
    lui a1, 0x81
    daddu a2, fp, zero
    addiu a0, sp, 0x1E0
    jal func_00681230
    addiu a1, a1, 0x68A0
    jal func_00420340
    nop
    jal func_00420750
    daddu a0, v0, zero
    lui a1, 0x81
    andi a2, v0, 0xFF
    addiu a0, sp, 0x200
    jal func_00681230
    addiu a1, a1, 0x6890
    andi s4, s2, 0xFF
    daddu s5, zero, zero
    sll v0, s4, 2
    addu v0, v0, sp
    lw fp, 0x290(v0)
    sll v1, s5, 2
L005128E8:
    sll v0, s5, 5
    addu a0, v1, sp
    daddu a1, fp, zero
    addu v1, v0, sp
    lw v0, 0x250(a0)
    addiu a3, v1, 0x160
    sw v0, 0xD0(sp)
    addiu a0, s3, 0x6B0
    jal func_00218D20
    daddu a2, v0, zero
    lw a2, 0xD0(sp)
    addiu a0, s3, 0x6B0
    jal func_00217B10
    daddu a1, fp, zero
    addiu s5, s5, 0x1
    sltiu v0, s5, 0x6
    bnel v0, zero, L005128E8
    sll v1, s5, 2
    andi v0, s2, 0xFF
    bnel v0, zero, L00512958
    sll v1, v0, 4
    lq v0, 0xA0(sp)
    daddu a0, s3, zero
    addiu a1, s3, 0x144
    jal func_00515100
    sw v0, 0x150(s3)
    b L00512AF0
    nop
L00512958:
    addiu v0, v0, -0x1
    addu a0, v1, s3
    sll v1, v0, 4
    lq v0, 0xA0(sp)
    sw v0, 0x100(a0)
    addu v0, s3, v1
    daddu a0, s3, zero
    jal func_00515100
    addiu a1, v0, 0x104
    b L00512AF0
    nop
L00512984:
    jal func_006FF150
    daddu a1, s7, zero
    beql v0, zero, L00512A48
    andi s4, s2, 0xFF
    andi s4, s2, 0xFF
    addiu s1, zero, 0x1
    sll v0, s4, 2
    daddu s6, zero, zero
    addu v0, v0, sp
    daddu s0, s1, zero
    lw fp, 0x290(v0)
    daddu s5, zero, zero
    sll v0, s5, 2
L005129B8:
    lui a3, 0x81
    addu v0, v0, sp
    addiu a0, s3, 0x6B0
    lw v0, 0x250(v0)
    daddu a1, fp, zero
    addiu a3, a3, 0x68A8
    sw v0, 0xC0(sp)
    jal func_00218D20
    daddu a2, v0, zero
    lw a2, 0xC0(sp)
    addiu a0, s3, 0x6B0
    jal func_00217990
    daddu a1, fp, zero
    addiu s5, s5, 0x1
    sltiu v0, s5, 0x6
    bnel v0, zero, L005129B8
    sll v0, s5, 2
    andi v0, s2, 0xFF
    bnel v0, zero, L00512A20
    sll v1, v0, 4
    daddu a0, s3, zero
    addiu a1, s3, 0x144
    jal func_005150F0
    sw zero, 0x150(s3)
    b L00512AF0
    nop
L00512A20:
    daddu a0, s3, zero
    addiu v0, v0, -0x1
    addu v1, v1, s3
    sll v0, v0, 4
    sw zero, 0x100(v1)
    addu v0, s3, v0
    jal func_005150F0
    addiu a1, v0, 0x104
    b L00512AF0
    nop
L00512A48:
    addiu s1, zero, 0x1
    sll v0, s4, 2
    daddu s0, zero, zero
    addu v0, v0, sp
    daddu s6, s1, zero
    lw fp, 0x290(v0)
    daddu s5, zero, zero
    sll v0, s5, 2
L00512A68:
    lui a3, 0x81
    addu v0, v0, sp
    addiu a0, s3, 0x6B0
    lw v0, 0x250(v0)
    daddu a1, fp, zero
    addiu a3, a3, 0x68A8
    sw v0, 0xB0(sp)
    jal func_00218D20
    daddu a2, v0, zero
    lw a2, 0xB0(sp)
    addiu a0, s3, 0x6B0
    jal func_00217990
    daddu a1, fp, zero
    addiu s5, s5, 0x1
    sltiu v0, s5, 0x6
    bnel v0, zero, L00512A68
    sll v0, s5, 2
    andi v0, s2, 0xFF
    bnel v0, zero, L00512AD0
    sll v1, v0, 4
    daddu a0, s3, zero
    addiu a1, s3, 0x144
    jal func_005150F0
    sw zero, 0x150(s3)
    b L00512AF0
    nop
L00512AD0:
    daddu a0, s3, zero
    addiu v0, v0, -0x1
    addu v1, v1, s3
    sll v0, v0, 4
    sw zero, 0x100(v1)
    addu v0, s3, v0
    jal func_005150F0
    addiu a1, v0, 0x104
L00512AF0:
    lui a1, 0x81
    addiu a2, s7, 0x1
    addiu a0, sp, 0xE0
    jal func_00681230
    addiu a1, a1, 0x6890
    sll s2, s4, 2
    lui a2, 0x81
    addu v0, s2, sp
    addiu a0, s3, 0x6B0
    lw a1, 0x270(v0)
    addiu a2, a2, 0x68B0
    jal func_00218D20
    addiu a3, sp, 0xE0
    addu v0, s2, sp
    lui a2, 0x81
    lw s2, 0x290(v0)
    addiu a0, s3, 0x6B0
    addiu a2, a2, 0x68C0
    daddu a3, s1, zero
    jal func_00218A70
    daddu a1, s2, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x68D0
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x68E0
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x68F0
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6900
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6910
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6920
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6930
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6940
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6950
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6960
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6970
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6980
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6990
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69A0
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69A8
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69B8
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69C8
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69D8
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69E8
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x69F8
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6A08
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x81
    daddu a3, s1, zero
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    jal func_00218A70
    addiu a2, a2, 0x6A10
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6A18
    jal func_00218A70
    daddu a3, s0, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6A28
    jal func_00218A70
    daddu a3, s0, zero
    lui a2, 0x81
    daddu a3, s0, zero
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    jal func_00218A70
    addiu a2, a2, 0x6A38
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6A48
    jal func_00218A70
    daddu a3, s6, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    addiu a2, a2, 0x6A58
    jal func_00218A70
    daddu a3, s6, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s2, zero
    daddu a3, s6, zero
    jal func_00218A70
    addiu a2, a2, 0x6A68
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
    addiu sp, sp, 0x2B0
}
#pragma schedule on

