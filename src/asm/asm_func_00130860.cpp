/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00125320(void);
extern "C" void func_00125370(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
extern "C" void func_00129260(void);
extern "C" void SQCompiler_Statement(void);
extern "C" void func_0012A4A0(void);
extern "C" void func_0012AAD0(void);
extern "C" void func_0012D7C0(void);
extern "C" void func_0012D850(void);
extern "C" void func_0012D870(void);
extern "C" void func_0012D880(void);
extern "C" void func_0012DDA0(void);
extern "C" void func_0012E630(void);
extern "C" void func_0012F470(void);
extern "C" void func_00130030(void);
extern "C" void func_00131080(void);
extern "C" void func_00136C80(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_00130860(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_00137200
    lw a0, 0x4(a0)
    lw v0, 0x4(s0)
    addiu a0, s0, 0x10
    lw v0, 0x64(v0)
    jal func_0013C050
    addiu s2, v0, -0x1
    addiu a2, zero, 0x28
    beq v0, a2, L001308C4
    sw v0, 0x0(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L001308C4:
    jal func_00118E10
    addiu a0, sp, 0xB0
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0xB0
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    b L00130914
    lw v1, 0x0(s0)
L001308F8:
    jal func_00137050
    lw a0, 0x4(s0)
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00128410
    daddu a0, s0, zero
    lw v1, 0x0(s0)
L00130914:
    addiu v0, zero, 0x2C
    beq v1, v0, L001308F8
    nop
    addiu a2, zero, 0x29
    beql v1, a2, L00130940
    addiu a0, sp, 0xA0
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xA0
L00130940:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0xA0
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x4(s0)
    lw s6, 0x28(v0)
    addiu s3, v0, 0xAC
    lw s7, 0x34(v0)
    lw v1, 0xB0(v0)
    lw v0, 0xB4(v0)
    sltu at, v1, v0
    bnel at, zero, L001309A8
    lw v1, 0x4(s3)
    sll s1, v1, 1
    beql s1, zero, L0013098C
    addiu s1, zero, 0x4
L0013098C:
    lw a0, 0x0(s3)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s1, 2
    sw v0, 0x0(s3)
    sw s1, 0x8(s3)
    lw v1, 0x4(s3)
L001309A8:
    addiu v0, v1, 0x1
    sw v0, 0x4(s3)
    sll v1, v1, 2
    lw v0, 0x0(s3)
    addu v1, v0, v1
    beql v1, zero, L001309D0
    lw v0, 0x4(s0)
    lw v0, -0x74EC(gp)
    sw v0, 0x0(v1)
    lw v0, 0x4(s0)
L001309D0:
    lw v1, 0xBC(v0)
    addiu s3, v0, 0xB8
    lw v0, 0xC0(v0)
    sltu at, v1, v0
    bnel at, zero, L00130A10
    lw v1, 0x4(s3)
    sll s1, v1, 1
    beql s1, zero, L001309F4
    addiu s1, zero, 0x4
L001309F4:
    lw a0, 0x0(s3)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s1, 2
    sw v0, 0x0(s3)
    sw s1, 0x8(s3)
    lw v1, 0x4(s3)
L00130A10:
    addiu v0, v1, 0x1
    sw v0, 0x4(s3)
    sll v1, v1, 2
    lw v0, 0x0(s3)
    addu v1, v0, v1
    beql v1, zero, L00130A38
    lw a0, 0x4(s0)
    lw v0, -0x74E8(gp)
    sw v0, 0x0(v1)
    lw a0, 0x4(s0)
L00130A38:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1A
    addiu a1, sp, 0xC0
    sb v1, 0xC4(sp)
    sb v0, 0xC5(sp)
    sw zero, 0xC0(sp)
    sb zero, 0xC6(sp)
    jal func_00138220
    sb zero, 0xC7(sp)
    lw a0, 0x4(s0)
    lw v0, 0x64(a0)
    jal func_00137200
    addiu s3, v0, -0x1
    lw a0, 0x4(s0)
    daddu s5, v0, zero
    lw a1, 0x1C(s0)
    lbu a2, 0x58(s0)
    jal func_00138130
    daddu a3, zero, zero
    lw v0, 0x0(s0)
    addiu v1, zero, 0x127
    beql v0, v1, L00130EB0
    daddu a0, s0, zero
    addiu v1, zero, 0x125
    beql v0, v1, L00130EA0
    daddu a0, s0, zero
    addiu v1, zero, 0x7B
    beql v0, v1, L00130E60
    lw a0, 0x4(s0)
    addiu v1, zero, 0x133
    beql v0, v1, L00130E50
    daddu a0, s0, zero
    addiu v1, zero, 0x11D
    beql v0, v1, L00130E40
    daddu a0, s0, zero
    addiu v1, zero, 0x123
    beql v0, v1, L00130D98
    lw v0, 0x4(s0)
    addiu v1, zero, 0x113
    beql v0, v1, L00130CF0
    lw v0, 0x4(s0)
    addiu v1, zero, 0x124
    beql v0, v1, L00130BE8
    addiu v1, zero, 0x11E
    addiu v1, zero, 0x11E
    beq v0, v1, L00130BE4
    nop
    addiu v1, zero, 0x11B
    beql v0, v1, L00130BD4
    daddu a0, s0, zero
    addiu v1, zero, 0x10C
    beql v0, v1, L00130BC4
    daddu a0, s0, zero
    addiu v1, zero, 0x117
    beql v0, v1, L00130BB4
    daddu a0, s0, zero
    addiu v1, zero, 0x114
    beql v0, v1, L00130BA4
    daddu a0, s0, zero
    addiu v1, zero, 0x115
    beql v0, v1, L00130B94
    daddu a0, s0, zero
    addiu v1, zero, 0x112
    beql v0, v1, L00130B84
    daddu a0, s0, zero
    addiu v1, zero, 0x110
    beql v0, v1, L00130B74
    daddu a0, s0, zero
    addiu v1, zero, 0x3B
    beql v0, v1, L00130B64
    daddu a0, s0, zero
    b L00130EEC
    daddu a0, s0, zero
L00130B64:
    jal func_00126AE0
    nop
    b L00130F00
    lw a0, 0x4(s0)
L00130B74:
    jal func_00131080
    nop
    b L00130EFC
    nop
L00130B84:
    jal func_00130860
    nop
    b L00130EFC
    nop
L00130B94:
    jal func_00130030
    nop
    b L00130EFC
    nop
L00130BA4:
    jal func_0012F470
    nop
    b L00130EFC
    nop
L00130BB4:
    jal func_0012E630
    nop
    b L00130EFC
    nop
L00130BC4:
    jal func_0012DDA0
    nop
    b L00130EFC
    nop
L00130BD4:
    jal func_0012D880
    nop
    b L00130EFC
    nop
L00130BE4:
    addiu v1, zero, 0x11E
L00130BE8:
    bnel v0, v1, L00130BF8
    lw v0, 0x4(s0)
    b L00130C04
    addiu s4, zero, 0x13
L00130BF8:
    addiu v1, zero, 0x1
    addiu s4, zero, 0x31
    sb v1, 0x21(v0)
L00130C04:
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00125320
    daddu a0, s0, zero
    bnel v0, zero, L00130C94
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s0)
    addiu s1, v0, 0x1
    jal func_00128410
    daddu a0, s0, zero
    addiu v0, zero, 0x13
    bnel s4, v0, L00130C64
    lw v0, 0x4(s0)
    lw a0, 0x4(s0)
    lw a2, 0xC8(a0)
    blez a2, L00130C60
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00130C60:
    lw v0, 0x4(s0)
L00130C64:
    sw s1, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a1, s4, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00130EFC
    nop
L00130C94:
    bnel s4, v0, L00130CC4
    lw v0, 0x4(s0)
    lw a0, 0x4(s0)
    lw a2, 0xC8(a0)
    blez a2, L00130CC0
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00130CC0:
    lw v0, 0x4(s0)
L00130CC4:
    addiu v1, zero, -0x1
    daddu a1, s4, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_00126930
    daddu t1, zero, zero
    b L00130EFC
    nop
L00130CF0:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L00130D14
    lw v0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s0)
L00130D14:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L00130D54
    lw a0, 0x4(s0)
    lw v0, 0x4(s0)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s0)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00130D54:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    sw v0, 0xCC(sp)
    addiu a1, sp, 0xCC
    lw v0, 0x4(s0)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s0, zero
    b L00130EFC
    nop
L00130D98:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L00130DBC
    lw v0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s0)
