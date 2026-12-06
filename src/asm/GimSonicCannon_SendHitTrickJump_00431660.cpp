/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void func_000D71D0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0017D1C0(void);
extern "C" void func_0017D370(void);
extern "C" void func_001DA790(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA270(void);
extern "C" void func_001FA500(void);
extern "C" void func_00431AC0(void);
extern "C" void Message_MsgHitTrickJump_MakeSharedPtr(void);
extern "C" void func_00516E40(void);
#pragma schedule off
extern "C" asm void GimSonicCannon_SendHitTrickJump(void) {
    addiu sp, sp, -0x220
    daddu a1, zero, zero
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw a0, -0x5028(gp)
    jal func_001ED750
    daddu a2, zero, zero
    sw zero, 0x1F4(sp)
    daddu s1, v0, zero
    sw zero, 0x1F8(sp)
    daddu s0, zero, zero
    sw zero, 0x210(sp)
    sw zero, 0x214(sp)
    sw zero, 0x218(sp)
    sw zero, 0x1FC(sp)
    lwc1 $f0, 0x1B8(s2)
    b L004316E4
    swc1 $f0, 0x1F0(sp)
L004316B4:
    lw v1, 0x1F8(sp)
    addu a0, s2, v0
    addiu a2, zero, 0x1
    lw t0, 0x1BC(a0)
    addiu a3, sp, 0x21C
    lw v0, 0x1FC(sp)
    sll v1, v1, 2
    addiu a0, sp, 0x1F4
    sw t0, 0x21C(sp)
    jal func_000D71D0
    addu a1, v0, v1
    addiu s0, s0, 0x1
L004316E4:
    lbu v0, 0x22E(s2)
    slt v0, s0, v0
    bnel v0, zero, L004316B4
    sll v0, s0, 2
    lw v1, 0x214(sp)
    addiu a0, sp, 0x210
    lw v0, 0x218(sp)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x1F0
    sll v1, v1, 4
    jal func_0017D370
    addu a1, v0, v1
    addiu a0, sp, 0x160
    jal func_00516E40
    addiu a1, s2, 0x188
    addiu a0, sp, 0x1B0
    jal func_001FA1B0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x1A0
    jal func_001F9D00
    addiu a1, s2, 0x240
    lwc1 $f1, 0x1A0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xE0
    lwc1 $f0, -0x7F10(gp)
    sw v0, 0xDC(sp)
    swc1 $f1, 0xD8(sp)
    sw zero, 0xD0(sp)
    sw zero, 0xD4(sp)
    lwc1 $f1, 0x1A4(s2)
    neg.s $f1, $f1
    jal func_001FA270
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1B0
    jal func_001FA500
    addiu a2, sp, 0xE0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x120
    jal func_001DA790
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0xDC(sp)
    jal func_00431AC0
    addiu a2, sp, 0x1A0
    lwc1 $f1, 0x1AC(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x50
    lwc1 $f0, -0x7F10(gp)
    sw v0, 0x4C(sp)
    swc1 $f1, 0x48(sp)
    sw zero, 0x40(sp)
    sw zero, 0x44(sp)
    lwc1 $f1, 0x1B0(s2)
    neg.s $f1, $f1
    jal func_001FA270
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x90
    addiu a1, sp, 0x1B0
    jal func_001FA500
    addiu a2, sp, 0x50
    addiu a0, sp, 0x170
    addiu a1, sp, 0x90
    jal func_001DA790
    addiu a2, sp, 0x40
    lui v0, 0x85
    addiu a0, sp, 0x208
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    sw v0, 0x4C(sp)
    addiu a2, sp, 0x1A0
    addiu a3, sp, 0x190
    addiu t0, sp, 0x180
    addiu t1, sp, 0x170
    jal Message_MsgHitTrickJump_MakeSharedPtr
    addiu t2, s2, 0x1B4
    lw v1, 0x208(sp)
    lw v0, 0x20C(sp)
    sw v1, 0x200(sp)
    beqz v0, L0043184C
    sw v0, 0x204(sp)
    lw v1, 0x204(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0043184C:
    lui a1, 0x80
    addiu a0, s2, 0x20
    daddu a3, s1, zero
    addiu a1, a1, -0x67B0
    addiu a2, zero, 0x20C
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x200
    lw s0, 0x204(sp)
    beql s0, zero, L004318B8
    lw s0, 0x20C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004318B4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004318B4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004318B4:
    lw s0, 0x20C(sp)
L004318B8:
    beql s0, zero, L00431904
    lw a0, 0x1FC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00431900
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00431900
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00431900:
    lw a0, 0x1FC(sp)
L00431904:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    beqz a0, L00431928
    sw v0, 0x1AC(sp)
    jal func_000D6BF0
    nop
L00431928:
    addiu a0, sp, 0x210
    jal func_0017D1C0
    daddu a1, zero, zero
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x220
}
#pragma schedule on
/* GimSonicCannon_SendHitTrickJump was func_00431660 (address 0x00431660); evidence: analysis/naming/names.csv */
