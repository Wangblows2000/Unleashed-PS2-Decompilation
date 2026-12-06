/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_000FC7F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001F94C0(void);
extern "C" void Message_MsgGetBattleChain_MakeSharedPtr(void);
extern "C" void Message_MsgGetBattleStatus_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_003BA2E0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu a0, zero, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f21, $f12
    jal func_000FC7F0
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xD0
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, -0x5D40
    jal Message_MsgGetBattleChain_MakeSharedPtr
    sw v0, 0xCC(sp)
    lw v1, 0x108(sp)
    lw v0, 0x10C(sp)
    sw v1, 0xE8(sp)
    beqz v0, L003BA384
    sw v0, 0xEC(sp)
    lw v1, 0xEC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003BA384:
    lw a3, 0x344(s0)
    lui a1, 0x7F
    addiu a0, s0, 0x20
    addiu a1, a1, 0x1B90
    addiu a2, zero, 0x9D
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xE8
    lw s1, 0xEC(sp)
    beql s1, zero, L003BA3F0
    lw v0, 0x108(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L003BA3EC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L003BA3EC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L003BA3EC:
    lw v0, 0x108(sp)
L003BA3F0:
    lw s3, 0x10(v0)
    jal Message_MsgGetBattleStatus_MakeSharedPtr
    addiu a0, sp, 0x100
    lw v1, 0x100(sp)
    lw v0, 0x104(sp)
    sw v1, 0xE0(sp)
    beqz v0, L003BA420
    sw v0, 0xE4(sp)
    lw v1, 0xE4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003BA420:
    lw a3, 0x344(s0)
    lui a1, 0x7F
    addiu a0, s0, 0x20
    addiu a1, a1, 0x1B90
    addiu a2, zero, 0xA2
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xE0
    lw s0, 0xE4(sp)
    beql s0, zero, L003BA48C
    lw a2, 0x100(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003BA488
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003BA488
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003BA488:
    lw a2, 0x100(sp)
L003BA48C:
    lbu v0, 0x40(s4)
    lbu a1, 0x10(a2)
    lwc1 $f20, 0x18(a2)
    lbu v1, 0x12(a2)
    lbu a0, 0x11(a2)
    sltu s2, zero, a1
    lbu a1, 0x13(a2)
    sltu s0, zero, v1
    sltu s1, zero, a0
    andi v1, a1, 0x1
    sltu a0, zero, v1
    andi v1, a1, 0xC
    sltu s5, zero, a0
    sltu v1, zero, v1
    sltu s6, zero, v1
    andi v1, a1, 0x2
    sltu v1, zero, v1
    beqz v0, L003BA4F0
    sltu s7, zero, v1
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnez v0, L003BA510
    nop
L003BA4F0:
    daddu s3, zero, zero
    daddu s2, zero, zero
    daddu s1, zero, zero
    daddu s0, zero, zero
    mtc1 zero, $f20
    daddu s5, zero, zero
    daddu s6, zero, zero
    daddu s7, zero, zero
L003BA510:
    lui a2, 0x89
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xD0
    jal func_000ED300
    addiu a2, a2, 0x1010
    addiu a0, sp, 0xA0
    addiu a1, s4, 0x30
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    lw a0, 0x0(s4)
    bnel a0, zero, L003BA748
    addiu v1, zero, 0x1
    lwc1 $f0, -0x6270(gp)
    lui v1, 0x3F80
    mtc1 v1, $f1
    nop
    mul.s $f0, $f0, $f21
    c.lt.s $f1, $f0
    bc1fl L003BA570
    mov.s $f1, $f0
L003BA570:
    lwc1 $f0, 0x1C(s4)
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f1
    bc1t L003BA590
    neg.s $f4, $f0
    b L003BA598
    lwc1 $f2, 0x1C(s4)
L003BA590:
    mov.s $f3, $f1
    lwc1 $f2, 0x1C(s4)
L003BA598:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f1
    nop
    adda.s $f0, $f2
    madd.s $f0, $f4, $f3
    swc1 $f0, 0x1C(s4)
    lwc1 $f0, -0x626C(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f1, $f0
    bc1fl L003BA5C8
    mov.s $f1, $f0
L003BA5C8:
    lwc1 $f0, 0x20(s4)
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f1
    bc1t L003BA5E8
    neg.s $f4, $f0
    b L003BA5F0
    lwc1 $f2, 0x20(s4)
L003BA5E8:
    mov.s $f3, $f1
    lwc1 $f2, 0x20(s4)
L003BA5F0:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f1
    nop
    adda.s $f0, $f2
    madd.s $f0, $f4, $f3
    swc1 $f0, 0x20(s4)
    lwc1 $f0, -0x6268(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f1, $f0
    bc1fl L003BA620
    mov.s $f1, $f0
L003BA620:
    lwc1 $f0, 0x24(s4)
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f1
    bc1t L003BA640
    neg.s $f4, $f0
    b L003BA648
    lwc1 $f2, 0x24(s4)
L003BA640:
    mov.s $f3, $f1
    lwc1 $f2, 0x24(s4)
L003BA648:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f1
    nop
    adda.s $f0, $f2
    madd.s $f0, $f4, $f3
    swc1 $f0, 0x24(s4)
    lwc1 $f0, -0x6264(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f1, $f0
    bc1fl L003BA678
    mov.s $f1, $f0
L003BA678:
    lwc1 $f0, 0x28(s4)
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f1
    bc1t L003BA698
    neg.s $f4, $f0
    b L003BA6A0
    lwc1 $f2, 0x28(s4)
L003BA698:
    mov.s $f3, $f1
    lwc1 $f2, 0x28(s4)
L003BA6A0:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f1
    nop
    adda.s $f0, $f2
    madd.s $f0, $f4, $f3
    swc1 $f0, 0x28(s4)
    lwc1 $f0, -0x6274(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f1, $f0
    bc1fl L003BA6D0
    mov.s $f1, $f0
L003BA6D0:
    lwc1 $f0, 0x18(s4)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f1
    bc1t L003BA6F0
    neg.s $f3, $f0
    b L003BA6F8
    lwc1 $f1, 0x18(s4)
L003BA6F0:
    mov.s $f2, $f1
    lwc1 $f1, 0x18(s4)
L003BA6F8:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x18(s4)
    lw v1, 0x4(s4)
    slt v1, v1, s3
    beql v1, zero, L003BA72C
    andi a0, v1, 0xFF
    lw v1, -0x6280(gp)
    slt v1, s3, v1
    xori v1, v1, 0x1
    andi a0, v1, 0xFF
L003BA72C:
    addiu v1, zero, 0x1
    bnel a0, v1, L003BAA60
    sw s3, 0x4(s4)
    sw v1, 0x0(s4)
    sw zero, 0x10(s4)
    b L003BAA5C
    sw zero, 0x14(s4)
L003BA748:
    bne a0, v1, L003BAA5C
    nop
    lwc1 $f0, -0x6270(gp)
    lui v1, 0x3F80
    mtc1 v1, $f4
    mul.s $f0, $f0, $f21
    c.lt.s $f4, $f0
    bc1fl L003BA76C
    mov.s $f4, $f0
L003BA76C:
    lwc1 $f1, 0x1C(s4)
    lui v1, 0x3F80
    mtc1 v1, $f0
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L003BA794
    sub.s $f3, $f0, $f1
    b L003BA79C
    lwc1 $f1, 0x1C(s4)
L003BA794:
    mov.s $f2, $f4
    lwc1 $f1, 0x1C(s4)
L003BA79C:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f4
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x1C(s4)
    lwc1 $f0, -0x626C(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f4, $f0
    bc1fl L003BA7C8
    mov.s $f4, $f0
L003BA7C8:
    lwc1 $f1, 0x20(s4)
    lui v1, 0x3F80
    mtc1 v1, $f0
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L003BA7F0
    sub.s $f3, $f0, $f1
    b L003BA7F8
    lwc1 $f1, 0x20(s4)
L003BA7F0:
    mov.s $f2, $f4
    lwc1 $f1, 0x20(s4)
L003BA7F8:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f4
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x20(s4)
    lwc1 $f0, -0x6268(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f4, $f0
    bc1fl L003BA824
    mov.s $f4, $f0
L003BA824:
    lwc1 $f1, 0x24(s4)
    lui v1, 0x3F80
    mtc1 v1, $f0
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L003BA84C
    sub.s $f3, $f0, $f1
    b L003BA854
    lwc1 $f1, 0x24(s4)
L003BA84C:
    mov.s $f2, $f4
    lwc1 $f1, 0x24(s4)
L003BA854:
    lui v1, 0x3F80
    mtc1 zero, $f0
    mtc1 v1, $f4
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x24(s4)
    lwc1 $f0, -0x6264(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f4, $f0
    bc1fl L003BA880
    mov.s $f4, $f0
L003BA880:
    lwc1 $f1, 0x28(s4)
    lui v1, 0x3F80
    mtc1 v1, $f0
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L003BA8A8
    sub.s $f3, $f0, $f1
    b L003BA8B0
    lwc1 $f1, 0x28(s4)
L003BA8A8:
    mov.s $f2, $f4
    lwc1 $f1, 0x28(s4)
L003BA8B0:
    lui a2, 0x3F80
    mtc1 zero, $f0
    lui a1, 0x76
    lui a0, 0x76
    lui v1, 0x76
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x28(s4)
    lwc1 $f2, 0x1AD8(a1)
    lwc1 $f0, 0x1ADC(a0)
    lwc1 $f1, 0x1AE0(v1)
    swc1 $f2, 0xF0(sp)
    swc1 $f0, 0xF4(sp)
    lwc1 $f0, -0x6274(gp)
    mtc1 a2, $f4
    mul.s $f0, $f0, $f21
    c.lt.s $f4, $f0
    bc1f L003BA904
    swc1 $f1, 0xF8(sp)
    b L003BA90C
    lw v1, 0x14(s4)
L003BA904:
    mov.s $f4, $f0
    lw v1, 0x14(s4)
L003BA90C:
    mtc1 zero, $f2
    lwc1 $f0, 0x18(s4)
    c.le.s $f2, $f4
    sll v1, v1, 2
    addu v1, v1, sp
    lwc1 $f1, 0xF0(v1)
    bc1t L003BA934
    sub.s $f3, $f1, $f0
    b L003BA93C
    lwc1 $f1, 0x18(s4)
L003BA934:
    mov.s $f2, $f4
    lwc1 $f1, 0x18(s4)
L003BA93C:
    andi a2, s2, 0xFF
    mtc1 zero, $f0
    addiu v1, zero, 0x1
    daddu a1, zero, zero
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x18(s4)
    lwc1 $f0, 0x10(s4)
    add.s $f0, $f0, $f21
    bne a2, v1, L003BA96C
    swc1 $f0, 0x10(s4)
    andi a1, v1, 0xFF
L003BA96C:
    addiu v1, zero, 0x1
    bne a2, v1, L003BA97C
    daddu a0, zero, zero
    andi a0, v1, 0xFF
L003BA97C:
    andi a2, s1, 0xFF
    addiu v1, zero, 0x1
    bnel a2, v1, L003BA994
    andi a3, s0, 0xFF
    andi a0, v1, 0xFF
    andi a3, s0, 0xFF
L003BA994:
    addiu a2, zero, 0x1
    bne a3, a2, L003BA9B4
    daddu v1, zero, zero
    lwc1 $f0, -0x6278(gp)
    c.lt.s $f0, $f20
    bc1fl L003BA9B8
    andi a3, s5, 0xFF
    andi v1, a2, 0xFF
L003BA9B4:
    andi a3, s5, 0xFF
L003BA9B8:
    addiu a2, zero, 0x1
    bnel a3, a2, L003BA9CC
    andi a3, s6, 0xFF
    andi v1, a2, 0xFF
    andi a3, s6, 0xFF
L003BA9CC:
    addiu a2, zero, 0x1
    bnel a3, a2, L003BA9E0
    andi a3, s7, 0xFF
    andi v1, a2, 0xFF
    andi a3, s7, 0xFF
L003BA9E0:
    addiu a2, zero, 0x1
    bnel a3, a2, L003BA9F4
    lwc1 $f1, 0x10(s4)
    andi v1, a2, 0xFF
    lwc1 $f1, 0x10(s4)
L003BA9F4:
    lwc1 $f0, -0x627C(gp)
    c.le.s $f0, $f1
    bc1fl L003BAA0C
    andi a2, a1, 0xFF
    daddiu v1, zero, 0x1
    andi a2, a1, 0xFF
L003BAA0C:
    addiu a1, zero, 0x1
    bnel a2, a1, L003BAA38
    andi a1, a0, 0xFF
    lw a1, 0x14(s4)
    addiu a1, a1, 0x1
    slti at, a1, 0x3
    bnez at, L003BAA34
    sw a1, 0x14(s4)
    addiu a1, zero, 0x2
    sw a1, 0x14(s4)
L003BAA34:
    andi a1, a0, 0xFF
L003BAA38:
    addiu a0, zero, 0x1
    bnel a1, a0, L003BAA4C
    andi a0, v1, 0xFF
    sw zero, 0x10(s4)
    andi a0, v1, 0xFF
L003BAA4C:
    addiu v1, zero, 0x1
    bne a0, v1, L003BAA5C
    nop
    sw zero, 0x0(s4)
L003BAA5C:
    sw s3, 0x4(s4)
L003BAA60:
    lw s0, 0x104(sp)
    beql s0, zero, L003BAAB0
    lw s0, 0x10C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003BAAAC
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003BAAAC
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003BAAAC:
    lw s0, 0x10C(sp)
L003BAAB0:
    beqz s0, L003BAAF8
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003BAAF8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003BAAF8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003BAAF8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    ld ra, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

