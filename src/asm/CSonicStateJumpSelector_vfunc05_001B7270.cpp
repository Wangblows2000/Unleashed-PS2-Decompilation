/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_00185AB0(void);
extern "C" void func_0018A7D0(void);
extern "C" void func_001B7830(void);
extern "C" void func_001B7950(void);
extern "C" void func_001B7B70(void);
extern "C" void Message_MsgResultJumpSelector_MakeSharedPtr(void);
extern "C" void func_001F93C0(void);
#pragma schedule off
extern "C" asm void CSonicStateJumpSelector_vfunc05(void) {
    addiu sp, sp, -0x80
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    jal func_0018A7D0
    daddu a0, s0, zero
    bnel v0, zero, L001B72B0
    lwc1 $f0, 0x74(s1)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_00185AB0
    daddu a0, s0, zero
    lwc1 $f0, 0x74(s1)
L001B72B0:
    daddu a0, s1, zero
    jal func_00164080
    swc1 $f0, 0x78(s1)
    swc1 $f0, 0x74(s1)
    addiu v1, zero, 0x4
    lwc1 $f2, 0x78(s1)
    lwc1 $f1, 0x70(s1)
    sub.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    swc1 $f0, 0x70(s1)
    lw a1, 0x80(s1)
    beql a1, v1, L001B7728
    lbu a0, 0xC6(s1)
    addiu v1, zero, 0x3
    beql a1, v1, L001B76FC
    daddu a0, s1, zero
    addiu a0, zero, 0x2
    beql a1, a0, L001B77CC
    ld ra, 0x20(sp)
    addiu v1, zero, 0x1
    beql a1, v1, L001B735C
    lw v0, 0x7C(s1)
    beql a1, zero, L001B7318
    daddu a0, s1, zero
    b L001B77C8
    nop
L001B7318:
    jal func_001B7830
    nop
    jal func_00164080
    daddu a0, s1, zero
    lui v1, 0x4000
    mtc1 v1, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L001B7354
    addiu v1, zero, 0x1
    lbu a0, 0xC7(s1)
    addiu v1, zero, 0x1
    bne a0, v1, L001B77C8
    nop
    addiu v1, zero, 0x1
L001B7354:
    b L001B77C8
    sw v1, 0x80(s1)
L001B735C:
    beql v0, a0, L001B7554
    sw a0, 0x74(sp)
    beql v0, v1, L001B7468
    sw v1, 0x78(sp)
    beql v0, zero, L001B737C
    addiu a0, sp, 0x68
    b L001B763C
    lw v1, 0xD0(s1)
L001B737C:
    addiu a1, sp, 0x7C
    jal Message_MsgResultJumpSelector_MakeSharedPtr
    sw zero, 0x7C(sp)
    lw v1, 0x68(sp)
    lw v0, 0x6C(sp)
    sw v1, 0x60(sp)
    beqz v0, L001B73AC
    sw v0, 0x64(sp)
    lw v1, 0x64(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001B73AC:
    lw a3, 0xC8(s1)
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, 0x7570
    addiu a2, zero, 0x7A
    jal func_0016E8B0
    addiu t0, sp, 0x60
    lw s0, 0x64(sp)
    beql s0, zero, L001B7418
    lw s0, 0x6C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7414
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7414
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B7414:
    lw s0, 0x6C(sp)
L001B7418:
    beqz s0, L001B7638
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7638
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7638
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    b L001B7638
    nop
L001B7468:
    addiu a0, sp, 0x58
    jal Message_MsgResultJumpSelector_MakeSharedPtr
    addiu a1, sp, 0x78
    lw v1, 0x58(sp)
    lw v0, 0x5C(sp)
    sw v1, 0x50(sp)
    beqz v0, L001B7498
    sw v0, 0x54(sp)
    lw v1, 0x54(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001B7498:
    lw a3, 0xC8(s1)
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, 0x7570
    addiu a2, zero, 0x80
    jal func_0016E8B0
    addiu t0, sp, 0x50
    lw s0, 0x54(sp)
    beql s0, zero, L001B7504
    lw s0, 0x5C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7500
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7500
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B7500:
    lw s0, 0x5C(sp)
L001B7504:
    beqz s0, L001B7638
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7638
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7638
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    b L001B7638
    nop
L001B7554:
    addiu a1, sp, 0x74
    jal Message_MsgResultJumpSelector_MakeSharedPtr
    addiu a0, sp, 0x48
    lw v1, 0x48(sp)
    lw v0, 0x4C(sp)
    sw v1, 0x40(sp)
    beqz v0, L001B7584
    sw v0, 0x44(sp)
    lw v1, 0x44(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001B7584:
    lw a3, 0xC8(s1)
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, 0x7570
    addiu a2, zero, 0x86
    jal func_0016E8B0
    addiu t0, sp, 0x40
    lw s0, 0x44(sp)
    beql s0, zero, L001B75F0
    lw s0, 0x4C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B75EC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B75EC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B75EC:
    lw s0, 0x4C(sp)
L001B75F0:
    beqz s0, L001B7638
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7638
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B7638
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B7638:
    lw v1, 0xD0(s1)
L001B763C:
    addiu v0, zero, 0x2
    bnel v1, v0, L001B767C
    addiu a1, zero, 0x1
    lw v0, 0x7C(s1)
    addiu a1, zero, 0x1
    bne v0, a1, L001B7678
    nop
    jal func_001B7B70
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001B7B70
    addiu a1, zero, 0x4
    addiu v0, zero, 0x1
    b L001B76CC
    sb v0, 0xC6(s1)
L001B7678:
    addiu a1, zero, 0x1
L001B767C:
    bnel v1, a1, L001B76B4
    daddu a0, s1, zero
    lw v0, 0x7C(s1)
    bnez v0, L001B76B0
    nop
    jal func_001B7B70
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001B7B70
    addiu a1, zero, 0x4
    addiu v0, zero, 0x1
    b L001B76CC
    sb v0, 0xC6(s1)
L001B76B0:
    daddu a0, s1, zero
L001B76B4:
    jal func_001B7B70
    addiu a1, zero, 0x2
    daddu a0, s1, zero
    jal func_001B7B70
    addiu a1, zero, 0x5
    sb zero, 0xC6(s1)
L001B76CC:
    addiu v0, zero, 0x2
    sw v0, 0x80(s1)
    lw v0, 0xD0(s1)
    bnel v0, zero, L001B76EC
    daddu a0, s1, zero
    addiu v0, zero, 0x3
    sw v0, 0x80(s1)
    daddu a0, s1, zero
L001B76EC:
    jal func_00164080
    nop
    b L001B77C8
    swc1 $f0, 0xCC(s1)
L001B76FC:
    jal func_00164080
    nop
    lwc1 $f2, 0xCC(s1)
    lwc1 $f1, -0x7EC0(gp)
    add.s $f1, $f1, $f2
    c.lt.s $f0, $f1
    bc1t L001B77C8
    nop
    addiu v1, zero, 0x4
    b L001B77C8
    sw v1, 0x80(s1)
L001B7728:
    addiu v1, zero, 0x1
    bnel a0, v1, L001B7744
    lw a0, 0x7C(s1)
    daddu a0, s1, zero
    jal func_001B7B70
    addiu a1, zero, 0x3
    lw a0, 0x7C(s1)
L001B7744:
    addiu v1, zero, 0x2
    beql a0, v1, L001B779C
    addiu a0, sp, 0x30
    addiu v1, zero, 0x1
    beql a0, v1, L001B7784
    lw a1, -0x7020(gp)
    beql a0, zero, L001B776C
    lw a1, -0x701C(gp)
    b L001B77C8
    nop
L001B776C:
    lwc1 $f12, 0xA0(s1)
    daddu a0, s1, zero
    jal func_001B7950
    addiu a2, s1, 0x90
    b L001B77C8
    nop
L001B7784:
    lwc1 $f12, 0xC0(s1)
    daddu a0, s1, zero
    jal func_001B7950
    addiu a2, s1, 0xB0
    b L001B77C8
    nop
L001B779C:
    jal func_001F93C0
    addiu a1, s1, 0xB0
    lw a1, -0x7018(gp)
    lui v0, 0xBF80
    daddu a0, s1, zero
    mtc1 v0, $f12
    jal func_001B7950
    addiu a2, sp, 0x30
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x3C(sp)
L001B77C8:
    ld ra, 0x20(sp)
L001B77CC:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on
/* CSonicStateJumpSelector_vfunc05 was func_001B7270 (address 0x001B7270); evidence: analysis/naming/names.csv */
