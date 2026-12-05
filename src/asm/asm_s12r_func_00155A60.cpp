/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00118C60(void);
extern "C" void func_0011A890(void);
extern "C" void func_0011A920(void);
extern "C" void func_0014B650(void);
extern "C" void func_00155790(void);
extern "C" void func_001572A0(void);
extern "C" void func_001576B0(void);
extern "C" void func_0067B578(void);
#pragma schedule off
extern "C" asm void func_00155A60(void) {
    addiu sp, sp, -0x80
    lui v1, 0x801
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    lw v0, 0x0(a1)
    beq v0, v1, L00155F10
    daddu s0, t0, zero
    lui t0, 0x800
    ori v1, t0, 0x1000
    beq v0, v1, L00155EE8
    nop
    ori v1, t0, 0x200
    beq v0, v1, L00155EC0
    nop
    ori v1, t0, 0x100
    beq v0, v1, L00155EC0
    nop
    ori v1, t0, 0x400
    beq v0, v1, L00155E98
    nop
    lui v1, 0x100
    ori v1, v1, 0x8
    beq v0, v1, L00155E70
    nop
    lui v1, 0x500
    ori a3, v1, 0x4
    beq v0, a3, L00155E70
    nop
    ori v1, v1, 0x2
    beq v0, v1, L00155E70
    nop
    lui a2, 0xA00
    ori v1, a2, 0x8000
    beq v0, v1, L00155E0C
    nop
    ori v1, t0, 0x10
    beql v0, v1, L00155D3C
    lw v1, 0x0(s2)
    ori v1, t0, 0x40
    beq v0, v1, L00155D14
    nop
    ori v1, a2, 0x80
    beql v0, v1, L00155BEC
    lw v0, 0x4(s3)
    ori v1, a2, 0x20
    beq v0, v1, L00155BE8
    nop
    ori v1, t0, 0x4000
    beql v0, v1, L00155B54
    lw s0, 0x4(s3)
    b L00155F30
    daddu v0, zero, zero
L00155B54:
    daddu a1, s2, zero
    lw a0, 0x18(s0)
    jal func_0014B650
    daddu a2, s1, zero
    beql v0, zero, L00155BE0
    daddu v0, zero, zero
    lw v1, 0x4(s1)
    lui v0, 0x200
    and v0, v1, v0
    beql v0, zero, L00155BC4
    dsll32 a1, v1, 8
    dsll32 a1, v1, 8
    addiu a0, s0, 0x20
    jal func_0011A920
    dsrl32 a1, a1, 8
    lw v1, 0x0(v0)
    daddu a1, v0, zero
    lui v0, 0x801
    beql v1, v0, L00155BAC
    lw v0, 0x4(a1)
    b L00155BB4
    daddu a0, s1, zero
L00155BAC:
    addiu a1, v0, 0xC
    daddu a0, s1, zero
L00155BB4:
    jal func_0011A890
    nop
    b L00155BE0
    daddiu v0, zero, 0x1
L00155BC4:
    addiu a0, s0, 0x2C
    jal func_0011A920
    dsrl32 a1, a1, 8
    daddu a0, s1, zero
    jal func_00118C60
    daddu a1, v0, zero
    daddiu v0, zero, 0x1
L00155BE0:
    b L00155F34
    ld ra, 0x60(sp)
L00155BE8:
    lw v0, 0x4(s3)
L00155BEC:
    lw a0, 0x18(v0)
    beql a0, zero, L00155CDC
    lw v1, 0x0(s3)
    lui v0, 0xA00
    sw a0, 0x7C(sp)
    ori v1, v0, 0x20
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00155C20
    sw v1, 0x78(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, 0x1
    sw v0, 0x4(a0)
L00155C20:
    daddu a0, s4, zero
    addiu a1, sp, 0x78
    daddu a2, s2, zero
    daddu a3, s1, zero
    daddu t0, s0, zero
    jal func_00155790
    daddu t1, zero, zero
    lw v1, 0x78(sp)
    andi s5, v0, 0xFF
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00155C7C
    nop
    lw v1, 0x7C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00155C7C
    sw v0, 0x4(v1)
    lw a0, 0x7C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00155C7C:
    beqz s5, L00155C8C
    nop
    b L00155F30
    addiu v0, zero, 0x1
L00155C8C:
    beql s0, zero, L00155C9C
    daddu a0, s4, zero
    b L00155F30
    daddu v0, zero, zero
L00155C9C:
    jal func_001576B0
    daddu a1, s3, zero
    daddu a0, s4, zero
    jal func_001576B0
    daddu a1, s2, zero
    lw a1, 0x4(s3)
    daddu a0, s4, zero
    addiu a2, zero, 0x7
    addiu a3, zero, 0x2
    jal func_001572A0
    daddu t0, s1, zero
    beqz v0, L00155CD8
    nop
    b L00155F30
    addiu v0, zero, 0x1
L00155CD8:
    lw v1, 0x0(s3)
L00155CDC:
    lui v0, 0xA00
    ori v0, v0, 0x20
    bnel v1, v0, L00155F30
    daddu v0, zero, zero
    beql s0, zero, L00155CFC
    lw v0, 0x80(s4)
    b L00155D0C
    daddu v0, zero, zero
L00155CFC:
    daddu a1, s2, zero
    lw a0, 0x4C(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155D0C:
    b L00155F30
    nop
L00155D14:
    beql s0, zero, L00155D24
    lw v0, 0x80(s4)
    b L00155D34
    daddu v0, zero, zero
L00155D24:
    daddu a1, s2, zero
    lw a0, 0x54(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155D34:
    b L00155F30
    nop
L00155D3C:
    lui v0, 0x400
    and v0, v1, v0
    beqz v0, L00155DE4
    nop
    bnel v1, a3, L00155D60
    lw s4, 0x4(s2)
    lwc1 $f0, 0x4(s2)
    cvt.w.s $f0, $f0
    mfc1 s4, $f0
L00155D60:
    lw s2, 0x4(s3)
    lw s0, 0x14(s2)
    jal func_0067B578
    daddu a0, s4, zero
    slt at, v0, s0
    beql at, zero, L00155F30
    daddu v0, zero, zero
    bgezl s4, L00155D8C
    addu v0, s4, s2
    subu s4, s0, s4
    addu v0, s4, s2
L00155D8C:
    lw v1, 0x0(s1)
    lb s0, 0x1C(v0)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00155DD0
    lui v0, 0x500
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00155DCC
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00155DCC:
    lui v0, 0x500
L00155DD0:
    sw s0, 0x4(s1)
    ori v1, v0, 0x2
    addiu v0, zero, 0x1
    b L00155F30
    sw v1, 0x0(s1)
L00155DE4:
    beql s0, zero, L00155DF4
    lw v0, 0x80(s4)
    b L00155E04
    daddu v0, zero, zero
L00155DF4:
    daddu a1, s2, zero
    lw a0, 0x5C(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155E04:
    b L00155F30
    nop
L00155E0C:
    beqz s0, L00155E1C
    nop
    b L00155F30
    daddu v0, zero, zero
L00155E1C:
    jal func_001576B0
    nop
    daddu a0, s4, zero
    jal func_001576B0
    daddu a1, s2, zero
    lw a1, 0x4(s3)
    daddu a0, s4, zero
    addiu a2, zero, 0x7
    addiu a3, zero, 0x2
    jal func_001572A0
    daddu t0, s1, zero
    beql v0, zero, L00155E58
    lw v0, 0x80(s4)
    b L00155E68
    addiu v0, zero, 0x1
L00155E58:
    daddu a1, s2, zero
    lw a0, 0x8C(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155E68:
    b L00155F30
    nop
L00155E70:
    beql s0, zero, L00155E80
    lw v0, 0x80(s4)
    b L00155E90
    daddu v0, zero, zero
L00155E80:
    daddu a1, s2, zero
    lw a0, 0x64(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155E90:
    b L00155F30
    nop
L00155E98:
    beql s0, zero, L00155EA8
    lw v0, 0x80(s4)
    b L00155EB8
    daddu v0, zero, zero
L00155EA8:
    daddu a1, s2, zero
    lw a0, 0x6C(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155EB8:
    b L00155F30
    nop
L00155EC0:
    beql s0, zero, L00155ED0
    lw v0, 0x80(s4)
    b L00155EE0
    daddu v0, zero, zero
L00155ED0:
    daddu a1, s2, zero
    lw a0, 0x74(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155EE0:
    b L00155F30
    nop
L00155EE8:
    beql s0, zero, L00155EF8
    lw v0, 0x80(s4)
    b L00155F08
    daddu v0, zero, zero
L00155EF8:
    daddu a1, s2, zero
    lw a0, 0x7C(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155F08:
    b L00155F30
    nop
L00155F10:
    beql s0, zero, L00155F20
    lw v0, 0x80(s4)
    b L00155F30
    daddu v0, zero, zero
L00155F20:
    daddu a1, s2, zero
    lw a0, 0x94(v0)
    jal func_0014B650
    daddu a2, s1, zero
L00155F30:
    ld ra, 0x60(sp)
L00155F34:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

