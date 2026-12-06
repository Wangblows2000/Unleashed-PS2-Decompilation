/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00116CB0(void);
extern "C" void sq_getinteger(void);
extern "C" void sq_getinstanceup(void);
extern "C" void func_00119AD0(void);
extern "C" void sq_throwerror(void);
#pragma schedule off
extern "C" asm void _stream_seek(void) {
    addiu sp, sp, -0x40
    addiu a1, zero, 0x1
    sd ra, 0x20(sp)
    addiu a2, sp, 0x3C
    sq s1, 0x10(sp)
    lui a3, 0x8000
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal sq_getinstanceup
    sw zero, 0x3C(sp)
    bgezl v0, L0015CBAC
    lw a0, 0x3C(sp)
    lui a1, 0x7B
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x3200
    b L0015CCA0
    ld ra, 0x20(sp)
    lw a0, 0x3C(sp)
L0015CBAC:
    lw t9, 0x0(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    bnel v0, zero, L0015CBE0
    addiu s0, zero, 0x2
    lui a1, 0x7B
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x31E0
    b L0015CC9C
    nop
    addiu s0, zero, 0x2
L0015CBE0:
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal sq_getinteger
    addiu a2, sp, 0x38
    jal func_00119AD0
    daddu a0, s1, zero
    slti at, v0, 0x3
    bnel at, zero, L0015CC78
    lw a0, 0x3C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal sq_getinteger
    addiu a2, sp, 0x34
    lw v1, 0x34(sp)
    addiu v0, zero, 0x65
    beql v1, v0, L0015CC74
    addiu s0, zero, 0x1
    addiu v0, zero, 0x63
    beql v1, v0, L0015CC74
    daddu s0, zero, zero
    addiu v0, zero, 0x62
    beq v1, v0, L0015CC74
    nop
    b L0015CC5C
    nop
    daddu s0, zero, zero
    b L0015CC74
    nop
    addiu s0, zero, 0x1
    b L0015CC74
    nop
L0015CC5C:
    lui a1, 0x7B
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x3168
    b L0015CC9C
    nop
L0015CC74:
    lw a0, 0x3C(sp)
L0015CC78:
    lw a1, 0x38(sp)
    lw t9, 0x0(a0)
    lw t9, 0x1C(t9)
    jalr ra, t9
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal func_00116CB0
    daddu a1, v0, zero
    addiu v0, zero, 0x1
L0015CC9C:
    ld ra, 0x20(sp)
L0015CCA0:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* _stream_seek was func_0015CB60 (address 0x0015CB60); evidence: analysis/naming/names.csv */
