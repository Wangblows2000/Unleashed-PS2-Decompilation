/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00164070(void);
extern "C" void func_00164090(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA490(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002EDED0(void);
extern "C" void func_002F9530(void);
extern "C" void func_0037D6E0(void);
extern "C" void func_0037E400(void);
extern "C" void func_0037F060(void);
extern "C" void func_0037F170(void);
extern "C" void func_0037F2E0(void);
extern "C" void func_00380570(void);
extern "C" void func_003806C0(void);
extern "C" void func_0039C070(void);
extern "C" void func_0039CCF0(void);
extern "C" void func_00405E10(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003859F0(void) {
    addiu sp, sp, -0x140
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    sw zero, 0xB00(v0)
    daddu s0, v0, zero
    lw v0, 0xA18(v0)
    beql v0, zero, L00385A3C
    daddu a0, s1, zero
    lwc1 $f0, 0xA80(s0)
    lwc1 $f1, -0x7A90(gp)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0xA80(s0)
    lwc1 $f0, 0xA88(s0)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0xA88(s0)
    daddu a0, s1, zero
L00385A3C:
    jal func_00164090
    nop
    lwc1 $f2, -0x7F04(gp)
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x60(s1)
    mul.s $f1, $f2, $f1
    add.s $f0, $f0, $f1
    jal func_002EDED0
    swc1 $f0, 0x60(s1)
    lwc1 $f1, 0x3C(v0)
    lwc1 $f0, 0x60(s1)
    c.le.s $f0, $f1
    bc1tl L00385A90
    lw a0, 0x5C(s1)
    lw a0, 0x5C(s1)
    addiu v1, zero, 0x2
    beq a0, v1, L00385A8C
    nop
    addiu v1, zero, 0x1
    sw v1, 0x5C(s1)
L00385A8C:
    lw a0, 0x5C(s1)
L00385A90:
    bnel a0, zero, L00385AEC
    addiu v1, zero, 0xA
    jal func_0037F170
    daddu a0, s0, zero
    beql v0, zero, L00385D38
    ld ra, 0x20(sp)
    lw v1, 0xA18(s0)
    beqz v1, L00385D34
    nop
    lui v0, 0x3F80
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x4
    daddu a2, zero, zero
    jal func_0037F060
    daddu a3, zero, zero
    lui v0, 0x40A0
    mtc1 v0, $f12
    jal func_0039C070
    lw a0, 0x594(s0)
    addiu v1, zero, 0xA
    b L00385D34
    sw v1, 0x5C(s1)
L00385AEC:
    bnel a0, v1, L00385B10
    addiu v1, zero, 0x1
    jal func_0037F170
    daddu a0, s0, zero
    beqz v0, L00385D34
    nop
    addiu v1, zero, 0x1
    b L00385D34
    sw v1, 0x5C(s1)
L00385B10:
    bnel a0, v1, L00385CBC
    addiu v1, zero, 0x2
    lw v0, 0xA00(s0)
    bnel v0, v1, L00385B4C
    sw zero, 0xA28(s0)
    lw t9, 0x1C(s0)
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x100
    jal func_00405E10
    addiu a0, sp, 0x100
    sw zero, 0xA28(s0)
L00385B4C:
    sw zero, 0xA3C(s0)
    lw t9, 0x1C(s0)
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x80
    lw a0, 0x594(s0)
    lui a1, 0x7F
    addiu a1, a1, -0x2508
    addiu a2, sp, 0xC0
    jal func_0039CCF0
    addiu a3, sp, 0x80
    jal func_001FA0A0
    addiu a0, sp, 0x40
    addiu a0, sp, 0x30
    jal func_001F9D00
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x40
    jal func_001F9D70
    addiu a1, sp, 0x30
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    bnez v0, L00385C00
    sw v1, 0x3C(sp)
    lb v0, -0x5284(gp)
    bnez v0, L00385BF4
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00385BF4:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00385C00:
    lw a0, -0x4D3C(gp)
    addiu a1, zero, 0x2A
    addiu a2, sp, 0x40
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu v1, zero, -0x1
    bnel v0, v1, L00385C94
    daddu a0, s0, zero
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00385C7C
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00385C6C
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0xCD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00385C6C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00385C7C:
    addiu a1, zero, 0x47
    addiu a2, sp, 0x40
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    daddu a0, s0, zero
L00385C94:
    jal func_003806C0
    nop
    lui v0, 0x1
    daddu a0, s0, zero
    ori a1, v0, 0x1CAE
    jal func_00380570
    daddu a2, zero, zero
    addiu v1, zero, 0x2
    b L00385D34
    sw v1, 0x5C(s1)
L00385CBC:
    bne a0, v1, L00385D34
    nop
    lw v0, 0xB1C(s0)
    bnez v0, L00385D00
    nop
    lw v0, 0x9F0(s0)
    beql v0, zero, L00385CE8
    lhu v0, 0x4(s0)
    jal func_002F9530
    daddu a0, s0, zero
    lhu v0, 0x4(s0)
L00385CE8:
    daddu a0, s0, zero
    ori v0, v0, 0x1
    jal func_0037D6E0
    sh v0, 0x4(s0)
    b L00385D34
    nop
L00385D00:
    blezl v0, L00385D14
    daddu a0, s0, zero
    addiu v0, v0, -0x1
    sw v0, 0xB1C(s0)
    daddu a0, s0, zero
L00385D14:
    jal func_0037D6E0
    nop
    jal func_0037F2E0
    daddu a0, s0, zero
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_0037E400
    addiu a1, a1, -0x24F8
L00385D34:
    ld ra, 0x20(sp)
L00385D38:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

