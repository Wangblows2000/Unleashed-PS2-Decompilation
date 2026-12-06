/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BEE0(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E960(void);
extern "C" void func_0016EA00(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00184920(void);
extern "C" void func_001856D0(void);
extern "C" void func_001859B0(void);
extern "C" void func_0018A3D0(void);
extern "C" void Message_MsgBeginBoost_MakeSharedPtr(void);
extern "C" void func_0019F300(void);
extern "C" void Message_MsgGetVariable_MakeSharedPtr(void);
extern "C" void func_001E9430(void);
extern "C" void func_001F93C0(void);
extern "C" void func_002D62C0(void);
extern "C" void func_002F1830(void);
#pragma schedule off
extern "C" asm void func_004DC3B0(void) {
    addiu sp, sp, -0x120
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    jal func_00164070
    daddu a0, v0, zero
    daddu s0, v0, zero
    addiu a1, zero, 0xA4
    daddu a0, s0, zero
    sw zero, 0x11C(sp)
    sw zero, 0x118(sp)
    sw zero, 0xF8(sp)
    jal func_0016E2C0
    sw zero, 0xFC(sp)
    lui v1, 0x3F80
    lui v0, 0xBF80
    mtc1 v1, $f12
    mtc1 v0, $f13
    jal func_0018A3D0
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856D0
    addiu a1, zero, 0x14
    daddu a0, s0, zero
    jal func_001856D0
    addiu a1, zero, 0x53
    addiu a0, sp, 0xF0
    jal Message_MsgGetVariable_MakeSharedPtr
    addiu a1, sp, 0x11C
    lw v1, 0xF0(sp)
    lw s2, 0xF4(sp)
    lw v0, 0xFC(sp)
    beq s2, v0, L004DC4B0
    sw v1, 0xF8(sp)
    beql s2, zero, L004DC464
    lw s3, 0xFC(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0xFC(sp)
L004DC464:
    beql s3, zero, L004DC4B0
    sw s2, 0xFC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L004DC4AC
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L004DC4AC
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L004DC4AC:
    sw s2, 0xFC(sp)
L004DC4B0:
    lw s2, 0xF4(sp)
    beql s2, zero, L004DC500
    lw v1, 0xF8(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC4FC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC4FC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004DC4FC:
    lw v1, 0xF8(sp)
L004DC500:
    lw v0, 0xFC(sp)
    sw v1, 0xE8(sp)
    beqz v0, L004DC520
    sw v0, 0xEC(sp)
    lw v1, 0xEC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004DC520:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    addiu a1, a1, 0x5710
    addiu a2, zero, 0x13A
    addiu a3, zero, 0x7
    addiu t0, sp, 0xE8
    jal func_0010BEE0
    addiu a0, v0, 0x20
    lw s2, 0xEC(sp)
    beql s2, zero, L004DC590
    lw v0, 0xF8(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC58C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC58C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004DC58C:
    lw v0, 0xF8(sp)
L004DC590:
    addiu a0, sp, 0xE0
    addiu a1, s1, 0x60
    lw v0, 0x10(v0)
    lw s2, 0x0(v0)
    jal func_001E9430
    addiu a2, sp, 0x118
    lw v1, 0xE0(sp)
    lw v0, 0xE4(sp)
    sw v1, 0xD8(sp)
    beqz v0, L004DC5CC
    sw v0, 0xDC(sp)
    lw v1, 0xDC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004DC5CC:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    daddu a3, s2, zero
    addiu a1, a1, 0x5710
    addiu a2, zero, 0x13E
    addiu t0, sp, 0xD8
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0xDC(sp)
    beql s2, zero, L004DC63C
    lw s2, 0xE4(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC638
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC638
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004DC638:
    lw s2, 0xE4(sp)
L004DC63C:
    beql s2, zero, L004DC688
    daddu a0, s1, zero
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC684
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004DC684
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004DC684:
    daddu a0, s1, zero
L004DC688:
    jal func_00164070
    nop
    lwc1 $f1, 0x1A0(v0)
    addiu a1, sp, 0x108
    lwc1 $f0, 0x64(s1)
    addiu a2, sp, 0x104
    add.s $f0, $f0, $f1
    swc1 $f0, 0x64(s1)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0xD4
    beql v0, zero, L004DC6CC
    lwc1 $f20, -0x45E0(gp)
    jal func_00167660
    lw a0, 0x108(sp)
    lwc1 $f1, 0x104(sp)
    mul.s $f20, $f1, $f0
L004DC6CC:
    addiu a0, sp, 0xA0
    jal func_0016DE60
    daddu a1, s0, zero
    addiu a1, s1, 0x60
    addiu a0, sp, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0xA0
    addiu a0, sp, 0x80
    jal func_001F93C0
    addiu a1, sp, 0x90
    mov.s $f12, $f20
    addiu a0, sp, 0x70
    jal func_0016F6D0
    addiu a1, sp, 0x80
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    jal func_00183250
    sw v0, 0xAC(sp)
    daddu a0, s0, zero
    jal func_001859B0
    addiu a1, sp, 0x60
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    lw t9, 0x0(s0)
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x3
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x4
    jal Message_MsgBeginBoost_MakeSharedPtr
    addiu a0, sp, 0xD0
    lw v1, 0xD0(sp)
    lw v0, 0xD4(sp)
    sw v1, 0xC8(sp)
    beqz v0, L004DC7A0
    sw v0, 0xCC(sp)
    lw v1, 0xCC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004DC7A0:
    jal func_0016EA00
    daddu a0, s0, zero
    lui a1, 0x80
    daddu a3, v0, zero
    daddu a0, s0, zero
    addiu a1, a1, 0x5710
    mtc1 zero, $f12
    addiu a2, zero, 0x14D
    jal func_0016E960
    addiu t0, sp, 0xC8
    lw s1, 0xCC(sp)
    beql s1, zero, L004DC818
    lw s1, 0xD4(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC814
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC814
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004DC814:
    lw s1, 0xD4(sp)
L004DC818:
    beql s1, zero, L004DC864
    daddu a0, s0, zero
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC860
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC860
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004DC860:
    daddu a0, s0, zero
L004DC864:
    jal func_00184920
    nop
    beql v0, zero, L004DC984
    addiu a0, s0, 0x3FC
    lwc1 $f0, -0x7DA4(gp)
    addiu v0, zero, 0x4
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x114
    addiu a2, sp, 0x110
    swc1 $f0, 0x114(sp)
    addiu a3, sp, 0x10C
    jal func_0019F300
    swc1 $f0, 0x110(sp)
    lw v1, 0xC0(sp)
    lw v0, 0xC4(sp)
    sw v1, 0xB8(sp)
    beqz v0, L004DC8C0
    sw v0, 0xBC(sp)
    lw v1, 0xBC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004DC8C0:
    jal func_0016EA00
    daddu a0, s0, zero
    lui a1, 0x80
    daddu a3, v0, zero
    daddu a0, s0, zero
    addiu a1, a1, 0x5710
    mtc1 zero, $f12
    addiu a2, zero, 0x152
    jal func_0016E960
    addiu t0, sp, 0xB8
    lw s1, 0xBC(sp)
    beql s1, zero, L004DC938
    lw s1, 0xC4(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC934
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC934
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004DC934:
    lw s1, 0xC4(sp)
L004DC938:
    beqz s1, L004DC980
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC980
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004DC980
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004DC980:
    addiu a0, s0, 0x3FC
L004DC984:
    jal func_002D62C0
    daddu a1, zero, zero
    addiu a0, s0, 0x410
    jal func_002F1830
    daddu a1, zero, zero
    lw v1, -0x5288(gp)
    addiu a0, zero, 0x1
    lw s0, 0xFC(sp)
    beqz s0, L004DC9EC
    sw a0, 0x7F0(v1)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004DC9EC
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004DC9EC
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004DC9EC:
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

