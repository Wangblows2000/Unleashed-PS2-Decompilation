/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void FadeAdaptor_vfunc02(void);
extern "C" void FadeAdaptor_vfunc05(void);
extern "C" void FadeAdaptor_vfunc06(void);
extern "C" void func_001ED9C0(void);
extern "C" void func_00217920(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367270(void);
extern "C" void func_00463390(void);
extern "C" void func_00467480(void);
extern "C" void func_0046B3D0(void);
extern "C" void func_0046C7B0(void);
extern "C" void func_0046DA20(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0046C2B0(void) {
    addiu sp, sp, -0xB0
    lbu v0, -0x5BF0(gp)
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v0, L0046C2E4
    daddu s0, a0, zero
    jal func_001ED9C0
    lw a0, -0x5028(gp)
    jal func_00463390
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    beql v0, v1, L0046C624
    ld ra, 0x10(sp)
L0046C2E4:
    jal func_0046C7B0
    daddu a0, s0, zero
    bnez v0, L0046C620
    nop
    lbu v0, -0x5BEC(gp)
    beql v0, zero, L0046C30C
    lbu v1, 0x2D(s0)
    jal func_00467480
    daddu a0, s0, zero
    lbu v1, 0x2D(s0)
L0046C30C:
    andi t4, zero, 0x1
    addiu v0, zero, -0x3
    daddiu a0, zero, 0x2
    addiu t2, zero, -0x5
    sll t3, t4, 2
    and v1, v1, v0
    addiu t0, zero, -0x11
    or v1, v1, a0
    sll t1, t4, 4
    sb v1, 0x2D(s0)
    lui a0, 0x89
    lbu t5, 0x2C(s0)
    addiu a2, zero, -0x21
    sll a3, t4, 5
    addiu a1, zero, -0x2
    sll v1, t4, 1
    addiu a0, a0, 0x7ED0
    and t2, t5, t2
    or t2, t2, t3
    sb t2, 0x2C(s0)
    lbu t2, 0x2C(s0)
    and t0, t2, t0
    or t0, t0, t1
    sb t0, 0x2C(s0)
    lbu t0, 0x2C(s0)
    and a2, t0, a2
    or a2, a2, a3
    sb a2, 0x2C(s0)
    lbu a2, 0x2D(s0)
    and a1, a2, a1
    or a1, a1, t4
    sb a1, 0x2D(s0)
    lbu a1, 0x8D8(s0)
    and v0, a1, v0
    or v0, v0, v1
    sb v0, 0x8D8(s0)
    lwc1 $f0, -0x5BE4(gp)
    jal FadeAdaptor_vfunc02
    swc1 $f0, 0xAC(sp)
    lui a0, 0x89
    jal FadeAdaptor_vfunc05
    addiu a0, a0, 0x7ED0
    lwc1 $f12, -0x5BE8(gp)
    lui a0, 0x89
    jal FadeAdaptor_vfunc06
    addiu a0, a0, 0x7ED0
    lbu a1, 0xAE(sp)
    lui v1, 0x89
    lbu a3, 0xAC(sp)
    lui v0, 0x89
    lbu a2, 0xAD(sp)
    lui a0, 0x89
    sb a1, 0x7EDA(v1)
    lbu v1, 0xAF(sp)
    lui a1, 0x80
    sb a3, 0x7ED8(v0)
    addiu a1, a1, -0x32B0
    lui v0, 0x89
    sb a2, 0x7ED9(a0)
    addiu a0, s0, 0x3EC
    jal func_00217920
    sb v1, 0x7EDB(v0)
    lbu v1, -0x5BE0(gp)
    bnez v1, L0046C620
    nop
    jal func_0046B3D0
    daddu a0, s0, zero
    lui a1, 0x80
    addiu a0, s0, 0x24C
    jal func_00217920
    addiu a1, a1, -0x3370
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x24C
    addiu a2, a2, -0x3370
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    jal func_0046DA20
    daddu a0, s0, zero
    andi v0, v0, 0xFF
    bnel v0, zero, L0046C494
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3460
    jal func_00681230
    addiu a2, a2, -0x3458
    b L0046C4A8
    nop
L0046C494:
    lui a2, 0x80
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3450
    jal func_00681230
    addiu a2, a2, -0x3458
L0046C4A8:
    lui a1, 0x80
    addiu a0, s0, 0x24C
    jal func_00217920
    addiu a1, a1, -0x3378
    lui a2, 0x80
    addiu a0, sp, 0x98
    addiu a1, s0, 0x24C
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
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    daddu a1, zero, zero
    beqz v0, L0046C620
    nop
    jal func_0046DA20
    daddu a0, s0, zero
    andi v0, v0, 0xFF
    bnel v0, zero, L0046C53C
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, sp, 0x40
    addiu a1, a1, -0x3460
    jal func_00681230
    addiu a2, a2, -0x3458
    b L0046C550
    nop
L0046C53C:
    lui a2, 0x80
    addiu a0, sp, 0x40
    addiu a1, a1, -0x3450
    jal func_00681230
    addiu a2, a2, -0x3458
L0046C550:
    lui a1, 0x80
    addiu a0, s0, 0x24C
    jal func_00217920
    addiu a1, a1, -0x3360
    lui a2, 0x80
    addiu a0, sp, 0x90
    addiu a1, s0, 0x24C
    addiu a2, a2, -0x3360
    addiu a3, sp, 0x40
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    jal func_0046DA20
    daddu a0, s0, zero
    andi v0, v0, 0xFF
    bnel v0, zero, L0046C5C8
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, sp, 0x20
    addiu a1, a1, -0x3460
    jal func_00681230
    addiu a2, a2, -0x3458
    b L0046C5DC
    nop
L0046C5C8:
    lui a2, 0x80
    addiu a0, sp, 0x20
    addiu a1, a1, -0x3450
    jal func_00681230
    addiu a2, a2, -0x3458
L0046C5DC:
    lui a1, 0x80
    addiu a0, s0, 0x24C
    jal func_00217920
    addiu a1, a1, -0x3350
    lui a2, 0x80
    addiu a1, s0, 0x24C
    addiu a0, sp, 0x88
    addiu a2, a2, -0x3350
    addiu a3, sp, 0x20
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
L0046C620:
    ld ra, 0x10(sp)
L0046C624:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

