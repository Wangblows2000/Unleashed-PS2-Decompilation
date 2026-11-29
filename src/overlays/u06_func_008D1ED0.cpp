/* ASM FALLBACK: same shape as 0x008D1D70; C differs only in loop register allocation */
#include "common.h"
extern "C" void func_0039C140(void);
extern "C" void func_0039C9E0(void);
extern "C" void func_0039CC40(void);
extern "C" void func_008D2040(void);
#pragma schedule off
extern "C" asm void func_008D1ED0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 f20, 0x0(sp)
    daddu s0, a1, zero
    lw a0, 0x594(a0)
    beqz a0, L008D2020
    mov.s f20, f12
    lw v1, 0x10B0(s1)
    bnel v1, zero, L008D2024
    ld ra, 0x40(sp)
    jal func_0039CC40
    nop
    bnel s0, v0, L008D1F28
    sb zero, 0xA20(s1)
    beqz s2, L008D2020
    nop
    sb zero, 0xA20(s1)
L008D1F28:
    lw v1, 0xA7C(s1)
    beql v1, zero, L008D1F40
    sw zero, 0xA74(s1)
    daddu a0, s1, zero
    jal func_008D2040
    daddu a1, s0, zero
L008D1F40:
    addiu v1, zero, 0xD
    beql s0, v1, L008D1F88
    addiu v1, zero, 0x1
    addiu v1, zero, 0xE
    beq s0, v1, L008D1F84
    nop
    beqz s0, L008D1F84
    nop
    addiu v1, zero, 0x10
    beq s0, v1, L008D1F84
    nop
    addiu v1, zero, 0x1C
    beq s0, v1, L008D1F84
    nop
    addiu v1, zero, 0xF
    bnel s0, v1, L008D1F8C
    sb zero, 0xA18(s1)
L008D1F84:
    addiu v1, zero, 0x1
L008D1F88:
    sb v1, 0xA18(s1)
L008D1F8C:
    lui a2, 0x97
    daddu a0, zero, zero
    b L008D2014
    addiu a2, a2, 0x2580
L008D1F9C:
    bnel v1, s0, L008D2010
    addiu a0, a0, 0x1
    lh a1, 0x2(a2)
    addiu v0, zero, 0x1
    sh v1, 0xC00(s1)
    lhu a0, 0x4(a2)
    sh a1, 0xC02(s1)
    lhu v1, 0x6(a2)
    sh a0, 0xC04(s1)
    sh v1, 0xC06(s1)
    lhu v1, 0xC04(s1)
    andi v1, v1, 0x2
    sltu v1, zero, v1
    bnel v1, v0, L008D1FDC
    daddu a1, zero, zero
    addiu a1, zero, 0x5
L008D1FDC:
    jal func_0039C140
    lw a0, 0x594(s1)
    lhu v0, 0xC04(s1)
    daddu a1, s0, zero
    lw a0, 0x594(s1)
    mov.s f12, f20
    daddu a3, zero, zero
    andi v0, v0, 0x1
    jal func_0039C9E0
    sltu a2, zero, v0
    lui v1, 0x3F80
    b L008D2020
    sw v1, 0xA50(s1)
L008D2010:
    addiu a2, a2, 0x8
L008D2014:
    slti v1, a0, 0x2C
    bnel v1, zero, L008D1F9C
    lh v1, 0x0(a2)
L008D2020:
    ld ra, 0x40(sp)
L008D2024:
    lwc1 f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x50
}
