/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D71D0(void);
extern "C" void func_000DCC90(void);
extern "C" void CObjGuidePath_Construct(void);
extern "C" void func_002375D0(void);
extern "C" void func_00238EC0(void);
extern "C" void CPathDatabaseWrapper_Construct(void);
extern "C" void CPathDatabaseWrapper_Destruct(void);
extern "C" void func_00239350(void);
extern "C" void func_00259B90(void);
extern "C" void func_00259FC0(void);
#pragma schedule off
extern "C" asm void func_00259750(void) {
    addiu sp, sp, -0x110
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, a1, zero
    sq s5, 0x50(sp)
    daddu s6, zero, zero
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a2, zero
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    sq s1, 0x10(sp)
    daddu s2, t0, zero
    addiu a0, zero, 0x150
    sq s0, 0x0(sp)
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beql s0, zero, L002597E8
    sw s0, 0x10C(sp)
    lw a1, 0x8(s2)
    jal func_000DCC90
    addiu a0, sp, 0xE0
    addiu a0, sp, 0xD0
    daddu a1, s4, zero
    jal func_000DCC90
    addiu s1, zero, 0x1
    lw t0, 0x0(s2)
    daddu a0, s0, zero
    addiu a1, s5, 0x1C
    addiu a2, sp, 0xD0
    addiu a3, sp, 0xE0
    jal CObjGuidePath_Construct
    daddu s6, s1, zero
    daddu s0, v0, zero
    sw s0, 0x10C(sp)
L002597E8:
    beqz s6, L002597FC
    nop
    addiu a0, sp, 0xD0
    jal func_000D2760
    addiu a1, zero, -0x1
L002597FC:
    beql s1, zero, L00259814
    lw a0, 0x10C(sp)
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x10C(sp)
L00259814:
    daddu a1, s7, zero
    lbu t1, 0x4(s2)
    addiu a2, s5, 0x1C
    daddu a3, s3, zero
    lw t9, 0x1C(a0)
    lw t9, 0x54(t9)
    jalr ra, t9
    daddu t0, zero, zero
    lw v1, 0x4(s5)
    daddu a0, s5, zero
    lw v0, 0x8(s5)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x10C
    sll v1, v1, 2
    jal func_000D71D0
    addu a1, v0, v1
    addiu a0, sp, 0x100
    jal CPathDatabaseWrapper_Construct
    addiu a1, s5, 0x1C
    daddu a2, s4, zero
    addiu a0, sp, 0xF8
    jal func_00239350
    addiu a1, sp, 0x100
    lw a1, 0x8(s2)
    jal func_000DCC90
    addiu a0, sp, 0xC0
    lw a1, 0xF8(sp)
    addiu a0, sp, 0xF0
    jal func_002375D0
    addiu a2, sp, 0xC0
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0xF0(sp)
    jal func_00238EC0
    daddu a1, s3, zero
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xB0(sp)
    beqz v0, L002598C8
    sw v0, 0xB4(sp)
    lw v1, 0xB4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002598C8:
    lw a1, 0x0(s2)
    addiu a0, sp, 0xA0
    jal func_00259B90
    addiu a2, sp, 0xB0
    lw a0, 0xA0(sp)
    lw v0, 0xA4(sp)
    lw v1, 0xA8(sp)
    sw a0, 0x90(sp)
    sw v0, 0x94(sp)
    beqz v1, L00259900
    sw v1, 0x98(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00259900:
    addiu a1, s5, 0xC
    addiu a0, sp, 0xB8
    jal func_00259FC0
    addiu a2, sp, 0x90
    lw s0, 0x98(sp)
    beql s0, zero, L00259960
    lw s0, 0xA8(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0025995C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0025995C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0025995C:
    lw s0, 0xA8(sp)
L00259960:
    beql s0, zero, L002599AC
    lw s0, 0xB4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002599A8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002599A8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002599A8:
    lw s0, 0xB4(sp)
L002599AC:
    beql s0, zero, L002599F8
    lw s0, 0xF4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002599F4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002599F4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002599F4:
    lw s0, 0xF4(sp)
L002599F8:
    beql s0, zero, L00259A44
    lw s0, 0xFC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00259A40
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00259A40
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00259A40:
    lw s0, 0xFC(sp)
L00259A44:
    beql s0, zero, L00259A90
    addiu a0, sp, 0x100
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00259A8C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00259A8C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00259A8C:
    addiu a0, sp, 0x100
L00259A90:
    jal CPathDatabaseWrapper_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

