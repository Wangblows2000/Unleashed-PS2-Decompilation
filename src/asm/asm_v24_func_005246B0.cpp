/* ASM FALLBACK: 4 C attempts did not reproduce the original (switch layout and argument scheduling) */
#include "common.h"
extern "C" void func_0051E4D0(void);
extern "C" void func_00523BC0(void);
extern "C" void func_00523C60(void);
extern "C" void func_005242A0(void);
extern "C" void func_00524A50(void);
extern "C" void func_00536390(void);
extern "C" void func_005363C0(void);
extern "C" void func_005363E0(void);
extern "C" void func_00536410(void);
extern "C" void func_005381A0(void);
extern "C" void func_00538210(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_005246B0(void) {
    addiu sp, sp, -0x70
    lui v0, 0x8A
    sd ra, 0x40(sp)
    addiu v0, v0, -0x3640
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw zero, -0x422C(gp)
    sw v0, -0x4230(gp)
    lw v0, 0x1C(a0)
    lw s1, 0x38(a0)
    lw s2, 0x4(v0)
    lw s0, 0x0(v0)
    lw v1, 0x40(s2)
    andi v0, v1, 0x10
    beqz v0, L00524700
    daddu s3, a0, zero
    b L00524A2C
    daddu v0, zero, zero
L00524700:
    andi v0, v1, 0x8
    beql v0, zero, L0052471C
    lw v1, 0x40(s2)
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36EC(v0)
    lw v1, 0x40(s2)
L0052471C:
    lui v0, 0x4000
    and v0, v1, v0
    beqz v0, L00524730
    nop
    addiu s1, zero, 0x1
L00524730:
    bnez s1, L00524750
    nop
    lw v1, 0x0(s3)
    lw v0, 0x4(s3)
    bne v1, v0, L00524750
    nop
    b L00524A2C
    addiu v0, zero, 0x1
L00524750:
    lui v0, 0x8A
    sw zero, -0x36C8(v0)
    lw v0, 0x44(s2)
    andi v0, v0, 0x40
    beql v0, zero, L00524778
    lw v0, 0x40(s2)
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36E0(v0)
    lw v0, 0x40(s2)
L00524778:
    andi v0, v0, 0x1
    beql v0, zero, L00524794
    lw v1, 0x40(s2)
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x3710(v0)
    lw v1, 0x40(s2)
L00524794:
    lui v0, 0x100
    and v0, v1, v0
    beqz v0, L005247B0
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36E4(v0)
L005247B0:
    lui v0, 0x8A
    lui a0, 0x8A
    lw a1, -0x36E4(v0)
    addiu a0, a0, -0x3960
    sll a1, a1, 5
    lui v0, 0x8A
    addu a0, a0, a1
    lw v1, -0x36C8(v0)
    lw a0, 0x0(a0)
    lui v0, 0x8A
    sll a0, a0, 8
    or v1, v1, a0
    jal func_00523C60
    sw v1, -0x36C8(v0)
    jal func_00523BC0
    nop
    andi v0, s0, 0x800
    beql v0, zero, L0052480C
    lw a0, 0x40(s2)
    jal func_00524A50
    daddu a0, s3, zero
    b L00524A2C
    addiu v0, zero, 0x1
L0052480C:
    lui v0, 0x8A
    lw v1, -0x36D0(v0)
    lw a1, -0x414C(gp)
    andi a0, a0, 0x20
    not a2, a0
    lui v0, 0x8A
    lw a0, 0x44(s2)
    and a1, a1, a2
    lw v0, -0x3684(v0)
    or v1, a0, v1
    or s0, a1, v1
    beq s0, v0, L00524868
    nop
    addiu a0, sp, 0x50
    daddu a1, s0, zero
    jal func_005363E0
    daddu a2, zero, zero
    jal func_00536410
    addiu a0, sp, 0x50
    lui v1, 0x8A
    lui v0, 0x8A
    sw s0, -0x3684(v1)
    sw zero, -0x3680(v0)
L00524868:
    beql s1, zero, L00524880
    daddu a0, s2, zero
    jal func_00536390
    daddu a0, s2, zero
    b L0052488C
    addiu v1, zero, 0xFF
L00524880:
    jal func_005363C0
    nop
    addiu v1, zero, 0xFF
L0052488C:
    lwu a3, 0x48(s2)
    lw a1, -0x422C(gp)
    dsll32 v0, v1, 0
    or v0, v1, v0
    lw a0, -0x4230(gp)
    dsll v1, a3, 16
    addiu a2, zero, 0x42
    or v1, a3, v1
    addiu t0, a1, 0x1
    and a3, v1, v0
    jal func_00538270
    sw t0, -0x422C(gp)
    lw a1, -0x422C(gp)
    lw a0, -0x4230(gp)
    addiu v0, a1, 0x1
    sw v0, -0x422C(gp)
    lwu a3, 0x3C(s2)
    jal func_00538270
    addiu a2, zero, 0x47
    lw a3, 0x40(s2)
    lui v1, 0x1
    lui v0, 0x77
    lw a1, -0x422C(gp)
    addiu v0, v0, -0x7380
    lw a0, -0x4230(gp)
    and v1, a3, v1
    sltu a3, zero, v1
    addiu v1, a1, 0x1
    sw v1, -0x422C(gp)
    xori v1, a3, 0x1
    sll v1, v1, 3
    addu v0, v0, v1
    ld a3, 0x8(v0)
    jal func_00538270
    addiu a2, zero, 0x4E
    andi v0, s0, 0x10
    beql v0, zero, L005249C4
    lw v1, -0x424C(gp)
    jal func_005242A0
    addiu a0, s2, 0x50
    lw v1, 0x50(s2)
    addiu v0, zero, 0x4000
    andi v1, v1, 0x7F00
    beq v1, v0, L005249C0
    nop
    addiu v0, zero, 0x1000
    beq v1, v0, L005249C0
    nop
    addiu v0, zero, 0x800
    beq v1, v0, L005249C0
    nop
    addiu v0, zero, 0x2000
    beq v1, v0, L005249A0
    nop
    addiu v0, zero, 0x400
    beq v1, v0, L00524978
    nop
    b L005249C0
    nop
L00524978:
    lui v1, 0x8A
    lui a0, 0x77
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    addiu a0, a0, -0x4AD0
    ori v1, v1, 0x10
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L005249C0
    nop
L005249A0:
    lui v1, 0x8A
    lui a0, 0x77
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    addiu a0, a0, -0x4AD0
    ori v1, v1, 0x8
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
L005249C0:
    lw v1, -0x424C(gp)
L005249C4:
    lui v0, 0x8A
    bnez v1, L00524A08
    sw zero, -0x36C0(v0)
    lui v0, 0x8A
    lw v0, -0x3710(v0)
    bnel v0, zero, L00524A00
    addiu v1, zero, 0x1
    lui v0, 0x8A
    lw v0, -0x36E0(v0)
    bnel v0, zero, L00524A0C
    lw a2, -0x422C(gp)
    lw v0, -0x4254(gp)
    beqz v0, L00524A08
    nop
    addiu v1, zero, 0x1
L00524A00:
    lui v0, 0x8A
    sw v1, -0x36C0(v0)
L00524A08:
    lw a2, -0x422C(gp)
L00524A0C:
    lui a0, 0x8A
    addiu a0, a0, -0x3640
    jal func_005381A0
    addiu a1, zero, 0x100
    sw v0, -0x4230(gp)
    jal func_00538210
    daddu a0, v0, zero
    addiu v0, zero, 0x1
L00524A2C:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

