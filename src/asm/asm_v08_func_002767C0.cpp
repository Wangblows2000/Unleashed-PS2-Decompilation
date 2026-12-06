/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D9250(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000E8710(void);
extern "C" void func_000EA350(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_00222DC0(void);
extern "C" void func_00237260(void);
extern "C" void func_00275EA0(void);
extern "C" void func_00276F10(void);
extern "C" void func_00276FC0(void);
extern "C" void func_00276FF0(void);
extern "C" void func_002770B0(void);
extern "C" void WorldMap_Construct(void);
extern "C" void func_002CB3A0(void);
extern "C" void func_002CB3B0(void);
extern "C" void func_002CB3C0(void);
extern "C" void func_002CB3D0(void);
extern "C" void func_002CB3E0(void);
extern "C" void func_002E4BF0(void);
extern "C" void __dynamic_cast(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_002767C0(void) {
    addiu sp, sp, -0x140
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L00276840
    daddu s1, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L00276834
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1240
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00276834:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L00276840:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lhu v1, 0x4(s1)
    addiu v0, zero, 0x1A1
    beq v1, v0, L00276C54
    addiu a0, zero, 0x1
    beql v1, zero, L00276868
    addiu a0, zero, 0x10
    b L00276DA8
    sh zero, 0x4(s1)
L00276868:
    jal func_000D6BD0
    nop
    beql v0, zero, L00276884
    daddu a1, v0, zero
    jal func_00222DC0
    daddu a0, v0, zero
    daddu a1, v0, zero
L00276884:
    jal func_002770B0
    addiu a0, sp, 0x108
    addiu a0, sp, 0x108
    jal func_000EA350
    addiu a1, s1, 0x24
    addiu a0, sp, 0x108
    jal func_000E8710
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x4
    beql v0, zero, L002768C0
    daddu a1, v0, zero
    jal func_002E4BF0
    daddu a0, v0, zero
    daddu a1, v0, zero
L002768C0:
    jal func_00276FF0
    addiu a0, sp, 0x100
    addiu a0, sp, 0x100
    jal func_00276FC0
    addiu a1, s1, 0x1C
    addiu a0, sp, 0x100
    jal func_00275EA0
    addiu a1, zero, -0x1
    addiu v0, zero, 0x1
    sb v0, 0x58(s1)
    lw a0, 0x2C(s1)
L002768EC:
    daddu v0, zero, zero
    beqz a0, L00276908
    sw v0, 0x2C(s1)
    lw t9, 0x1C(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00276908:
    addiu a0, zero, 0x24
    daddu s0, zero, zero
    daddu s3, zero, zero
    jal func_000D6BD0
    daddu s5, zero, zero
    beqz v0, L00276B00
    daddu s4, v0, zero
    lui a1, 0x7D
    addiu a0, sp, 0x128
    jal func_000DCC90
    addiu a1, a1, -0x5448
    lw v0, -0x52B0(gp)
    lbu s7, 0x58(s1)
    lw s6, 0x30(s1)
    bnez v0, L00276990
    addiu s0, zero, 0x1
    lb v0, -0x533C(gp)
    bnez v0, L00276984
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1240
    daddu v0, s0, zero
    sb v0, -0x533C(gp)
L00276984:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L00276990:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    daddu s3, v0, zero
    addiu a0, zero, 0x4
    sw zero, 0xC0(sp)
    jal func_000D6BD0
    addiu s2, sp, 0xC0
    beql v0, zero, L002769C0
    daddu a1, v0, zero
    jal func_002E4BF0
    daddu a0, v0, zero
    daddu a1, v0, zero
L002769C0:
    jal func_00276FF0
    addiu a0, s2, 0x4
    lui v1, 0x4400
    lui v0, 0x43E0
    sw v1, 0xCC(sp)
    addiu a0, zero, 0x10
    sw v0, 0xD0(sp)
    sw zero, 0xD4(sp)
    sw zero, 0xD8(sp)
    jal func_000D6BD0
    sw zero, 0xDC(sp)
    beql v0, zero, L00276A00
    daddu a1, v0, zero
    jal func_00222DC0
    daddu a0, v0, zero
    daddu a1, v0, zero
L00276A00:
    jal func_002770B0
    addiu a0, s2, 0x20
    jal func_00237260
    addiu a0, s2, 0x2C
    sw s3, 0xC0(sp)
    addiu s5, zero, 0x1
    lw v1, 0x1C(s1)
    lw v0, 0xC8(sp)
    sw v1, 0xC4(sp)
    lw s2, 0x20(s1)
    beq s2, v0, L00276A94
    addiu fp, sp, 0xC0
    beql s2, zero, L00276A48
    lw s3, 0xC8(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0xC8(sp)
L00276A48:
    beql s3, zero, L00276A94
    sw s2, 0xC8(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00276A90
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00276A90
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00276A90:
    sw s2, 0xC8(sp)
L00276A94:
    sw s6, 0xDC(sp)
    lw v0, 0x24(s1)
    sw v0, 0x120(sp)
    lw v0, 0x28(s1)
    beqz v0, L00276ABC
    sw v0, 0x124(sp)
    lw v1, 0x124(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00276ABC:
    daddu a0, fp, zero
    addiu a1, sp, 0x120
    jal func_00276F10
    addiu s3, zero, 0x1
    lwc1 $f0, 0x40(s1)
    daddu s2, v0, zero
    addiu a1, sp, 0x128
    addiu a0, s2, 0x2C
    swc1 $f0, 0x14(v0)
    lwc1 $f0, 0x44(s1)
    swc1 $f0, 0x18(v0)
    jal func_000FEAD0
    sb s7, 0x28(v0)
    daddu a0, s4, zero
    jal WorldMap_Construct
    daddu a1, s2, zero
    daddu s4, v0, zero
L00276B00:
    lw a0, 0x2C(s1)
    beqz a0, L00276B1C
    sw s4, 0x2C(s1)
    lw t9, 0x1C(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00276B1C:
    beqz s5, L00276BC8
    nop
    addiu a0, sp, 0xEC
    jal func_000D2760
    addiu a1, zero, -0x1
    lw s2, 0xE4(sp)
    beql s2, zero, L00276B80
    lw s2, 0xC8(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00276B7C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00276B7C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00276B7C:
    lw s2, 0xC8(sp)
L00276B80:
    beqz s2, L00276BC8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00276BC8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00276BC8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00276BC8:
    beqz s3, L00276C1C
    nop
    lw s2, 0x124(sp)
    beqz s2, L00276C1C
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00276C1C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00276C1C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00276C1C:
    beql s0, zero, L00276C34
    sb zero, 0x58(s1)
    addiu a0, sp, 0x128
    jal func_000D2760
    addiu a1, zero, -0x1
    sb zero, 0x58(s1)
L00276C34:
    lw a0, 0x2C(s1)
L00276C38:
    lhu v0, 0x4(a0)
    andi v0, v0, 0x4
    bnel v0, zero, L00276C6C
    lui a2, 0x7D
    addiu v0, zero, 0x1A1
    daddu a0, zero, zero
    sh v0, 0x4(s1)
L00276C54:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L00276C38
    lw a0, 0x2C(s1)
    b L00276DAC
    addiu v0, zero, 0x1
L00276C6C:
    lui a3, 0x7A
    addiu a1, zero, 0x1C
    addiu a2, a2, -0x5450
    addiu a3, a3, 0x6530
    jal __dynamic_cast
    addiu t0, zero, 0x1
    daddu a1, v0, zero
    jal func_002CB3C0
    addiu a0, sp, 0x110
    addiu a0, s1, 0x34
    jal func_000FEAD0
    addiu a1, sp, 0x110
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x2C(s1)
    lui a2, 0x7D
    lui a3, 0x7A
    addiu a1, zero, 0x1C
    addiu a2, a2, -0x5450
    addiu a3, a3, 0x6530
    jal __dynamic_cast
    addiu t0, zero, 0x1
    daddu a1, v0, zero
    jal func_002CB3E0
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xA0
    addiu a1, s1, 0x40
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    lui a2, 0x7D
    addiu v0, v0, -0x5D40
    lui a3, 0x7A
    sw v0, 0xAC(sp)
    addiu a1, zero, 0x1C
    sw v0, 0xBC(sp)
    addiu a2, a2, -0x5450
    lw a0, 0x2C(s1)
    addiu a3, a3, 0x6530
    jal __dynamic_cast
    addiu t0, zero, 0x1
    jal func_002CB3A0
    daddu a0, v0, zero
    beql v0, zero, L00276D38
    lw a0, 0x2C(s1)
    lw a0, 0x0(s1)
    jal func_000D9250
    addiu a1, zero, 0xC
    b L00276DA4
    nop
L00276D38:
    lui a2, 0x7D
    lui a3, 0x7A
    addiu a1, zero, 0x1C
    addiu a2, a2, -0x5450
    addiu a3, a3, 0x6530
    jal __dynamic_cast
    addiu t0, zero, 0x1
    jal func_002CB3D0
    daddu a0, v0, zero
    beql v0, zero, L00276D78
    lw a0, 0x2C(s1)
    lw a0, 0x0(s1)
    jal func_000D9250
    addiu a1, zero, 0x4
    b L00276DA4
    nop
L00276D78:
    lui a2, 0x7D
    lui a3, 0x7A
    addiu a1, zero, 0x1C
    addiu a2, a2, -0x5450
    addiu a3, a3, 0x6530
    jal __dynamic_cast
    addiu t0, zero, 0x1
    jal func_002CB3B0
    daddu a0, v0, zero
    b L002768EC
    lw a0, 0x2C(s1)
L00276DA4:
    sh zero, 0x4(s1)
L00276DA8:
    addiu v0, zero, 0x3
L00276DAC:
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
    addiu sp, sp, 0x140
}
#pragma schedule on

