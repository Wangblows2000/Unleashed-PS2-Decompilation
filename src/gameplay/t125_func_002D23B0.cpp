/* ASM FALLBACK: C reached 162/173; fused compare-branch register ($at vs $v0) not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void BasicString_ReplaceRange(void);
extern "C" void BasicString_Reserve(void);
extern "C" void func_002CE8A0(void);
extern "C" asm void func_002D23B0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t1, zero
    sq s6, 0x60(sp)
    daddu s7, t0, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, t2, zero
    sq s0, 0x0(sp)
    lw v0, 0x0(a0)
    daddu s0, a3, zero
    andi v0, v0, 0x1
    beqz v0, L_002D2410
    sb t3, 0xA7(sp)
    b L_002D241C
    lw a2, 0x4(s5)
L_002D2410:
    lbu v0, 0x0(s5)
    dsll32 v0, v0, 24
    dsrl32 a2, v0, 25
L_002D241C:
    daddu a0, s5, zero
    daddu a1, zero, zero
    daddu a3, zero, zero
    jal func_002CE8A0
    daddu t0, zero, zero
    blezl s0, L_002D2450
    sltu v0, zero, s2
    dsll32 a1, s0, 0
    dsra32 a1, a1, 0
    sltu at, s3, a1
    bnel at, zero, L_002D24E0
    dsll32 v1, s3, 0
    sltu v0, zero, s2
L_002D2450:
    daddu a0, s5, zero
    jal BasicString_Reserve
    addu a1, s3, v0
    beqz s2, L_002D2498
    nop
    lw v0, 0x0(s5)
    andi v0, v0, 0x1
    beql v0, zero, L_002D247C
    lbu v0, 0x0(s5)
    b L_002D2484
    lw a1, 0x4(s5)
L_002D247C:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L_002D2484:
    daddu t0, s2, zero
    daddu a0, s5, zero
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu a3, zero, 0x1
L_002D2498:
    beql s3, zero, L_002D2638
    ld ra, 0x90(sp)
    lw v0, 0x0(s5)
    andi v0, v0, 0x1
    beql v0, zero, L_002D24B8
    lbu v0, 0x0(s5)
    b L_002D24C0
    lw a1, 0x4(s5)
L_002D24B8:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L_002D24C0:
    lb t1, 0xAC(sp)
    addu t0, s4, s3
    daddu a0, s5, zero
    daddu a3, s4, zero
    jal BasicString_ReplaceRange
    daddu a2, zero, zero
    b L_002D2634
    nop
L_002D24E0:
    sltu v0, zero, s2
    dsrl32 v1, v1, 0
    daddu a0, s5, zero
    dsubu v1, s0, v1
    daddu s6, zero, zero
    dsubu s1, v1, v0
    jal BasicString_Reserve
    daddu s0, zero, zero
    lbu v1, 0xA7(sp)
    beql v1, zero, L_002D2524
    andi v1, fp, 0xFFFF
    bgez s1, L_002D251C
    dsra s0, s1, 1
    daddiu v1, s1, 0x1
    dsra s0, v1, 1
L_002D251C:
    b L_002D2538
    dsubu s6, s1, s0
L_002D2524:
    andi v1, v1, 0x20
    andi v1, v1, 0xFFFF
    beql v1, zero, L_002D2538
    daddu s6, s1, zero
    daddu s0, s1, zero
L_002D2538:
    beqz s6, L_002D2578
    nop
    lw v0, 0x0(s5)
    andi v0, v0, 0x1
    beql v0, zero, L_002D2558
    lbu v0, 0x0(s5)
    b L_002D2560
    lw a1, 0x4(s5)
L_002D2558:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L_002D2560:
    dsll32 a3, s6, 0
    daddu a0, s5, zero
    dsra32 a3, a3, 0
    daddu a2, zero, zero
    jal func_002CE8A0
    daddu t0, s7, zero
L_002D2578:
    beqz s2, L_002D25B4
    nop
    lw v0, 0x0(s5)
    andi v0, v0, 0x1
    beql v0, zero, L_002D2598
    lbu v0, 0x0(s5)
    b L_002D25A0
    lw a1, 0x4(s5)
L_002D2598:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L_002D25A0:
    daddu t0, s2, zero
    daddu a0, s5, zero
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu a3, zero, 0x1
L_002D25B4:
    beqz s3, L_002D25F4
    nop
    lw v0, 0x0(s5)
    andi v0, v0, 0x1
    beql v0, zero, L_002D25D4
    lbu v0, 0x0(s5)
    b L_002D25DC
    lw a1, 0x4(s5)
L_002D25D4:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L_002D25DC:
    lb t1, 0xA8(sp)
    addu t0, s4, s3
    daddu a3, s4, zero
    daddu a0, s5, zero
    jal BasicString_ReplaceRange
    daddu a2, zero, zero
L_002D25F4:
    beqz s0, L_002D2634
    nop
    lw v0, 0x0(s5)
    andi v0, v0, 0x1
    beql v0, zero, L_002D2614
    lbu v0, 0x0(s5)
    b L_002D261C
    lw a1, 0x4(s5)
L_002D2614:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L_002D261C:
    dsll32 a3, s0, 0
    daddu a0, s5, zero
    dsra32 a3, a3, 0
    daddu t0, s7, zero
    jal func_002CE8A0
    daddu a2, zero, zero
L_002D2634:
    ld ra, 0x90(sp)
L_002D2638:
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
    addiu sp, sp, 0xB0
}
