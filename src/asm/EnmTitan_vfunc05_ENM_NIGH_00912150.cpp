/* ASM FALLBACK: C attempts did not reproduce the original (if/else branch polarity on fA04 stays inverted) */
#include "common.h"
extern "C" void func_000D9530(void);
extern "C" void func_000D9580(void);
extern "C" void func_000D98A0(void);
extern "C" void func_001FA490(void);
extern "C" void func_00278A40(void);
extern "C" void func_0029BBF0(void);
extern "C" void func_0029BC40(void);
extern "C" void func_002EEFB0(void);
extern "C" void func_00388EE0(void);
extern "C" void func_0041BD50(void);
extern "C" void func_008D1D10(void);
#pragma schedule off
extern "C" asm void EnmTitan_vfunc05_ENM_NIGH(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x1140(a0)
    beqz v1, L00912294
    daddu s0, a0, zero
    lw v1, 0x113C(s0)
    bnel v1, zero, L00912188
    addiu a0, s0, 0xA64
    b L00912298
    ld ra, 0x20(sp)
    addiu a0, s0, 0xA64
L00912188:
    jal func_00388EE0
    nop
    jal func_0029BBF0
    addiu a0, s0, 0xD30
    lw t9, 0x1C(s0)
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x90
    addiu a0, sp, 0x50
    jal func_001FA490
    addiu a1, s0, 0xEE0
    jal func_000D9530
    addiu a0, s0, 0x4B0
    lw a1, 0x598(s0)
    addiu a0, sp, 0x90
    lw a2, 0x594(s0)
    lui a3, 0x8000
    daddu t0, zero, zero
    jal func_000D98A0
    addiu t1, zero, 0x1
    jal func_000D9530
    addiu a0, s0, 0xEC0
    lw a1, 0xD6C(s0)
    addiu a0, sp, 0x50
    lui a2, 0x8000
    jal func_000D9580
    daddu a3, zero, zero
    jal func_0029BC40
    addiu a0, s0, 0xD30
    jal func_00278A40
    daddu a0, s0, zero
    lw v0, 0xA04(s0)
    bnez v0, L0091222C
    mov.s $f21, $f0
    jal func_002EEFB0
    nop
    b L00912238
    lwc1 $f20, 0x34(v0)
L0091222C:
    jal func_002EEFB0
    nop
    lwc1 $f20, 0x38(v0)
L00912238:
    lwc1 $f0, 0x9D4(s0)
    lui v1, 0x4090
    mtc1 v1, $f1
    lui v0, 0x86
    addiu v0, v0, 0x6548
    addiu a0, sp, 0x30
    mul.s $f0, $f1, $f0
    addiu a1, s0, 0x520
    addiu a2, sp, 0x40
    sw v0, 0x4C(sp)
    sw zero, 0x40(sp)
    sw zero, 0x48(sp)
    jal func_008D1D10
    swc1 $f0, 0x44(sp)
    addiu a0, s0, 0xD24
    addiu a1, sp, 0x30
    mov.s $f12, $f21
    jal func_0041BD50
    mov.s $f13, $f20
    lui v1, 0x86
    addiu v1, v1, 0x6548
    sw v1, 0x3C(sp)
    sw v1, 0x4C(sp)
L00912294:
    ld ra, 0x20(sp)
L00912298:
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

