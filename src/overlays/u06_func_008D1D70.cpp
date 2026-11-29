/* ASM FALLBACK: best C form differs only in loop register allocation (a0/a1/v1) */
#include "common.h"
extern "C" void func_0039C140(void);
extern "C" void func_0039C9E0(void);
extern "C" void func_0039CC40(void);
extern "C" void func_008D2040(void);
#pragma schedule off
extern "C" asm void func_008D1D70(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a0, 0x594(a0)
    beqz a0, L008D1EB8
    daddu s0, a1, zero
    lw v1, 0x10B0(s1)
    bnel v1, zero, L008D1EBC
    ld ra, 0x30(sp)
    jal func_0039CC40
    nop
    bnel s0, v0, L008D1DC0
    sb zero, 0xA20(s1)
    beqz s2, L008D1EB8
    nop
    sb zero, 0xA20(s1)
L008D1DC0:
    lw v1, 0xA7C(s1)
    beql v1, zero, L008D1DD8
    sw zero, 0xA74(s1)
    daddu a0, s1, zero
    jal func_008D2040
    daddu a1, s0, zero
L008D1DD8:
    addiu v1, zero, 0xD
    beql s0, v1, L008D1E20
    addiu v1, zero, 0x1
    addiu v1, zero, 0xE
    beq s0, v1, L008D1E1C
    nop
    beqz s0, L008D1E1C
    nop
    addiu v1, zero, 0x10
    beq s0, v1, L008D1E1C
    nop
    addiu v1, zero, 0x1C
    beq s0, v1, L008D1E1C
    nop
    addiu v1, zero, 0xF
    bnel s0, v1, L008D1E24
    sb zero, 0xA18(s1)
L008D1E1C:
    addiu v1, zero, 0x1
L008D1E20:
    sb v1, 0xA18(s1)
L008D1E24:
    lui a2, 0x97
    daddu a0, zero, zero
    b L008D1EAC
    addiu a2, a2, 0x2580
L008D1E34:
    bnel v1, s0, L008D1EA8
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
    bnel v1, v0, L008D1E74
    daddu a1, zero, zero
    addiu a1, zero, 0x5
L008D1E74:
    jal func_0039C140
    lw a0, 0x594(s1)
    lhu v0, 0xC04(s1)
    lwc1 f12, -0x7B08(gp)
    lw a0, 0x594(s1)
    daddu a1, s0, zero
    daddu a3, zero, zero
    andi v0, v0, 0x1
    jal func_0039C9E0
    sltu a2, zero, v0
    lui v1, 0x3F80
    b L008D1EB8
    sw v1, 0xA50(s1)
L008D1EA8:
    addiu a2, a2, 0x8
L008D1EAC:
    slti v1, a0, 0x2C
    bnel v1, zero, L008D1E34
    lh v1, 0x0(a2)
L008D1EB8:
    ld ra, 0x30(sp)
L008D1EBC:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
