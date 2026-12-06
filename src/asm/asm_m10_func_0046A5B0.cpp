/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00218990(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367270(void);
extern "C" void func_00445F00(void);
extern "C" void func_00469D10(void);
extern "C" void func_00469E50(void);
extern "C" void UiCapTime_PlayAreaLaboAnim(void);
extern "C" void UiCapTime_PlayAreaEggAnim(void);
extern "C" void UiCapTime_PlayAreaEntAnim(void);
extern "C" void func_0046A360(void);
extern "C" void func_0046C830(void);
extern "C" void func_0046DA20(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067EB10(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0046A5B0(void) {
    addiu sp, sp, -0x140
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    jal func_0046C830
    swc1 $f20, 0x0(sp)
    bnel v0, zero, L0046AF30
    ld ra, 0x70(sp)
    jal func_00469D10
    daddu a0, s4, zero
    beqz v0, L0046AF2C
    nop
    lb v0, -0x47D0(gp)
    bnel v0, zero, L0046A640
    lb v0, -0x47CC(gp)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x5DD8(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x5DCC(v0)
    swc1 $f1, 0x5DD0(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47D0(gp)
    swc1 $f0, 0x5DDC(v0)
    lb v0, -0x47CC(gp)
L0046A640:
    bnel v0, zero, L0046A684
    lb v0, -0x47C8(gp)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x5E68(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x5E5C(v0)
    swc1 $f1, 0x5E60(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47CC(gp)
    swc1 $f0, 0x5E6C(v0)
    lb v0, -0x47C8(gp)
L0046A684:
    bnel v0, zero, L0046A6C8
    lb v0, -0x47C4(gp)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x5EF8(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x5EEC(v0)
    swc1 $f1, 0x5EF0(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47C8(gp)
    swc1 $f0, 0x5EFC(v0)
    lb v0, -0x47C4(gp)
L0046A6C8:
    bnel v0, zero, L0046A70C
    lb v0, -0x47C0(gp)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x5F88(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x5F7C(v0)
    swc1 $f1, 0x5F80(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47C4(gp)
    swc1 $f0, 0x5F8C(v0)
    lb v0, -0x47C0(gp)
L0046A70C:
    bnel v0, zero, L0046A750
    lb v0, -0x47BC(gp)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x6018(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x600C(v0)
    swc1 $f1, 0x6010(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47C0(gp)
    swc1 $f0, 0x601C(v0)
    lb v0, -0x47BC(gp)
L0046A750:
    bnel v0, zero, L0046A794
    lb v0, -0x47B8(gp)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x60A8(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x609C(v0)
    swc1 $f1, 0x60A0(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47BC(gp)
    swc1 $f0, 0x60AC(v0)
    lb v0, -0x47B8(gp)
L0046A794:
    bnel v0, zero, L0046A7D8
    lbu v0, 0x2E(s4)
    lwc1 $f0, -0x5C08(gp)
    lui v1, 0x76
    lwc1 $f2, -0x5C10(gp)
    lui v0, 0x76
    lwc1 $f1, -0x5C0C(gp)
    lui a0, 0x76
    swc1 $f0, 0x6138(v1)
    lwc1 $f0, -0x5C04(gp)
    swc1 $f2, 0x612C(v0)
    swc1 $f1, 0x6130(a0)
    lui v0, 0x76
    addiu a0, zero, 0x1
    sb a0, -0x47B8(gp)
    swc1 $f0, 0x613C(v0)
    lbu v0, 0x2E(s4)
L0046A7D8:
    sltiu at, v0, 0x7
    beqz at, L0046A8C4
    nop
    lui v1, 0x80
    sll v0, v0, 2
    addiu v1, v1, -0x3250
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x5D60
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8DC
    lui v0, 0xBF80
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x5F10
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8D8
    nop
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x60C0
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8D8
    nop
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x5E80
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8D8
    nop
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x6030
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8D8
    nop
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x5FA0
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8D8
    nop
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x5DF0
    jal func_0067EB10
    addiu a2, zero, 0x84
    b L0046A8D8
    nop
L0046A8C4:
    lui a1, 0x76
    addiu a0, sp, 0xA0
    addiu a1, a1, 0x5D60
    jal func_0067EB10
    addiu a2, zero, 0x84
L0046A8D8:
    lui v0, 0xBF80
L0046A8DC:
    mtc1 v0, $f20
    lw v0, -0x52B0(gp)
    bnez v0, L0046A934
    addiu s3, zero, -0x1
    lb v0, -0x533C(gp)
    bnez v0, L0046A928
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7EB0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0046A928:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0046A934:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lw v1, 0x8(v0)
    andi v1, v1, 0xF0
    beqz v1, L0046AF2C
    daddu s0, v0, zero
    jal func_00445F00
    daddu a0, s4, zero
    lui v0, 0x3F80
    daddu a1, zero, zero
    mtc1 v0, $f1
    sll v0, a1, 1
L0046A964:
    addiu a0, a1, 0x1
    addu v0, v0, a1
    sll v0, v0, 2
    addu v0, v0, sp
    b L0046A9AC
    addiu v1, v0, 0xA0
L0046A97C:
    addu v0, v0, a0
    sll v0, v0, 2
    addu v0, v0, sp
    addiu v0, v0, 0xA0
    lwc1 $f2, 0x0(v0)
    lwc1 $f0, 0x0(v1)
    c.eq.s $f2, $f0
    bc1fl L0046A9AC
    addiu a0, a0, 0x1
    add.s $f0, $f2, $f1
    swc1 $f0, 0x0(v0)
    addiu a0, a0, 0x1
L0046A9AC:
    sltiu v0, a0, 0xB
    bnel v0, zero, L0046A97C
    sll v0, a0, 1
    addiu a1, a1, 0x1
    sltiu v0, a1, 0xB
    bnel v0, zero, L0046A964
    sll v0, a1, 1
    lw a0, 0x4C(s4)
    lw v0, 0x8(s0)
    sll v1, a0, 1
    addu v1, v1, a0
    andi v0, v0, 0x30
    sll v1, v1, 2
    addu v1, v1, sp
    beqz v0, L0046AA30
    lwc1 $f21, 0xA0(v1)
    daddu a0, zero, zero
L0046A9F0:
    sll v0, a0, 1
    addu v0, v0, a0
    sll v0, v0, 2
    addiu a0, a0, 0x1
    addu v1, v0, sp
    addiu v1, v1, 0xA0
    sltiu v0, a0, 0xB
    lwc1 $f0, 0x4(v1)
    bnez v0, L0046A9F0
    swc1 $f0, 0x0(v1)
    lw v1, 0x4C(s4)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    lwc1 $f21, 0xA4(v0)
L0046AA30:
    lw v0, 0x8(s0)
    andi v0, v0, 0xA0
    beqz v0, L0046AA44
    daddu v1, zero, zero
    daddiu v1, zero, 0x1
L0046AA44:
    andi s5, v1, 0xFF
    lui v0, 0x447A
    daddu v1, zero, zero
    mtc1 v0, $f1
L0046AA54:
    bnel s5, zero, L0046AA8C
    sll v0, v1, 1
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    addiu v0, v0, 0xA0
    lwc1 $f0, 0x0(v0)
    c.lt.s $f21, $f0
    bc1fl L0046AAB8
    addiu v1, v1, 0x1
    sub.s $f0, $f0, $f1
    b L0046AAB4
    swc1 $f0, 0x0(v0)
L0046AA8C:
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    addiu v0, v0, 0xA0
    lwc1 $f0, 0x0(v0)
    c.le.s $f21, $f0
    bc1t L0046AAB4
    nop
    add.s $f0, $f0, $f1
    swc1 $f0, 0x0(v0)
L0046AAB4:
    addiu v1, v1, 0x1
L0046AAB8:
    sltiu v0, v1, 0xB
    bnez v0, L0046AA54
    nop
    daddu s2, zero, zero
    sll v1, s2, 1
L0046AACC:
    addiu v0, zero, -0x1
    addu v1, v1, s2
    sll v1, v1, 2
    addu v1, v1, sp
    addiu s1, v1, 0xA0
    lb s0, 0x8(s1)
    beql s0, v0, L0046AD58
    addiu s2, s2, 0x1
    addiu v0, zero, 0xA
    beq s0, v0, L0046ACC8
    nop
    addiu v0, zero, 0x9
    beql s0, v0, L0046AD0C
    lw v0, 0x4C(s4)
    addiu v0, zero, 0x8
    beq s0, v0, L0046AC40
    nop
    addiu v0, zero, 0x7
    beq s0, v0, L0046ABB8
    nop
    addiu v0, zero, 0x6
    beq s0, v0, L0046AB30
    nop
    b L0046ACEC
    nop
L0046AB30:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0x2
    bnel v0, zero, L0046AB54
    daddu a0, s4, zero
    b L0046ABA8
    daddu v0, zero, zero
L0046AB54:
    jal func_0046DA20
    nop
    andi v0, v0, 0xFF
    bnel v0, zero, L0046AB88
    lui a1, 0x80
    lui a1, 0x80
    addiu a0, s4, 0x24C
    jal func_00218990
    addiu a1, a1, -0x3410
    beql v0, zero, L0046ABA8
    daddu v0, zero, zero
    b L0046ABA8
    daddiu v0, zero, 0x1
L0046AB88:
    addiu a0, s4, 0x24C
    jal func_00218990
    addiu a1, a1, -0x3400
    beqz v0, L0046ABA4
    nop
    b L0046ABA8
    daddiu v0, zero, 0x1
L0046ABA4:
    daddu v0, zero, zero
L0046ABA8:
    bnez v0, L0046AD08
    nop
    b L0046AD54
    nop
L0046ABB8:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0xA
    bnel v0, zero, L0046ABDC
    daddu a0, s4, zero
    b L0046AC30
    daddu v0, zero, zero
L0046ABDC:
    jal func_0046DA20
    nop
    andi v0, v0, 0xFF
    bnel v0, zero, L0046AC10
    lui a1, 0x80
    lui a1, 0x80
    addiu a0, s4, 0x24C
    jal func_00218990
    addiu a1, a1, -0x33B8
    beql v0, zero, L0046AC30
    daddu v0, zero, zero
    b L0046AC30
    daddiu v0, zero, 0x1
L0046AC10:
    addiu a0, s4, 0x24C
    jal func_00218990
    addiu a1, a1, -0x33A8
    beqz v0, L0046AC2C
    nop
    b L0046AC30
    daddiu v0, zero, 0x1
L0046AC2C:
    daddu v0, zero, zero
L0046AC30:
    bnez v0, L0046AD08
    nop
    b L0046AD54
    nop
L0046AC40:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    addiu a1, zero, 0x9
    bnel v0, zero, L0046AC64
    daddu a0, s4, zero
    b L0046ACB8
    daddu v0, zero, zero
L0046AC64:
    jal func_0046DA20
    nop
    andi v0, v0, 0xFF
    bnel v0, zero, L0046AC98
    lui a1, 0x80
    lui a1, 0x80
    addiu a0, s4, 0x24C
    jal func_00218990
    addiu a1, a1, -0x33E8
    beql v0, zero, L0046ACB8
    daddu v0, zero, zero
    b L0046ACB8
    daddiu v0, zero, 0x1
L0046AC98:
    addiu a0, s4, 0x24C
    jal func_00218990
    addiu a1, a1, -0x33D8
    beqz v0, L0046ACB4
    nop
    b L0046ACB8
    daddiu v0, zero, 0x1
L0046ACB4:
    daddu v0, zero, zero
L0046ACB8:
    bnez v0, L0046AD08
    nop
    b L0046AD54
    nop
L0046ACC8:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00367270
    daddu a1, zero, zero
    bnez v0, L0046AD08
    nop
    b L0046AD54
    nop
L0046ACEC:
    jal func_00364F90
    nop
    addiu a1, s0, 0x3
    jal func_00367270
    daddu a0, v0, zero
    beqz v0, L0046AD54
    nop
L0046AD08:
    lw v0, 0x4C(s4)
L0046AD0C:
    beq s2, v0, L0046AD54
    nop
    bnel s5, zero, L0046AD28
    lwc1 $f0, 0x0(s1)
    lwc1 $f0, 0x0(s1)
    b L0046AD2C
    sub.s $f1, $f21, $f0
L0046AD28:
    sub.s $f1, $f0, $f21
L0046AD2C:
    c.le.s $f20, $f1
    bc1fl L0046AD50
    mov.s $f20, $f1
    mtc1 zero, $f0
    nop
    c.lt.s $f20, $f0
    bc1f L0046AD54
    nop
    mov.s $f20, $f1
L0046AD50:
    daddu s3, s2, zero
L0046AD54:
    addiu s2, s2, 0x1
L0046AD58:
    sltiu v0, s2, 0xB
    bnel v0, zero, L0046AACC
    sll v1, s2, 1
    bltzl s3, L0046AD74
    lw a0, 0x4C(s4)
    sw s3, 0x4C(s4)
    lw a0, 0x4C(s4)
L0046AD74:
    addiu v0, zero, 0xA
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, sp
    lb v1, 0xA8(v1)
    beql v1, v0, L0046ADEC
    addiu v0, zero, 0x5
    addiu v0, zero, 0x9
    beql v1, v0, L0046ADE4
    addiu v0, zero, 0x4
    addiu v0, zero, 0x8
    beql v1, v0, L0046ADDC
    addiu v0, zero, 0x3
    addiu v0, zero, 0x7
    beql v1, v0, L0046ADD4
    addiu v0, zero, 0x2
    addiu v0, zero, 0x6
    beql v1, v0, L0046ADCC
    addiu v0, zero, 0x1
    b L0046ADF0
    sw zero, 0x58(s4)
L0046ADCC:
    b L0046ADF0
    sw v0, 0x58(s4)
L0046ADD4:
    b L0046ADF0
    sw v0, 0x58(s4)
L0046ADDC:
    b L0046ADF0
    sw v0, 0x58(s4)
L0046ADE4:
    b L0046ADF0
    sw v0, 0x58(s4)
L0046ADEC:
    sw v0, 0x58(s4)
L0046ADF0:
    sltiu at, v1, 0x6
    beql at, zero, L0046AE60
    addiu v0, zero, -0x1
    sll v0, v1, 2
    lui v1, 0x80
    addiu v1, v1, -0x3270
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    b L0046AE64
    sw zero, 0x54(s4)
    addiu v0, zero, 0x1
    b L0046AE64
    sw v0, 0x54(s4)
    addiu v0, zero, 0x2
    b L0046AE64
    sw v0, 0x54(s4)
    addiu v0, zero, 0x3
    b L0046AE64
    sw v0, 0x54(s4)
    addiu v0, zero, 0x4
    b L0046AE64
    sw v0, 0x54(s4)
    addiu v0, zero, 0x5
    b L0046AE64
    sw v0, 0x54(s4)
    addiu v0, zero, -0x1
L0046AE60:
    sw v0, 0x54(s4)
L0046AE64:
    jal func_00469D10
    daddu a0, s4, zero
    beqz v0, L0046AF2C
    nop
    jal func_0046A360
    daddu a0, s4, zero
    jal UiCapTime_PlayAreaEggAnim
    daddu a0, s4, zero
    jal UiCapTime_PlayAreaEntAnim
    daddu a0, s4, zero
    jal UiCapTime_PlayAreaLaboAnim
    daddu a0, s4, zero
    lui a1, 0x80
    addiu a0, sp, 0x80
    jal func_00681230
    addiu a1, a1, -0x3370
    lw v1, 0x58(s4)
    addiu v0, zero, 0x4
    bnel v1, v0, L0046AEF0
    lui a3, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x138
    addiu a1, s4, 0x24C
    addiu a2, sp, 0x80
    addiu a3, a3, -0x3318
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x138
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x138(sp)
    b L0046AF24
    daddu a0, s4, zero
L0046AEF0:
    addiu a0, sp, 0x130
    addiu a1, s4, 0x24C
    addiu a2, sp, 0x80
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x130(sp)
    daddu a0, s4, zero
L0046AF24:
    jal func_00469E50
    nop
L0046AF2C:
    ld ra, 0x70(sp)
L0046AF30:
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