L00130DBC:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L00130DFC
    lw a0, 0x4(s0)
    lw v0, 0x4(s0)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s0)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00130DFC:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    sw v0, 0xC8(sp)
    addiu a1, sp, 0xC8
    lw v0, 0x4(s0)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s0, zero
    b L00130EFC
    nop
L00130E40:
    jal func_0012AAD0
    nop
    b L00130EFC
    nop
L00130E50:
    jal func_0012A4A0
    nop
    b L00130EFC
    nop
L00130E60:
    jal func_00137200
    nop
    daddu s1, v0, zero
    jal func_00126AE0
    daddu a0, s0, zero
    jal SQCompiler_Statement
    daddu a0, s0, zero
    addiu a0, sp, 0x98
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s0)
    jal func_00137210
    daddu a1, s1, zero
    b L00130EFC
    nop
L00130EA0:
    jal func_00129260
    nop
    b L00130EFC
    nop
L00130EB0:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00130EFC
    nop
L00130EEC:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s0)
L00130EFC:
    lw a0, 0x4(s0)
L00130F00:
    jal func_00124960
    nop
    jal func_00137200
    lw a0, 0x4(s0)
    beql s5, v0, L00130F28
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137210
    daddu a1, s5, zero
    lw a0, 0x4(s0)
L00130F28:
    addiu v0, zero, 0x18
    addiu a1, sp, 0xB8
    lw v1, 0x64(a0)
    sb v0, 0xBC(sp)
    addiu v0, v1, -0x1
    sb zero, 0xBD(sp)
    subu v0, s2, v0
    sb zero, 0xBE(sp)
    addiu v0, v0, -0x1
    sb zero, 0xBF(sp)
    jal func_00138220
    sw v0, 0xB8(sp)
    lw a0, 0x4(s0)
    daddu a1, s3, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s3
    lw s1, 0x4(s0)
    lw v1, 0x34(s1)
    lw a0, 0x28(s1)
    subu s4, v1, s7
    blez s4, L00130FD4
    subu s3, a0, s6
    b L00130FCC
    nop
