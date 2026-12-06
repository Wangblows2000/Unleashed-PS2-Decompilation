/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_001DA790(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_00260250(void);
extern "C" void func_00260990(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFBD0(void);
extern "C" void func_002AFC50(void);
extern "C" void func_003EBB20(void);
extern "C" void func_003EBB40(void);
extern "C" void func_003EBB60(void);
extern "C" void func_00517E30(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00251C40(void) {
    addiu sp, sp, -0x390
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a3, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    daddu s1, a2, zero
    addiu a0, sp, 0x350
    addiu a1, s3, 0x80
    jal func_001FA490
    sq s0, 0x0(sp)
    jal func_001FA0A0
    addiu a0, sp, 0x310
    daddu s0, zero, zero
    sll v0, s0, 1
L00251C8C:
    daddu a1, s2, zero
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, s3, v0
    addiu s4, v0, 0x2E80
    jal func_003EBB60
    daddu a0, s4, zero
    beql v0, zero, L0025211C
    daddu a0, s4, zero
    addiu v0, zero, 0x5
    bnel s2, v0, L00251CD0
    addiu v0, zero, 0x4
    addiu a0, sp, 0x310
    jal func_001FA490
    addiu a1, sp, 0x350
    b L00251F38
    daddu a0, s4, zero
L00251CD0:
    bnel s2, v0, L00251CFC
    lui v0, 0x76
    lui v0, 0x76
    sll v1, s0, 3
    addiu v0, v0, -0x2090
    addu v0, v0, v1
    lw a1, 0x4(v0)
    jal func_00260250
    addiu a0, s3, 0x860
    b L00251D18
    daddu a2, v0, zero
L00251CFC:
    sll v1, s0, 3
    addiu v0, v0, -0x2090
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00260250
    addiu a0, s3, 0x860
    daddu a2, v0, zero
L00251D18:
    addiu a0, s3, 0x860
    jal func_00260990
    addiu a1, sp, 0x310
    addiu v0, zero, 0x3
    beq s2, v0, L00251D48
    nop
    addiu v0, zero, 0x4
    beq s2, v0, L00251D48
    nop
    addiu v0, zero, 0x8
    bnel s2, v0, L00251D98
    addiu v0, zero, 0x1
L00251D48:
    lui a1, 0x7C
    addiu a0, sp, 0x2D0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x2D0
    jal func_001F9F50
    addiu a1, zero, -0x3FFF
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x350
    jal func_001FA500
    addiu a2, sp, 0x310
    addiu a0, sp, 0x220
    addiu a1, sp, 0x1E0
    jal func_001FA500
    addiu a2, sp, 0x2D0
    addiu a0, sp, 0x310
    jal func_001FA490
    addiu a1, sp, 0x220
    b L00251F34
    nop
L00251D98:
    beql s2, v0, L00251DB0
    lw v0, -0x5208(gp)
    addiu v0, zero, 0x9
    bnel s2, v0, L00251F1C
    addiu a0, sp, 0x70
    lw v0, -0x5208(gp)
L00251DB0:
    lw v0, 0x0(v0)
    beql v0, zero, L00251DC0
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L00251DC0:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x2C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x2CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2AC(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x260
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x1D0
    jal func_001F9D00
    addiu a1, sp, 0x310
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x350
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x2B0
    jal func_001DA790
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2C0
    sw v0, 0x1AC(sp)
    addiu a2, sp, 0x2B0
    jal func_000ED2F0
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x180
    addiu a1, sp, 0x2A0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    jal Vec3_Normalize
    sw v0, 0x19C(sp)
    lwc1 $f12, -0x7B10(gp)
    addiu a0, sp, 0x130
    jal func_0016F6E0
    addiu a1, sp, 0x2A0
    addiu a0, sp, 0x140
    jal func_001FA410
    addiu a1, sp, 0x130
    addiu a0, sp, 0x260
    jal func_001FA490
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    sw v0, 0x13C(sp)
    jal func_001FA500
    addiu a2, sp, 0x350
    addiu a0, sp, 0xF0
    addiu a1, sp, 0xB0
    jal func_001FA500
    addiu a2, sp, 0x310
    addiu a0, sp, 0x310
    jal func_001FA490
    addiu a1, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    b L00251F34
    sw v0, 0x2CC(sp)
L00251F1C:
    addiu a1, sp, 0x350
    jal func_001FA500
    addiu a2, sp, 0x310
    addiu a0, sp, 0x310
    jal func_001FA490
    addiu a1, sp, 0x70
L00251F34:
    daddu a0, s4, zero
L00251F38:
    jal func_003EBB20
    daddu a1, s2, zero
    beql v0, zero, L002520A0
    sll v1, s0, 2
    sll v0, s0, 2
    addu s4, s5, v0
    lw v0, 0x0(s4)
    bltzl v0, L00251FC8
    addiu v0, zero, 0x1
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00251FB4
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00251FA4
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00251FA4:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00251FB4:
    jal func_002AFBD0
    lw a1, 0x0(s4)
    addiu v0, zero, -0x1
    sw v0, 0x0(s4)
    addiu v0, zero, 0x1
L00251FC8:
    beql s2, v0, L00251FE0
    lb v1, 0x33B4(s3)
    addiu v0, zero, 0x9
    bnel s2, v0, L00251FFC
    addiu v0, zero, 0x3
    lb v1, 0x33B4(s3)
L00251FE0:
    addiu v0, zero, 0x1
    beql v1, v0, L0025202C
    addiu s1, zero, 0x13D
    beql v1, zero, L00252030
    lw v0, -0x4D3C(gp)
    b L0025202C
    addiu s1, zero, 0x142
L00251FFC:
    beql s2, v0, L00252014
    lb v1, 0x33B4(s3)
    addiu v0, zero, 0x8
    bne s2, v0, L0025202C
    nop
    lb v1, 0x33B4(s3)
L00252014:
    addiu v0, zero, 0x1
    beql v1, v0, L0025202C
    addiu s1, zero, 0x13E
    beqz v1, L0025202C
    nop
    addiu s1, zero, 0x143
L0025202C:
    lw v0, -0x4D3C(gp)
L00252030:
    bnel v0, zero, L00252084
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252074
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252074:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252084:
    daddu a1, s1, zero
    addiu a2, sp, 0x310
    daddu a3, s3, zero
    jal func_002AF780
    daddu t0, zero, zero
    b L002521A8
    sw v0, 0x0(s4)
L002520A0:
    addu s4, s5, v1
    lw v1, 0x0(s4)
    bltzl v1, L002521AC
    addiu s0, s0, 0x1
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252108
    lw a1, 0x0(s4)
    lb v0, -0x5284(gp)
    bnez v0, L002520F8
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L002520F8:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s4)
L00252108:
    lw a0, -0x4D3C(gp)
    jal func_002AFA30
    addiu a2, sp, 0x310
    b L002521A8
    nop
L0025211C:
    jal func_003EBB40
    daddu a1, s2, zero
    beqz v0, L002521A8
    nop
    sll v1, s0, 2
    addu s4, s5, v1
    lw v1, 0x0(s4)
    bltz v1, L002521A8
    nop
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00252198
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00252188
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xFE0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00252188:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00252198:
    jal func_002AFC50
    lw a1, 0x0(s4)
    addiu v1, zero, -0x1
    sw v1, 0x0(s4)
L002521A8:
    addiu s0, s0, 0x1
L002521AC:
    slti v1, s0, 0x2
    bnel v1, zero, L00251C8C
    sll v0, s0, 1
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x390
}
#pragma schedule on

