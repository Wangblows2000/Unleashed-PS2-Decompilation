/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_003302A0(void);
extern "C" void func_00332000(void);
extern "C" void func_003320E0(void);
extern "C" void func_00332470(void);
extern "C" void func_003325A0(void);
extern "C" void func_00332640(void);
extern "C" void func_00332690(void);
extern "C" void func_00332720(void);
extern "C" void func_00333040(void);
extern "C" void func_003336F0(void);
extern "C" void func_00333800(void);
extern "C" void func_003338A0(void);
extern "C" void func_00336510(void);
extern "C" void func_00420340(void);
extern "C" void func_00420450(void);
#pragma schedule off
extern "C" asm void func_00331680(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x4C(a0)
    dsll32 v1, v1, 28
    dsrl32 v1, v1, 31
    bnez v1, L003319DC
    daddu s2, a0, zero
    jal func_00420340
    nop
    jal func_00420450
    daddu a0, v0, zero
    beql v0, zero, L003319E0
    ld ra, 0x30(sp)
    lbu a0, 0x60(s2)
    sll v1, a0, 4
    subu a0, v1, a0
    sll v1, a0, 2
    subu v1, v1, a0
    sll v1, v1, 5
    addu v1, v0, v1
    addiu a1, v1, 0x4
    beqz a1, L003319DC
    nop
    lw a0, 0x64(s2)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 4
    addu s0, a1, v1
    beqz s0, L003319DC
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    andi v0, v0, 0x1
    lbu a0, 0x0(s0)
    sll v1, v0, 2
    addiu v0, zero, -0x5
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x0(s0)
    lbu v0, 0x88(s2)
    lw v1, 0x54(s2)
    andi v0, v0, 0x3
    sltu at, v0, v1
    beql at, zero, L00331764
    lw a0, -0x5028(gp)
    lbu a0, 0x0(s0)
    addiu v0, zero, -0x4
    andi v1, v1, 0x3
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x0(s0)
    lw a0, -0x5028(gp)
L00331764:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L00331820
    daddu a0, s2, zero
    lw v0, 0x58(s2)
    beql v0, zero, L00331790
    daddu a0, s2, zero
    lw v0, 0x5C(s2)
    sb v0, 0x2E(s0)
    daddu a0, s2, zero
L00331790:
    jal func_00332720
    nop
    beql v0, zero, L003317DC
    daddu s1, zero, zero
    jal func_00332690
    daddu a0, s2, zero
    swc1 $f0, 0x28(s0)
    daddu a0, s2, zero
    jal func_003320E0
    daddu a1, zero, zero
    daddu s1, v0, zero
    daddu a0, s2, zero
    jal func_00332470
    addiu a1, zero, 0x1
    beql v0, zero, L003317D8
    sh s1, 0x2C(s0)
    addiu s1, zero, 0x3E7
    sh s1, 0x2C(s0)
L003317D8:
    daddu s1, zero, zero
L003317DC:
    daddu a0, s2, zero
L003317E0:
    jal func_003325A0
    daddu a1, s1, zero
    beql v0, zero, L0033180C
    addiu s1, s1, 0x1
    daddu a0, s2, zero
    jal func_00332640
    daddu a1, s1, zero
    sll v0, s1, 2
    addu v0, s0, v0
    swc1 $f0, 0x4(v0)
    addiu s1, s1, 0x1
L0033180C:
    sltiu v0, s1, 0x8
    bnel v0, zero, L003317E0
    daddu a0, s2, zero
    b L00331908
    nop
L00331820:
    jal func_003336F0
    nop
    beql v0, zero, L0033184C
    daddu a0, s2, zero
    lbu a0, 0x12(s0)
    addiu v0, zero, -0x2
    daddiu v1, zero, 0x1
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x12(s0)
    daddu a0, s2, zero
L0033184C:
    jal func_00333800
    nop
    beql v0, zero, L00331878
    daddu a0, s2, zero
    lbu a0, 0x12(s0)
    addiu v0, zero, -0x3
    daddiu v1, zero, 0x2
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x12(s0)
    daddu a0, s2, zero
L00331878:
    jal func_003338A0
    nop
    beql v0, zero, L003318A4
    daddu a0, s2, zero
    lbu a0, 0x12(s0)
    addiu v0, zero, -0x5
    daddiu v1, zero, 0x4
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x12(s0)
    daddu a0, s2, zero
L003318A4:
    jal func_00332720
    nop
    beql v0, zero, L003318D4
    daddu a0, s2, zero
    jal func_00332690
    daddu a0, s2, zero
    swc1 $f0, 0x4(s0)
    daddu a0, s2, zero
    jal func_00332000
    mov.s $f12, $f0
    sh v0, 0x10(s0)
    daddu a0, s2, zero
L003318D4:
    jal func_00333040
    addiu a1, zero, 0x1
    beql v0, zero, L003318F0
    daddu a0, s2, zero
    lwc1 $f0, 0x148(s2)
    swc1 $f0, 0x8(s0)
    daddu a0, s2, zero
L003318F0:
    jal func_00333040
    addiu a1, zero, 0x2
    beqz v0, L00331908
    nop
    lwc1 $f0, 0x13C(s2)
    swc1 $f0, 0xC(s0)
L00331908:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beqz v0, L00331978
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L00331950
    daddu a0, s2, zero
    lw v1, 0x54(s2)
    addiu v0, zero, 0x3
    bne v1, v0, L00331978
    nop
    addiu v0, zero, 0x1
    b L00331978
    sb v0, 0x2E(s0)
L00331950:
    jal func_003336F0
    nop
    beqz v0, L00331978
    nop
    lbu a0, 0x12(s0)
    addiu v0, zero, -0x2
    daddiu v1, zero, 0x1
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x12(s0)
L00331978:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L003319D4
    nop
    jal func_00336510
    daddu a0, s2, zero
    beqz v0, L003319D4
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003319C0
    lbu a0, 0x12(s0)
    addiu v0, zero, 0x1
    b L003319D4
    sb v0, 0x2E(s0)
L003319C0:
    addiu v0, zero, -0x2
    daddiu v1, zero, 0x1
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x12(s0)
L003319D4:
    jal func_003302A0
    nop
L003319DC:
    ld ra, 0x30(sp)
L003319E0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