L00130F94:
    daddu a0, s1, zero
    lw v1, 0x30(s1)
    daddu a2, zero, zero
    lw v0, 0x34(s1)
    daddu t0, zero, zero
    sll a1, a1, 2
    daddu t1, zero, zero
    addu v1, v1, a1
    lw a1, -0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x34(s1)
    jal func_00136C80
    subu a3, s2, a1
    addiu s4, s4, -0x1
L00130FCC:
    bgtzl s4, L00130F94
    lw a1, 0x34(s1)
L00130FD4:
    blezl s3, L00131030
    lw a0, 0x4(s0)
    b L00131024
    lw s1, 0x4(s0)
L00130FE4:
    daddu a0, s1, zero
    lw v1, 0x24(s1)
    daddu a2, zero, zero
    lw v0, 0x28(s1)
    daddu t0, zero, zero
    sll a1, a1, 2
    daddu t1, zero, zero
    addu v1, v1, a1
    lw a1, -0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x28(s1)
    lw v0, 0x64(s1)
    addiu v0, v0, -0x1
    jal func_00136C80
    subu a3, v0, a1
    addiu s3, s3, -0x1
L00131024:
    bgtzl s3, L00130FE4
    lw a1, 0x28(s1)
    lw a0, 0x4(s0)
L00131030:
    lw v1, 0xB0(a0)
    addiu v1, v1, -0x1
    sw v1, 0xB0(a0)
    lw a0, 0x4(s0)
    lw v1, 0xBC(a0)
    addiu v1, v1, -0x1
    sw v1, 0xBC(a0)
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

