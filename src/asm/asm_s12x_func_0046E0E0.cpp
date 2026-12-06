/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void FadeAdaptor_vfunc02(void);
extern "C" void func_000D34A0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00218990(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367270(void);
extern "C" void func_0036CE50(void);
extern "C" void func_00469290(void);
extern "C" void func_00469360(void);
extern "C" void func_00469500(void);
extern "C" void func_004696C0(void);
extern "C" void func_00469D10(void);
extern "C" void func_0046A5B0(void);
extern "C" void func_0046C630(void);
extern "C" void func_0046C890(void);
extern "C" void func_0046CC50(void);
extern "C" void func_0046DAD0(void);
extern "C" void func_0046DBE0(void);
extern "C" void func_0046DD20(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0046E0E0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_004696C0
    sq s0, 0x0(sp)
    jal func_00469290
    daddu a0, s1, zero
    jal func_00469500
    daddu a0, s1, zero
    jal func_00469360
    daddu a0, s1, zero
    jal func_0046DD20
    daddu a0, s1, zero
    lbu v0, -0x5BD8(gp)
    bnel v0, zero, L0046E248
    daddu a0, s1, zero
    jal func_00469D10
    daddu a0, s1, zero
    bnez v0, L0046E244
    nop
    lw v0, -0x5368(gp)
    bnel v0, zero, L0046E190
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0046E180
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0x7EE8
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0046E180:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0046E190:
    lw v0, 0x28(v0)
    xori v0, v0, 0x6
    sltiu v0, v0, 0x1
    beql v0, zero, L0046E1C4
    lbu v0, 0x70(s1)
    jal func_00364F90
    nop
    jal func_0036CE50
    daddu a0, v0, zero
    bnel v0, zero, L0046E1D0
    daddiu v0, zero, 0x1
    b L0046E1D0
    daddu v0, zero, zero
L0046E1C4:
    beql v0, zero, L0046E1D0
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0046E1D0:
    andi v0, v0, 0xFF
    bnel v0, zero, L0046E1FC
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3460
    jal func_00681230
    addiu a2, a2, -0x3278
    b L0046E210
    nop
L0046E1FC:
    lui a2, 0x80
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3450
    jal func_00681230
    addiu a2, a2, -0x3278
L0046E210:
    lui a2, 0x80
    addiu a0, sp, 0x98
    addiu a1, s1, 0x24C
    addiu a2, a2, -0x3378
    addiu a3, sp, 0x60
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
L0046E244:
    daddu a0, s1, zero
L0046E248:
    jal func_0046DAD0
    nop
    jal func_0046CC50
    daddu a0, s1, zero
    lw v0, -0x5368(gp)
    bnel v0, zero, L0046E2B0
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0046E2A0
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0x7EE8
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0046E2A0:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0046E2B0:
    lw v0, 0x28(v0)
    xori v0, v0, 0x6
    sltiu v0, v0, 0x1
    beql v0, zero, L0046E2E4
    lbu v0, 0x70(s1)
    jal func_00364F90
    nop
    jal func_0036CE50
    daddu a0, v0, zero
    bnel v0, zero, L0046E2F0
    daddiu s0, zero, 0x1
    b L0046E2F0
    daddu s0, zero, zero
L0046E2E4:
    beql v0, zero, L0046E2F0
    daddu s0, zero, zero
    daddiu s0, zero, 0x1
L0046E2F0:
    lui a1, 0x80
    addiu a0, s1, 0x24C
    jal func_002173B0
    addiu a1, a1, -0x3378
    beql v0, zero, L0046E38C
    lbu v1, 0x2D(s1)
    andi v0, s0, 0xFF
    bnel v0, zero, L0046E354
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x90
    addiu a1, s1, 0x24C
    addiu a2, a2, -0x3378
    addiu a3, a3, -0x32D0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    b L0046E388
    nop
L0046E354:
    lui a3, 0x80
    addiu a0, sp, 0x88
    addiu a1, s1, 0x24C
    addiu a2, a2, -0x3378
    addiu a3, a3, -0x32C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
L0046E388:
    lbu v1, 0x2D(s1)
L0046E38C:
    dsll32 v0, v1, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L0046E3B0
    daddiu v0, zero, 0x1
    dsll32 v0, v1, 30
    dsrl32 v0, v0, 31
    beql v0, zero, L0046E3B0
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0046E3B0:
    beql v0, zero, L0046E428
    daddu a0, s1, zero
    lui a0, 0x89
    jal func_000D34A0
    addiu a0, a0, 0x7ED0
    lbu v0, 0x2D(s1)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0046E3E4
    lbu v0, 0x2D(s1)
    jal func_0046C630
    daddu a0, s1, zero
    lbu v0, 0x2D(s1)
L0046E3E4:
    dsll32 v0, v0, 30
    dsrl32 v0, v0, 31
    beqz v0, L0046E424
    nop
    lui a0, 0x89
    jal FadeAdaptor_vfunc02
    addiu a0, a0, 0x7ED0
    beqz v0, L0046E424
    nop
    andi v0, zero, 0x1
    lbu a0, 0x2D(s1)
    sll v1, v0, 1
    addiu v0, zero, -0x3
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x2D(s1)
L0046E424:
    daddu a0, s1, zero
L0046E428:
    jal func_0046C890
    nop
    lbu a0, 0x2C(s1)
    dsll32 v1, a0, 25
    dsrl32 v1, v1, 31
    bnel v1, zero, L0046E488
    daddiu v1, zero, 0x1
    dsll32 v1, a0, 29
    dsrl32 v1, v1, 31
    bnez v1, L0046E484
    nop
    dsll32 v1, a0, 28
    dsrl32 v1, v1, 31
    bnez v1, L0046E484
    nop
    dsll32 v1, a0, 27
    dsrl32 v1, v1, 31
    bnez v1, L0046E484
    nop
    dsll32 v1, a0, 26
    dsrl32 v1, v1, 31
    beql v1, zero, L0046E488
    daddu v1, zero, zero
L0046E484:
    daddiu v1, zero, 0x1
L0046E488:
    bnel v1, zero, L0046E614
    ld ra, 0x30(sp)
    sw zero, 0x5C(s1)
    daddu s0, zero, zero
L0046E498:
    jal func_00364F90
    addiu s2, s0, 0x3
    daddu a0, v0, zero
    jal func_00367270
    daddu a1, s2, zero
    beql v0, zero, L0046E5F4
    addiu s0, s0, 0x1
    jal func_00364F90
    nop
    daddu a1, s2, zero
    jal func_00367270
    daddu a0, v0, zero
    bnel v0, zero, L0046E4D8
    lw v0, -0x5368(gp)
    b L0046E5CC
    daddu v0, zero, zero
L0046E4D8:
    bnel v0, zero, L0046E52C
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0046E51C
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0x7EE8
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0046E51C:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0046E52C:
    lw v0, 0x28(v0)
    xori v0, v0, 0x6
    sltiu v0, v0, 0x1
    beql v0, zero, L0046E560
    lbu v0, 0x70(s1)
    jal func_00364F90
    nop
    jal func_0036CE50
    daddu a0, v0, zero
    bnel v0, zero, L0046E56C
    daddiu v0, zero, 0x1
    b L0046E56C
    daddu v0, zero, zero
L0046E560:
    beql v0, zero, L0046E56C
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0046E56C:
    andi v0, v0, 0xFF
    bnel v0, zero, L0046E59C
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a3, s0, 0x41
    addiu a0, sp, 0x40
    addiu a1, a1, -0x3398
    jal func_00681230
    addiu a2, a2, -0x3388
    b L0046E5B8
    addiu a0, s1, 0x24C
L0046E59C:
    lui a2, 0x80
    addiu a3, s0, 0x41
    addiu a0, sp, 0x40
    addiu a1, a1, -0x3398
    jal func_00681230
    addiu a2, a2, -0x3380
    addiu a0, s1, 0x24C
L0046E5B8:
    jal func_00218990
    addiu a1, sp, 0x40
    beql v0, zero, L0046E5CC
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L0046E5CC:
    beqz v0, L0046E5F0
    nop
    lw v0, 0x5C(s1)
    sll v0, v0, 2
    addu v0, s1, v0
    sw s0, 0x60(v0)
    lw v0, 0x5C(s1)
    addiu v0, v0, 0x1
    sw v0, 0x5C(s1)
L0046E5F0:
    addiu s0, s0, 0x1
L0046E5F4:
    sltiu v0, s0, 0x6
    bnez v0, L0046E498
    nop
    jal func_0046A5B0
    daddu a0, s1, zero
    jal func_0046DBE0
    daddu a0, s1, zero
    ld ra, 0x30(sp)
L0046E614:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

