/* ASM FALLBACK: C attempts did not reproduce register allocation around inlined shared_ptr temporaries */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_000D6C10(void);
extern "C" void func_001FA490(void);
extern "C" void func_00227320(void);
extern "C" void func_00227630(void);
#pragma schedule off
extern "C" asm void func_00228040(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t0, zero
    sq s6, 0x60(sp)
    daddu s7, a2, zero
    sq s5, 0x50(sp)
    daddu a2, zero, zero
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x0(a1)
    jal func_00227630
    addiu a0, sp, 0xB0
    lw s0, 0xB4(sp)
    beqz s0, L002280DC
    lw s1, 0xB0(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002280DC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002280DC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002280DC:
    lw a1, 0x0(s4)
    addiu a0, sp, 0xA8
    jal func_00227630
    addiu a2, zero, 0x1
    lw s2, 0xAC(sp)
    beqz s2, L00228138
    lw s0, 0xA8(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00228138
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00228138
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00228138:
    lw v0, 0x4(s0)
    lw a2, 0x4(s1)
    beql a2, v0, L00228150
    lbu a0, 0x8(s1)
    b L00228324
    daddu v0, zero, zero
L00228150:
    beqz a0, L00228160
    lbu v1, 0x8(s0)
    beql v1, zero, L00228324
    daddu v0, zero, zero
L00228160:
    bnel a0, zero, L00228180
    daddu s2, zero, zero
    beqz v1, L0022817C
    nop
    daddu v0, zero, zero
    b L00228324
    nop
L0022817C:
    daddu s2, zero, zero
L00228180:
    beql a2, zero, L002281E0
    daddu t0, zero, zero
    lw v1, 0x0(s1)
    addiu a3, zero, 0x1
    lw t0, 0x0(v1)
    b L002281CC
    daddu a0, a3, zero
L0022819C:
    sll a1, a3, 6
    addu v1, v1, a1
    bne t0, a0, L002281BC
    lw a1, 0x0(v1)
    bnel a1, a0, L002281C0
    daddu v1, s3, zero
    b L002281C0
    daddu v1, a0, zero
L002281BC:
    daddu v1, s3, zero
L002281C0:
    addu s2, s2, v1
    daddu t0, a1, zero
    addiu a3, a3, 0x1
L002281CC:
    sltu v1, a3, a2
    bnel v1, zero, L0022819C
    lw v1, 0x0(s1)
    addiu s2, s2, 0x1
    daddu t0, zero, zero
L002281E0:
    beqz v0, L0022823C
    nop
    lw v1, 0x0(s0)
    addiu a2, zero, 0x1
    lw a3, 0x0(v1)
    b L0022822C
    daddu a0, a2, zero
L002281FC:
    sll a1, a2, 6
    addu v1, v1, a1
    bne a3, a0, L0022821C
    lw a1, 0x0(v1)
    bnel a1, a0, L00228220
    daddu v1, s3, zero
    b L00228220
    daddu v1, a0, zero
L0022821C:
    daddu v1, s3, zero
L00228220:
    addu t0, t0, v1
    daddu a3, a1, zero
    addiu a2, a2, 0x1
L0022822C:
    sltu v1, a2, v0
    bnel v1, zero, L002281FC
    lw v1, 0x0(s0)
    addiu t0, t0, 0x1
L0022823C:
    beql s2, t0, L0022824C
    sll v0, s2, 2
    b L00228324
    daddu v0, zero, zero
L0022824C:
    addu v0, v0, s2
    sll v0, v0, 1
    addu v0, v0, s2
    jal func_000D6BE0
    sll a0, v0, 2
    lw a0, 0x4(s5)
    daddu s6, v0, zero
    jal func_000D6C10
    sw s6, 0x4(s5)
    daddu a0, s6, zero
    daddu a2, s1, zero
    daddu a3, s0, zero
    daddu t1, s3, zero
    daddu t2, fp, zero
    daddu a1, s2, zero
    daddu t0, s7, zero
    jal func_00227320
    sw s2, 0xC(s5)
    swc1 $f0, 0x10(s5)
    lw v0, 0x0(s4)
    sw v0, 0x14(s5)
    lw s0, 0x4(s4)
    lw v0, 0x18(s5)
    beql s0, v0, L00228318
    addiu a0, s5, 0x20
    beql s0, zero, L002282C8
    lw s1, 0x18(s5)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0x18(s5)
L002282C8:
    beql s1, zero, L00228314
    sw s0, 0x18(s5)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00228310
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00228310
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00228310:
    sw s0, 0x18(s5)
L00228314:
    addiu a0, s5, 0x20
L00228318:
    jal func_001FA490
    daddu a1, s7, zero
    addiu v0, zero, 0x1
L00228324:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

