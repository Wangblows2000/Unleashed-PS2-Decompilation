/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_00124430(void);
extern "C" void func_00125320(void);
extern "C" void func_00125370(void);
extern "C" void func_00126490(void);
extern "C" void func_001264B0(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_001269F0(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00126B10(void);
extern "C" void func_00136AA0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137050(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_001349A0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    addiu a0, s2, 0x10
    jal func_0013C050
    sq s0, 0x0(sp)
    sw v0, 0x0(s2)
    lw v1, 0x68(s2)
    lw v0, 0x6C(s2)
    sltu at, v1, v0
    bnel at, zero, L00134A10
    lw v1, 0x68(s2)
    sll s0, v1, 1
    beql s0, zero, L001349F4
    addiu s0, zero, 0x4
L001349F4:
    lw a0, 0x64(s2)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x64(s2)
    sw s0, 0x6C(s2)
    lw v1, 0x68(s2)
L00134A10:
    addiu v0, v1, 0x1
    sw v0, 0x68(s2)
    sll v1, v1, 3
    lw v0, 0x64(s2)
    addu v1, v0, v1
    beql v1, zero, L00134A44
    lw v1, 0x68(s2)
    sb zero, 0x0(v1)
    addiu v0, zero, -0x1
    sb zero, 0x1(v1)
    sb zero, 0x2(v1)
    sw v0, 0x4(v1)
    lw v1, 0x68(s2)
L00134A44:
    addiu a1, zero, 0x1
    lw v0, 0x64(s2)
    daddu a0, s2, zero
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    sb a1, 0x0(v0)
    lw v1, 0x68(s2)
    lw v0, 0x64(s2)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_00126B10
    sb zero, 0x1(v0)
    daddu s0, v0, zero
L00134A80:
    lw v1, 0x0(s2)
L00134A84:
    addiu v0, zero, 0x28
    beql v1, v0, L00134D08
    addiu a0, s2, 0x64
    addiu v0, zero, 0x12F
    beql v1, v0, L00134C5C
    addiu a0, s2, 0x64
    addiu v0, zero, 0x130
    beq v1, v0, L00134C58
    nop
    addiu v0, zero, 0x5B
    beql v1, v0, L00134BCC
    lw v1, 0x18(s2)
    addiu v0, zero, 0x2E
    beql v1, v0, L00134AC8
    daddu a0, s2, zero
    b L00134DFC
    lw a1, 0x68(s2)
L00134AC8:
    jal func_00126AE0
    addiu s0, zero, -0x1
    lw v1, 0x0(s2)
    addiu v0, zero, 0x131
    bnel v1, v0, L00134B48
    lw a0, 0x4(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_001269F0
    daddu a0, s2, zero
    bnel v0, zero, L00134B0C
    lw a0, 0x4(s2)
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4A40
    lw a0, 0x4(s2)
L00134B0C:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    daddu a3, s3, zero
    addiu a1, zero, 0x21
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00134BB0
    addiu a0, s2, 0x64
L00134B48:
    jal func_00136F20
    daddu a1, s0, zero
    daddu s3, v0, zero
    addiu a0, sp, 0x88
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s2)
    jal func_00136AA0
    addiu a1, sp, 0x88
    lw a0, 0x4(s2)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_001269F0
    daddu a0, s2, zero
    beqz v0, L00134BAC
    nop
    daddu a0, s2, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
L00134BAC:
    addiu a0, s2, 0x64
L00134BB0:
    jal func_00126490
    addiu s3, zero, -0x2
    sw s3, 0x4(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    b L00134A80
    sb zero, 0x2(v0)
L00134BCC:
    addiu v0, zero, 0xA
    bnel v1, v0, L00134BEC
    daddu a0, s2, zero
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4A90
    daddu a0, s2, zero
L00134BEC:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x80
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu a0, sp, 0x78
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    daddu a0, s2, zero
    jal func_001269F0
    addiu s0, zero, -0x1
    beql v0, zero, L00134C3C
    addiu a0, s2, 0x64
    daddu a0, s2, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
    addiu a0, s2, 0x64
L00134C3C:
    jal func_00126490
    addiu s3, zero, -0x2
    sw s3, 0x4(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    b L00134A80
    sb zero, 0x2(v0)
L00134C58:
    addiu a0, s2, 0x64
L00134C5C:
    jal func_00126490
    nop
    lw v1, 0x4(v0)
    addiu v0, zero, -0x1
    beq v1, v0, L00134DF8
    nop
    jal func_00125320
    daddu a0, s2, zero
    bnez v0, L00134DF8
    nop
    lw s3, 0x0(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    bgezl s0, L00134CBC
    lw a0, 0x4(s2)
    addiu v0, zero, 0x130
    bnel s3, v0, L00134CA8
    addiu a2, zero, 0x1
    addiu a2, zero, -0x1
L00134CA8:
    daddu a0, s2, zero
    jal func_001264B0
    addiu a1, zero, 0x26
    b L00134DF8
    nop
L00134CBC:
    jal func_00137050
    nop
    daddu s4, v0, zero
    addiu v0, zero, 0x130
    bnel s3, v0, L00134CD8
    addiu s0, zero, 0x1
    addiu s0, zero, -0x1
L00134CD8:
    lw a0, 0x4(s2)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    daddu a3, s4, zero
    daddu t1, s0, zero
    addiu a1, zero, 0x27
    jal func_00126930
    daddu t0, zero, zero
    b L00134DF8
    nop
L00134D08:
    jal func_00126490
    nop
    lw v0, 0x4(v0)
    addiu a1, zero, -0x1
    beql v0, a1, L00134DAC
    lw a0, 0x4(s2)
    bgezl s0, L00134D80
    lw a0, 0x4(s2)
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    jal func_00137050
    daddu s5, v0, zero
    lw a0, 0x4(s2)
    daddu s4, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu a2, s3, zero
    daddu a3, s5, zero
    daddu t0, s4, zero
    daddu t1, v0, zero
    jal func_00126930
    addiu a1, zero, 0x7
    b L00134DD4
    addiu a0, s2, 0x64
L00134D80:
    jal func_00136F20
    nop
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00134DD0
    nop
L00134DAC:
    jal func_00136F20
    nop
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00134DD0:
    addiu a0, s2, 0x64
L00134DD4:
    jal func_00126490
    addiu s3, zero, -0x1
    sw s3, 0x4(v0)
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00124430
    daddu a0, s2, zero
    b L00134A84
    lw v1, 0x0(s2)
L00134DF8:
    lw a1, 0x68(s2)
L00134DFC:
    addiu v0, zero, -0x2
    lw v1, 0x68(s2)
    lw a0, 0x64(s2)
    addiu a1, a1, -0x1
    sll a1, a1, 3
    addiu v1, v1, -0x1
    addu a0, a0, a1
    lw a0, 0x4(a0)
    bne a0, v0, L00134E88
    sw v1, 0x68(s2)
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu a1, zero, 0x24
    addiu v1, zero, 0x130
    sb a1, 0x94(sp)
    sb v0, 0x95(sp)
    sw s0, 0x90(sp)
    bne s1, v1, L00134E70
    sb s3, 0x96(sp)
    b L00134E74
    addiu v0, zero, -0x1
L00134E70:
    addiu v0, zero, 0x1
L00134E74:
    sb v0, 0x97(sp)
    jal func_00138220
    addiu a1, sp, 0x90
    b L00134EDC
    ld ra, 0x60(sp)
L00134E88:
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu a1, zero, 0x25
    addiu v1, zero, 0x130
    sb a1, 0x9C(sp)
    sb v0, 0x9D(sp)
    sw s0, 0x98(sp)
    bne s1, v1, L00134EC8
    sb zero, 0x9E(sp)
    b L00134ECC
    addiu v0, zero, -0x1
L00134EC8:
    addiu v0, zero, 0x1
L00134ECC:
    sb v0, 0x9F(sp)
    jal func_00138220
    addiu a1, sp, 0x98
    ld ra, 0x60(sp)
L00134EDC:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

