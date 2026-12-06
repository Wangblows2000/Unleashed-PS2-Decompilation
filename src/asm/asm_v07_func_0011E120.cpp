/* ASM FALLBACK: C attempts did not reproduce the original (saved-register order and beql vs bne+nop) */
#include "common.h"
extern "C" void sq_throwerror(void);
extern "C" void func_0013EAE0(void);
extern "C" void SQVM_Push(void);
extern "C" void func_00157790(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void _array_remove(void) {
    addiu sp, sp, -0x60
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x34(a0)
    jal func_00157790
    daddu s3, a0, zero
    daddu s1, v0, zero
    daddu a0, s3, zero
    lw v0, 0x34(s3)
    jal func_00157790
    addiu a1, v0, 0x1
    lw a0, 0x0(v0)
    daddu s0, v0, zero
    lui v0, 0x400
    and v0, a0, v0
    bnel v0, zero, L0011E188
    lui v0, 0x100
    lui a1, 0x7B
    daddu a0, s3, zero
    jal sq_throwerror
    addiu a1, a1, -0x4FF8
    b L0011E424
    ld ra, 0x40(sp)
L0011E188:
    sw zero, 0x54(sp)
    ori v1, v0, 0x1
    lui v0, 0x500
    ori v0, v0, 0x4
    bne a0, v0, L0011E1B4
    sw v1, 0x50(sp)
    lwc1 $f0, 0x4(s0)
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    b L0011E1BC
    lw v1, 0x4(s1)
L0011E1B4:
    lw a0, 0x4(s0)
    lw v1, 0x4(s1)
L0011E1BC:
    bltzl a0, L0011E278
    daddu v0, zero, zero
    lw v0, 0x1C(v1)
    slt at, a0, v0
    beqz at, L0011E274
    nop
    lw v1, 0x18(v1)
    sll a0, a0, 3
    lui v0, 0x801
    addu a0, v1, a0
    lw v1, 0x0(a0)
    beql v1, v0, L0011E1F8
    lw v0, 0x4(a0)
    b L0011E200
    lw a1, 0x50(sp)
L0011E1F8:
    addiu a0, v0, 0xC
    lw a1, 0x50(sp)
L0011E200:
    lwc1 $f0, 0x4(a0)
    lw v0, 0x54(sp)
    lui v1, 0x800
    swc1 $f0, 0x54(sp)
    lw a0, 0x0(a0)
    and v1, a0, v1
    beqz v1, L0011E230
    sw a0, 0x50(sp)
    lw a0, 0x54(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0011E230:
    lui v1, 0x800
    and v1, a1, v1
    beql v1, zero, L0011E278
    daddiu v0, zero, 0x1
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011E268
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E268:
    daddiu v0, zero, 0x1
    b L0011E278
    nop
L0011E274:
    daddu v0, zero, zero
L0011E278:
    beql v0, zero, L0011E3D0
    lui a1, 0x7B
    lw v1, 0x0(s0)
    lui v0, 0x500
    ori v0, v0, 0x4
    bnel v1, v0, L0011E2A0
    lw s2, 0x4(s0)
    lwc1 $f0, 0x4(s0)
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
L0011E2A0:
    lw s1, 0x4(s1)
    sll s0, s2, 3
    lw v0, 0x18(s1)
    addu a0, v0, s0
    beql a0, zero, L0011E2F8
    lw v1, 0x1C(s1)
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0011E2F4
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011E2F4
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E2F4:
    lw v1, 0x1C(s1)
L0011E2F8:
    addiu v0, v1, -0x1
    sltu at, s2, v0
    beql at, zero, L0011E330
    lw v0, 0x1C(s1)
    subu v0, v1, s2
    addiu v0, v0, -0x1
    addiu v1, s2, 0x1
    sll a2, v0, 3
    sll v1, v1, 3
    lw v0, 0x18(s1)
    addu a0, v0, s0
    jal func_0067EB10
    addu a1, v0, v1
    lw v0, 0x1C(s1)
L0011E330:
    addiu a0, v0, -0x1
    sw a0, 0x1C(s1)
    lw v1, 0x20(s1)
    srl v0, v1, 2
    sltu at, v0, a0
    bnel at, zero, L0011E380
    daddu a0, s3, zero
    lw s0, 0x1C(s1)
    sltiu at, s0, 0x5
    bnez at, L0011E37C
    nop
    beql s0, zero, L0011E364
    addiu s0, zero, 0x4
L0011E364:
    lw a0, 0x18(s1)
    sll a1, v1, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x18(s1)
    sw s0, 0x20(s1)
L0011E37C:
    daddu a0, s3, zero
L0011E380:
    jal SQVM_Push
    addiu a1, sp, 0x50
    lw v1, 0x50(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011E420
    addiu v0, zero, 0x1
    lw v1, 0x54(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011E3C4
    sw v0, 0x4(v1)
    lw a0, 0x54(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E3C4:
    addiu v0, zero, 0x1
    b L0011E420
    nop
L0011E3D0:
    daddu a0, s3, zero
    jal sq_throwerror
    addiu a1, a1, -0x4FE0
    lw v1, 0x50(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011E420
    daddu v0, s0, zero
    lw v1, 0x54(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011E41C
    sw v0, 0x4(v1)
    lw a0, 0x54(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E41C:
    daddu v0, s0, zero
L0011E420:
    ld ra, 0x40(sp)
L0011E424:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on
/* _array_remove was func_0011E120 (address 0x0011E120); evidence: analysis/naming/names.csv */
