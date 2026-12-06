/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_0034E260(void);
extern "C" void func_0034E2E0(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void KeyNavi_PlayClose(void);
extern "C" void func_00445C80(void);
extern "C" void func_00445DB0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DBA0(void);
extern "C" void func_0050EB40(void);
extern "C" void func_0050F2C0(void);
extern "C" void func_0050F980(void);
extern "C" void func_0050FA60(void);
extern "C" void func_0050FCC0(void);
extern "C" void func_005104D0(void);
extern "C" void func_005126A0(void);
extern "C" void func_00512E20(void);
extern "C" void func_00513B40(void);
extern "C" void func_00513B90(void);
extern "C" void func_005142D0(void);
extern "C" void func_00514570(void);
#pragma schedule off
extern "C" asm void func_0050D960(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, 0xC
    sd ra, 0x20(sp)
    addiu v1, sp, 0x40
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v1, L0050D99C
    daddu s0, a0, zero
L0050D980:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0050D980
    nop
L0050D99C:
    lui v0, 0x81
    lui v1, 0x81
    lw a0, 0x6080(v0)
    lw v1, 0x6068(v1)
    lui v0, 0x81
    sw a0, 0x40(sp)
    lw v0, 0x6050(v0)
    sw v1, 0x44(sp)
    sw v0, 0x48(sp)
    lbu v0, 0x96(s0)
    sltiu at, v0, 0x6
    beql at, zero, L0050DC64
    lbu a3, 0x9E(s0)
    lui v1, 0x81
    sll v0, v0, 2
    addiu v1, v1, 0x6770
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    sb zero, 0x9D(s0)
    daddu a0, s0, zero
    sb zero, 0x9E(s0)
    daddu a1, zero, zero
    lb v1, 0x9C(s0)
    lb v0, 0x9F(s0)
    addu v0, v1, v0
    jal func_005126A0
    andi a2, v0, 0xFF
    jal func_0050EB40
    daddu a0, s0, zero
    lbu v0, 0x96(s0)
    addiu v0, v0, 0x1
    b L0050DC60
    sb v0, 0x96(s0)
    jal func_0050FCC0
    daddu a0, s0, zero
    andi v0, v0, 0xFF
    bnez v0, L0050DC60
    nop
    lbu v0, 0x96(s0)
    addiu v0, v0, 0x1
    b L0050DC60
    sb v0, 0x96(s0)
    daddu a0, s0, zero
    addiu a1, s0, 0x9E
    addiu a2, zero, 0x40
    addiu a3, zero, 0x80
    daddu t0, zero, zero
    addiu t1, zero, 0x2
    jal func_00513B90
    daddu t2, zero, zero
    beqz v0, L0050DC60
    nop
    addiu v1, zero, 0x2
    bnel v0, v1, L0050DA88
    lb v1, 0x9E(s0)
    sb v1, 0x9E(s0)
    lb v1, 0x9E(s0)
L0050DA88:
    addiu v0, zero, 0x2
    bnel v1, v0, L0050DAA4
    daddu a0, s0, zero
    jal func_00445DB0
    daddu a0, s0, zero
    b L0050DAB0
    lb v0, 0x9E(s0)
L0050DAA4:
    jal func_00445C80
    nop
    lb v0, 0x9E(s0)
L0050DAB0:
    lui a3, 0x81
    addiu a0, sp, 0x38
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x66D8
    sll v0, v0, 2
    addu v0, v0, sp
    lw a2, 0x40(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    lbu v0, 0x96(s0)
    addiu v0, v0, 0x1
    b L0050DC60
    sb v0, 0x96(s0)
    lb v0, 0x9E(s0)
    sll v0, v0, 2
    addu v0, v0, sp
    lw a1, 0x40(v0)
    jal func_00514570
    addiu a0, s0, 0x6B0
    beqz v0, L0050DC60
    nop
    lb v1, 0x9E(s0)
    beql v1, zero, L0050DB68
    lb v1, 0x9C(s0)
    addiu v0, zero, 0x1
    beql v1, v0, L0050DB58
    daddu a0, s0, zero
    addiu v0, zero, 0x2
    beql v1, v0, L0050DB48
    daddu a0, s0, zero
    b L0050DBC4
    lbu v0, 0x96(s0)
L0050DB48:
    jal func_0050FA60
    nop
    b L0050DBC0
    nop
L0050DB58:
    jal func_0050F2C0
    nop
    b L0050DBC0
    nop
L0050DB68:
    lb v0, 0x9F(s0)
    jal func_0047D8A0
    addu s1, v1, v0
    dsll32 a1, s1, 24
    daddu a0, v0, zero
    jal func_0047DBA0
    dsra32 a1, a1, 24
    jal func_0034E260
    lw a0, -0x4BF0(gp)
    lw a0, -0x4BF0(gp)
    jal func_0034E2E0
    daddu a1, s1, zero
    jal func_0050F980
    daddu a0, s0, zero
    jal func_0050FA60
    daddu a0, s0, zero
    lui a1, 0x81
    daddu a0, s0, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x66F8
    jal KeyNavi_PlayClose
    daddu a0, s0, zero
L0050DBC0:
    lbu v0, 0x96(s0)
L0050DBC4:
    addiu v0, v0, 0x1
    b L0050DC60
    sb v0, 0x96(s0)
    jal func_005104D0
    daddu a0, s0, zero
    andi v0, v0, 0xFF
    bnez v0, L0050DC60
    nop
    lbu v0, 0x96(s0)
    addiu v0, v0, 0x1
    b L0050DC60
    sb v0, 0x96(s0)
    lb v1, 0x9E(s0)
    beql v1, zero, L0050DC58
    daddu a0, s0, zero
    addiu v0, zero, 0x1
    beql v1, v0, L0050DC3C
    daddu a0, s0, zero
    addiu v0, zero, 0x2
    beql v1, v0, L0050DC20
    daddu a0, s0, zero
    b L0050DC60
    nop
L0050DC20:
    jal func_00513B40
    addiu a1, zero, 0xE
    daddu a0, s0, zero
    jal func_005142D0
    daddu a1, zero, zero
    b L0050DC60
    nop
L0050DC3C:
    jal func_00513B40
    addiu a1, zero, 0x15
    daddu a0, s0, zero
    jal func_005142D0
    addiu a1, zero, 0x4
    b L0050DC60
    nop
L0050DC58:
    jal func_00513B40
    addiu a1, zero, 0x18
L0050DC60:
    lbu a3, 0x9E(s0)
L0050DC64:
    daddu a0, s0, zero
    addiu a1, sp, 0x40
    jal func_00512E20
    addiu a2, zero, 0x3
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

