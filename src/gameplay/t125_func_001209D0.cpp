/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_001165E0(void);
extern "C" void func_00119AD0(void);
extern "C" void func_00119B60(void);
extern "C" void sq_throwerror(void);
extern "C" void func_0011AE90(void);
extern "C" void func_0011C7D0(void);
extern "C" void func_00157790(void);
extern "C" asm void _thread_wakeup(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x34(a0)
    jal func_00157790
    daddu s1, a0, zero
    lw v1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    sw v1, 0x48(sp)
    lui v0, 0x800
    swc1 $f0, 0x4C(sp)
    lw v1, 0x48(sp)
    and v0, v1, v0
    beql v0, zero, L_00120A28
    lw v1, 0x48(sp)
    lw v1, 0x4C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    lw v1, 0x48(sp)
L_00120A28:
    lui v0, 0x800
    ori v0, v0, 0x1000
    bnel v1, v0, L_00120C1C
    lui a1, 0x7B
    lw s0, 0x4C(sp)
    jal func_001165E0
    daddu a0, s0, zero
    addiu v1, zero, 0x2
    beql v0, v1, L_00120B18
    daddu a0, s1, zero
    addiu v1, zero, 0x1
    beql v0, v1, L_00120AC0
    lui a1, 0x7B
    beql v0, zero, L_00120A6C
    lui a1, 0x7B
    b L_00120B14
    nop
L_00120A6C:
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x4DA0
    lw v1, 0x48(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L_00120C68
    daddu v0, s0, zero
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L_00120AB4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L_00120AB4:
    daddu v0, s0, zero
    b L_00120C68
    nop
L_00120AC0:
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x4D80
    lw v1, 0x48(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L_00120C68
    daddu v0, s0, zero
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L_00120B08
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L_00120B08:
    daddu v0, s0, zero
    b L_00120C68
    nop
L_00120B14:
    daddu a0, s1, zero
L_00120B18:
    jal func_00119AD0
    nop
    slti v0, v0, 0x2
    xori v0, v0, 0x1
    andi s2, v0, 0xFF
    beql s2, zero, L_00120B48
    daddu a1, s2, zero
    daddu a0, s0, zero
    daddu a1, s1, zero
    jal func_0011C7D0
    addiu a2, zero, 0x2
    daddu a1, s2, zero
L_00120B48:
    daddu a0, s0, zero
    addiu a2, zero, 0x1
    jal func_0011AE90
    daddu a3, zero, zero
    bltzl v0, L_00120BDC
    lw v1, 0x48(sp)
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_0011C7D0
    addiu a2, zero, -0x1
    daddu a0, s0, zero
    jal func_00119B60
    addiu a1, zero, 0x1
    jal func_001165E0
    daddu a0, s0, zero
    bnel v0, zero, L_00120B9C
    lw v1, 0x48(sp)
    daddu a0, s0, zero
    jal func_00119B60
    addiu a1, zero, 0x1
    lw v1, 0x48(sp)
L_00120B9C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L_00120C68
    addiu v0, zero, 0x1
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L_00120BD0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L_00120BD0:
    addiu v0, zero, 0x1
    b L_00120C68
    nop
L_00120BDC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L_00120C68
    addiu v0, zero, -0x1
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L_00120C10
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L_00120C10:
    addiu v0, zero, -0x1
    b L_00120C68
    nop
L_00120C1C:
    daddu a0, s1, zero
    jal sq_throwerror
    addiu a1, a1, -0x4DB0
    lw v1, 0x48(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L_00120C68
    daddu v0, s0, zero
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L_00120C64
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L_00120C64:
    daddu v0, s0, zero
L_00120C68:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
/* _thread_wakeup was func_001209D0 (address 0x001209D0); evidence: analysis/naming/names.csv */
