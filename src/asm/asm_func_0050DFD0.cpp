/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001ED970(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_0034E260(void);
extern "C" void func_0034E2E0(void);
extern "C" void func_003E85F0(void);
extern "C" void func_00445C80(void);
extern "C" void func_00445DB0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DBA0(void);
extern "C" void func_004BE910(void);
extern "C" void func_004FA790(void);
extern "C" void func_004FA7A0(void);
extern "C" void func_004FD360(void);
extern "C" void func_0050FA60(void);
extern "C" void func_0050FB40(void);
extern "C" void func_0050FCC0(void);
extern "C" void func_005104D0(void);
extern "C" void func_00513250(void);
extern "C" void func_00513B40(void);
extern "C" void func_00513B90(void);
extern "C" void func_00514570(void);
extern "C" void func_006FF0E0(void);
#pragma schedule off
extern "C" asm void func_0050DFD0(void) {
    addiu sp, sp, -0xA0
    addiu v0, zero, 0x18
    sd ra, 0x50(sp)
    addiu v1, sp, 0x80
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu a0, 0x94(a0)
    beqz v1, L0050E020
    addiu s1, a0, -0x14
L0050E004:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0050E004
    nop
L0050E020:
    lui v1, 0x81
    lui v0, 0x81
    lw v1, 0x6140(v1)
    lui a2, 0x77
    lw v0, 0x6128(v0)
    addiu a2, a2, -0x74F0
    addiu a1, sp, 0x60
    addiu a0, zero, 0x3
    sw v1, 0x80(sp)
    sw v0, 0x84(sp)
    sw v1, 0x88(sp)
    sw v1, 0x90(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x94(sp)
L0050E058:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L0050E058
    addiu a1, a1, 0x8
    lbu v0, 0x96(s4)
    sltiu at, v0, 0x6
    beql at, zero, L0050E354
    sll v0, s1, 3
    lui v1, 0x81
    sll v0, v0, 2
    addiu v1, v1, 0x67B0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    sb zero, 0x9D(s4)
    addiu v0, zero, 0x14
    lbu v1, 0x94(s4)
    bnel v1, v0, L0050E0C0
    sb zero, 0x9E(s4)
    addiu v0, zero, 0x1
    sb v0, 0x9E(s4)
L0050E0C0:
    lbu v0, 0x96(s4)
    addiu v0, v0, 0x1
    b L0050E350
    sb v0, 0x96(s4)
    jal func_0050FCC0
    daddu a0, s4, zero
    andi v0, v0, 0xFF
    bnez v0, L0050E350
    nop
    lbu v0, 0x96(s4)
    addiu v0, v0, 0x1
    b L0050E350
    sb v0, 0x96(s4)
    daddu a0, s4, zero
    addiu a1, s4, 0x9E
    addiu a2, zero, 0x40
    addiu a3, zero, 0x80
    daddu t0, zero, zero
    addiu t1, zero, 0x1
    jal func_00513B90
    daddu t2, zero, zero
    beqz v0, L0050E350
    nop
    addiu v1, zero, 0x2
    bnel v0, v1, L0050E134
    lb v1, 0x9E(s4)
    addiu v0, zero, 0x1
    sb v0, 0x9E(s4)
    lb v1, 0x9E(s4)
L0050E134:
    addiu v0, zero, 0x1
    bnel v1, v0, L0050E150
    daddu a0, s4, zero
    jal func_00445DB0
    daddu a0, s4, zero
    b L0050E15C
    lb v1, 0x9E(s4)
L0050E150:
    jal func_00445C80
    nop
    lb v1, 0x9E(s4)
L0050E15C:
    sll v0, s1, 3
    lui a3, 0x81
    addu v0, v0, sp
    addiu a0, sp, 0x98
    addiu a1, s4, 0x6B0
    sll v1, v1, 2
    addiu a3, a3, 0x66D8
    addu v0, v1, v0
    lw a2, 0x80(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lbu v0, 0x96(s4)
    addiu v0, v0, 0x1
    b L0050E350
    sb v0, 0x96(s4)
    lb v1, 0x9E(s4)
    sll v0, s1, 3
    addu v0, v0, sp
    sll v1, v1, 2
    addu v0, v1, v0
    lw a1, 0x80(v0)
    jal func_00514570
    addiu a0, s4, 0x6B0
    beqz v0, L0050E350
    nop
    lb v0, 0x9E(s4)
    bnel v0, zero, L0050E1F0
    daddu a0, s4, zero
    jal func_0050FA60
    daddu a0, s4, zero
    daddu a0, s4, zero
L0050E1F0:
    jal func_0050FB40
    nop
    lbu v0, 0x96(s4)
    addiu v0, v0, 0x1
    b L0050E350
    sb v0, 0x96(s4)
    jal func_005104D0
    daddu a0, s4, zero
    andi v0, v0, 0xFF
    bnez v0, L0050E350
    nop
    lbu v0, 0x96(s4)
    addiu v0, v0, 0x1
    b L0050E350
    sb v0, 0x96(s4)
    lb v1, 0x9E(s4)
    sll v0, s1, 3
    addu a0, v0, sp
    addiu s0, a0, 0x60
    addiu v0, zero, 0x9
    sll v1, v1, 2
    addu v1, s0, v1
    lw v1, 0x0(v1)
    bnel v1, v0, L0050E308
    addiu v0, zero, 0xD
    lw a1, 0xA0(s4)
    lw a0, 0xA4(s4)
    lb v1, 0x9C(s4)
    lb v0, 0x9F(s4)
    addu s3, a1, a0
    addu s2, v1, v0
    jal func_004FA790
    sb zero, 0x15D(s4)
    lbu v0, 0x0(v0)
    addiu a0, zero, 0x1
    jal func_004FA7A0
    sb v0, 0x15B(s4)
    lw a0, -0x4BF0(gp)
    jal func_0034E2E0
    daddu a1, s3, zero
    jal func_0047D8A0
    nop
    dsll32 a1, s2, 24
    daddu a0, v0, zero
    jal func_0047DBA0
    dsra32 a1, a1, 24
    jal func_0034E260
    lw a0, -0x4BF0(gp)
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    daddu a0, v0, zero
    jal func_006FF0E0
    daddu a1, s2, zero
    bnel v0, zero, L0050E33C
    lb v0, 0x9E(s4)
    addiu v0, zero, 0x5490
    lw a2, -0x4BF0(gp)
    mult v1, s3, v0
    daddu a0, s4, zero
    addiu a1, zero, 0xA
    addiu a2, a2, 0x1C
    addu v1, a2, v1
    mult1 v0, s2, v0
    lw v1, 0x0(v1)
    addu v0, a2, v0
    jal func_00513B40
    sw v1, 0x0(v0)
    b L0050E350
    nop
L0050E308:
    bne v1, v0, L0050E338
    nop
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, zero, 0x19
    addiu a3, zero, 0x1
    jal func_004BE910
    sb zero, 0x159(s4)
    jal func_003E85F0
    daddu a0, s4, zero
L0050E338:
    lb v0, 0x9E(s4)
L0050E33C:
    sll v0, v0, 2
    addu v0, s0, v0
    lbu a1, 0x0(v0)
    jal func_00513B40
    daddu a0, s4, zero
L0050E350:
    sll v0, s1, 3
L0050E354:
    lbu a3, 0x9E(s4)
    addu v0, v0, sp
    daddu a0, s4, zero
    addiu a1, v0, 0x80
    jal func_00513250
    addiu a2, zero, 0x2
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

