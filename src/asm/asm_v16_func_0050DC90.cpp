/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_0034E260(void);
extern "C" void func_00420340(void);
extern "C" void func_00420350(void);
extern "C" void func_00445C80(void);
extern "C" void func_00445DB0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DBA0(void);
extern "C" void func_0050FA60(void);
extern "C" void func_0050FCC0(void);
extern "C" void func_005104D0(void);
extern "C" void func_005126A0(void);
extern "C" void func_00512E20(void);
extern "C" void func_00513B40(void);
extern "C" void func_00513B90(void);
extern "C" void func_005142D0(void);
extern "C" void func_00514570(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_0050DC90(void) {
    addiu sp, sp, -0x40
    addiu v0, zero, 0x8
    sd ra, 0x20(sp)
    addiu v1, sp, 0x38
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v1, L0050DCCC
    daddu s1, a0, zero
L0050DCB0:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0050DCB0
    nop
L0050DCCC:
    lui v1, 0x81
    lui v0, 0x81
    lw v1, 0x60B0(v1)
    lw v0, 0x6050(v0)
    sw v1, 0x38(sp)
    sw v0, 0x3C(sp)
    lbu v0, 0x96(s1)
    sltiu at, v0, 0x6
    beql at, zero, L0050DFA4
    lbu a3, 0x9E(s1)
    lui v1, 0x81
    sll v0, v0, 2
    addiu v1, v1, 0x6790
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    sb zero, 0x9D(s1)
    addiu v0, zero, 0x11
    lbu v1, 0x94(s1)
    bnel v1, v0, L0050DD28
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0050DD28:
    sb v0, 0x9E(s1)
    daddu a0, s1, zero
    lb v1, 0x9C(s1)
    daddu a1, zero, zero
    lb v0, 0x9F(s1)
    addu v0, v1, v0
    jal func_005126A0
    andi a2, v0, 0xFF
    lbu v0, 0x96(s1)
    addiu v0, v0, 0x1
    b L0050DFA0
    sb v0, 0x96(s1)
    jal func_0050FCC0
    daddu a0, s1, zero
    andi v0, v0, 0xFF
    bnez v0, L0050DFA0
    nop
    lbu v0, 0x96(s1)
    addiu v0, v0, 0x1
    b L0050DFA0
    sb v0, 0x96(s1)
    daddu a0, s1, zero
    addiu a1, s1, 0x9E
    addiu a2, zero, 0x40
    addiu a3, zero, 0x80
    daddu t0, zero, zero
    addiu t1, zero, 0x1
    jal func_00513B90
    daddu t2, zero, zero
    beqz v0, L0050DFA0
    nop
    addiu v1, zero, 0x2
    bnel v0, v1, L0050DDBC
    lb v1, 0x9E(s1)
    addiu v0, zero, 0x1
    sb v0, 0x9E(s1)
    lb v1, 0x9E(s1)
L0050DDBC:
    addiu v0, zero, 0x1
    bnel v1, v0, L0050DDD8
    daddu a0, s1, zero
    jal func_00445DB0
    daddu a0, s1, zero
    b L0050DDE4
    lb v0, 0x9E(s1)
L0050DDD8:
    jal func_00445C80
    nop
    lb v0, 0x9E(s1)
L0050DDE4:
    lui a3, 0x81
    addiu a0, sp, 0x30
    addiu a1, s1, 0x6B0
    addiu a3, a3, 0x66D8
    sll v0, v0, 2
    addu v0, v0, sp
    lw a2, 0x38(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x30
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x30(sp)
    lbu v0, 0x96(s1)
    addiu v0, v0, 0x1
    b L0050DFA0
    sb v0, 0x96(s1)
    lb v0, 0x9E(s1)
    sll v0, v0, 2
    addu v0, v0, sp
    lw a1, 0x38(v0)
    jal func_00514570
    addiu a0, s1, 0x6B0
    beqz v0, L0050DFA0
    nop
    jal func_0050FA60
    daddu a0, s1, zero
    lbu v0, 0x96(s1)
    addiu v0, v0, 0x1
    b L0050DFA0
    sb v0, 0x96(s1)
    jal func_005104D0
    daddu a0, s1, zero
    andi v0, v0, 0xFF
    bnez v0, L0050DFA0
    nop
    lbu v0, 0x96(s1)
    addiu v0, v0, 0x1
    b L0050DFA0
    sb v0, 0x96(s1)
    lb v1, 0x9E(s1)
    addiu v0, zero, 0x1
    bne v1, v0, L0050DED8
    nop
    lbu v0, 0x95(s1)
    addiu a1, zero, 0xF
    bnel v0, a1, L0050DEBC
    daddu a0, s1, zero
    jal func_00513B40
    daddu a0, s1, zero
    b L0050DEC8
    daddu a0, s1, zero
L0050DEBC:
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s1, zero
L0050DEC8:
    jal func_005142D0
    daddu a1, zero, zero
    b L0050DFA0
    nop
L0050DED8:
    bnez v1, L0050DFA0
    nop
    lbu v1, 0x94(s1)
    addiu v0, zero, 0x12
    bnel v1, v0, L0050DF04
    addiu v0, zero, 0x13
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x5
    b L0050DF2C
    daddu a0, s1, zero
L0050DF04:
    bnel v1, v0, L0050DF20
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00513B40
    addiu a1, zero, 0x8
    b L0050DF28
    nop
L0050DF20:
    jal func_00513B40
    addiu a1, zero, 0x6
L0050DF28:
    daddu a0, s1, zero
L0050DF2C:
    jal func_005142D0
    addiu a1, zero, 0xA
    lw v0, 0x98(s1)
    bnel v0, zero, L0050DF54
    lb v1, 0x9C(s1)
    jal func_00420340
    nop
    jal func_00420350
    daddu a0, v0, zero
    lb v1, 0x9C(s1)
L0050DF54:
    lb v0, 0x9F(s1)
    jal func_0047D8A0
    addu s0, v1, v0
    dsll32 a1, s0, 24
    daddu a0, v0, zero
    jal func_0047DBA0
    dsra32 a1, a1, 24
    jal func_0034E260
    lw a0, -0x4BF0(gp)
    jal func_00680488
    nop
    andi v0, v0, 0x3
    lw v1, -0x4BF0(gp)
    negu a0, v0
    addiu v0, zero, 0x5490
    addiu a0, a0, -0x1
    mult v0, s0, v0
    addu v0, v0, v1
    sw a0, 0x1C(v0)
L0050DFA0:
    lbu a3, 0x9E(s1)
L0050DFA4:
    daddu a0, s1, zero
    addiu a1, sp, 0x38
    jal func_00512E20
    addiu a2, zero, 0x2
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

