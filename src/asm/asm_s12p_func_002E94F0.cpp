/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000E9D30(void);
extern "C" void func_000ED300(void);
extern "C" void func_00182E50(void);
extern "C" void func_00184920(void);
extern "C" void func_001EC500(void);
extern "C" void func_001F9760(void);
extern "C" void func_002D6230(void);
extern "C" void CVector_Construct48(void);
extern "C" void CVector_Destruct54(void);
extern "C" void func_002E9BD0(void);
extern "C" void func_002EA060(void);
extern "C" void func_002EA150(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_002E94F0(void) {
    addiu sp, sp, -0x120
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x28(a0)
    lw a0, 0x20(v0)
    jal func_002D6230
    daddu s3, a1, zero
    daddu s0, v0, zero
    sw zero, 0xE0(sp)
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, 0x3788
    sb zero, 0xF0(sp)
    jal func_00182E50
    sw v0, 0xEC(sp)
    lw a0, 0xD0(s0)
    andi s1, v0, 0xFF
    lw t9, 0x1C(a0)
    lw t9, 0x17C(t9)
    jalr ra, t9
    addiu a1, sp, 0xE0
    beqz s1, L002E9580
    nop
    lbu v1, 0xF0(sp)
    beql v1, zero, L002E9590
    daddu a0, s0, zero
L002E9580:
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    b L002E9984
    sw v1, 0xEC(sp)
L002E9590:
    jal func_00184920
    nop
    andi v1, v0, 0xFF
    beql v1, zero, L002E95C4
    lui v0, 0x85
    lwc1 $f1, 0x24(s4)
    lwc1 $f3, 0x0(s3)
    mtc1 zero, $f0
    lwc1 $f2, 0x20(s4)
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    b L002E9624
    swc1 $f0, 0x24(s4)
L002E95C4:
    sw zero, 0xC0(sp)
    addiu v0, v0, 0x2A48
    sb zero, 0xD0(sp)
    sw v0, 0xCC(sp)
    sb zero, 0xD1(sp)
    sb zero, 0xD2(sp)
    lw a0, 0xD0(s0)
    lw t9, 0x1C(a0)
    lw t9, 0xCC(t9)
    jalr ra, t9
    addiu a1, sp, 0xC0
    lbu v1, 0xD0(sp)
    bnel v1, zero, L002E960C
    lwc1 $f1, 0x24(s4)
    lbu v1, 0xD1(sp)
    beqz v1, L002E9618
    nop
    lwc1 $f1, 0x24(s4)
L002E960C:
    lwc1 $f0, -0x7DE0(gp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x24(s4)
L002E9618:
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    sw v1, 0xCC(sp)
L002E9624:
    lui a0, 0x85
    lui v1, 0x3F80
    addiu a0, a0, -0x59D0
    sw a0, 0xEC(sp)
    mtc1 v1, $f0
    lwc1 $f1, 0x24(s4)
    c.lt.s $f1, $f0
    bc1tl L002E9918
    lw s0, 0x34(s4)
    addiu s6, sp, 0xF8
    b L002E98F8
    addiu s5, s4, 0x30
L002E9654:
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x3F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    sub.s $f1, $f1, $f0
    lwc1 $f0, -0x6708(gp)
    jal func_00680488
    mul.s $f20, $f0, $f1
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x3F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    sub.s $f1, $f1, $f0
    lwc1 $f0, -0x6708(gp)
    jal func_00680488
    mul.s $f22, $f0, $f1
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x3F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    sub.s $f1, $f1, $f0
    lwc1 $f0, -0x6708(gp)
    jal func_00680488
    mul.s $f21, $f0, $f1
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    sw v0, 0xBC(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    addiu a0, zero, 0x40
    daddu s2, zero, zero
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beql s0, zero, L002E9790
    addiu a0, zero, 0x20
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0xAC(sp)
    addiu a2, sp, 0xA0
    swc1 $f20, 0xA0(sp)
    addiu s2, zero, 0x1
    swc1 $f22, 0xA4(sp)
    jal func_000ED300
    swc1 $f21, 0xA8(sp)
    lw a0, 0x28(s4)
    lw t9, 0x1C(a0)
    lw t9, 0x48(t9)
    jalr ra, t9
    daddu s1, s2, zero
    daddu a0, s0, zero
    daddu a1, v0, zero
    addiu a2, sp, 0x90
    addiu a3, s4, 0x10
    jal CVector_Construct48
    addiu t0, sp, 0xB0
    daddu s0, v0, zero
    addiu a0, zero, 0x20
L002E9790:
    sw s0, 0xF8(sp)
    jal func_000D6BD0
    sw zero, 0xFC(sp)
    beql v0, zero, L002E97D0
    sw v0, 0xFC(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, 0x3770
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s0, 0x18(v0)
    sw v0, 0xFC(sp)
L002E97D0:
    bnel v0, zero, L002E9808
    addiu a0, s6, 0x4
    daddu a0, s0, zero
    jal CVector_Destruct54
    addiu a1, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x100(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x100(sp)
    addiu a0, s6, 0x4
L002E9808:
    daddu a1, s0, zero
    jal func_000E9D30
    daddu a2, s0, zero
    beqz s1, L002E9828
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
L002E9828:
    beql s2, zero, L002E9840
    addiu a0, sp, 0x108
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x108
L002E9840:
    addiu a1, s4, 0x2C
    addiu a2, sp, 0x104
    addiu a3, sp, 0xF8
    jal func_002EA150
    sw s5, 0x104(sp)
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui a0, 0x3F00
    cvt.s.w $f1, $f0
    lui a1, 0x3000
    lui v1, 0x3F80
    mtc1 a1, $f0
    nop
    mul.s $f3, $f0, $f1
    mtc1 v1, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    mtc1 a0, $f2
    lwc1 $f0, 0x24(s4)
    msub.s $f1, $f2, $f3
    sub.s $f0, $f0, $f1
    swc1 $f0, 0x24(s4)
    lw s0, 0xFC(sp)
    beqz s0, L002E98EC
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002E98EC
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002E98EC
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002E98EC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
L002E98F8:
    lwc1 $f1, 0x24(s4)
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L002E9654
    nop
    lw s0, 0x34(s4)
L002E9918:
    b L002E996C
    addiu s1, s4, 0x30
L002E9920:
    dsra32 v0, v0, 0
    lwc1 $f12, 0x0(s3)
    lw s5, 0x8(v0)
    jal func_001EC500
    lw s2, 0x4(v0)
    daddu a0, s5, zero
    jal func_002E9BD0
    mov.s $f12, $f0
    bnel v0, zero, L002E9968
    dsll32 s0, s2, 0
    dsll32 v0, s0, 0
    addiu a0, sp, 0x110
    dsra32 v0, v0, 0
    addiu a1, s4, 0x2C
    sw v0, 0x10C(sp)
    jal func_002EA060
    addiu a2, sp, 0x10C
    dsll32 s0, s2, 0
L002E9968:
    dsra32 s0, s0, 0
L002E996C:
    dsll32 a0, s0, 0
    dsll32 v1, s1, 0
    dsra32 a0, a0, 0
    dsra32 v1, v1, 0
    bnel a0, v1, L002E9920
    dsll32 v0, s0, 0
L002E9984:
    ld ra, 0x80(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

