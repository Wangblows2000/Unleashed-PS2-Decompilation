/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011A890(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00125320(void);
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
extern "C" void func_00130860(void);
extern "C" void func_00131080(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_001377F0(void);
extern "C" void func_00138000(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_001387D0(void);
extern "C" void func_00139110(void);
extern "C" void func_001391D0(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_00128840(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x150(a0)
    daddu s0, a1, zero
    lw a0, 0x4(a0)
    jal func_00139110
    lw a1, 0x80(v0)
    lwc1 $f1, 0x8C(v0)
    lw a1, 0x88(v0)
    lwc1 $f0, 0x4(s0)
    daddu s3, v0, zero
    lui v1, 0x800
    swc1 $f0, 0x8C(v0)
    lw a0, 0x0(s0)
    sw a0, 0x88(v0)
    and v0, a0, v1
    beqz v0, L001288B0
    swc1 $f1, 0xDC(sp)
    lw v1, 0x8C(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001288B0:
    lui v0, 0x800
    and v0, a1, v0
    beql v0, zero, L001288E8
    lw a1, 0x4(s4)
    lw a0, 0xDC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001288E4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001288E4:
    lw a1, 0x4(s4)
L001288E8:
    lui a2, 0x7B
    addiu a0, sp, 0xC0
    addiu a2, a2, -0x48B8
    jal func_001386C0
    addiu a3, zero, -0x1
    daddu a0, s3, zero
    jal func_00138000
    addiu a1, sp, 0xC0
    lwc1 $f1, 0x94(s3)
    lw a0, 0x90(s3)
    lwc1 $f0, 0xC(s4)
    lui v0, 0x800
    swc1 $f1, 0xD8(sp)
    swc1 $f0, 0x94(s3)
    lw v1, 0x8(s4)
    and v0, v1, v0
    beqz v0, L00128940
    sw v1, 0x90(s3)
    lw v1, 0x94(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00128940:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00128AA0
    lw v1, 0x0(s4)
    lw a0, 0xD8(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00128A9C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00128A9C
    nop
L0012897C:
    bnel v1, v0, L001289B8
    addiu v0, zero, 0x102
    addiu v0, zero, 0x1
    addiu a0, s4, 0x10
    jal func_0013C050
    sb v0, 0x20(s3)
    addiu v1, zero, 0x29
    beq v0, v1, L00128AAC
    sw v0, 0x0(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x48C8
    b L00128AB0
    lw v0, 0x0(s4)
L001289B8:
    beql v1, v0, L001289FC
    addiu a0, sp, 0x98
    addiu v0, zero, 0x136
    beq v1, v0, L001289F8
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L001289F8:
    addiu a0, sp, 0x98
L001289FC:
    jal func_00118E10
    nop
    lw a1, 0x4(s4)
    addiu a0, sp, 0x90
    lw a2, 0x28(s4)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0x98
    jal func_0011A890
    addiu a1, sp, 0x90
    jal func_00126AE0
    daddu a0, s4, zero
    lw v1, 0x98(sp)
    addiu a0, sp, 0x98
    lw v0, 0x9C(sp)
    addiu a1, zero, -0x1
    sw v1, 0xB8(sp)
    jal func_001162C0
    sw v0, 0xBC(sp)
    lw v1, 0xB8(sp)
    daddu a0, s3, zero
    lw v0, 0xBC(sp)
    addiu a1, sp, 0xC8
    sw v1, 0xC8(sp)
    jal func_00138000
    sw v0, 0xCC(sp)
    lw v1, 0x0(s4)
    addiu v0, zero, 0x2C
    bnel v1, v0, L00128A84
    addiu v0, zero, 0x29
    jal func_0013C050
    addiu a0, s4, 0x10
    b L00128A9C
    sw v0, 0x0(s4)
L00128A84:
    beq v1, v0, L00128A9C
    nop
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x48E0
L00128A9C:
    lw v1, 0x0(s4)
L00128AA0:
    addiu v0, zero, 0x29
    bnel v1, v0, L0012897C
    addiu v0, zero, 0x138
L00128AAC:
    lw v0, 0x0(s4)
L00128AB0:
    addiu a2, zero, 0x29
    beql v0, a2, L00128AD0
    addiu a0, sp, 0x88
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x88
L00128AD0:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x88
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x0(s4)
    addiu v0, zero, 0x3A
    bnel v1, v0, L00128C48
    lw s1, 0x4(s4)
    jal func_0013C050
    addiu a0, s4, 0x10
    addiu a2, zero, 0x28
    beq v0, a2, L00128B20
    sw v0, 0x0(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L00128B20:
    jal func_00118E10
    addiu a0, sp, 0x80
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x80
    jal func_001162C0
    addiu a1, zero, -0x1
    b L00128C2C
    lw v1, 0x0(s4)
L00128B44:
    beql v1, v0, L00128B88
    addiu a0, sp, 0x78
    addiu v0, zero, 0x136
    beq v1, v0, L00128B84
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L00128B84:
    addiu a0, sp, 0x78
L00128B88:
    jal func_00118E10
    nop
    lw a1, 0x4(s4)
    addiu a0, sp, 0x70
    lw a2, 0x28(s4)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0x78
    jal func_0011A890
    addiu a1, sp, 0x70
    jal func_00126AE0
    daddu a0, s4, zero
    lw v1, 0x78(sp)
    addiu a0, sp, 0x78
    lw v0, 0x7C(sp)
    addiu a1, zero, -0x1
    sw v1, 0xB0(sp)
    jal func_001162C0
    sw v0, 0xB4(sp)
    lw v1, 0xB0(sp)
    daddu a0, s3, zero
    lw v0, 0xB4(sp)
    addiu a1, sp, 0xC8
    sw v1, 0xC8(sp)
    jal func_001377F0
    sw v0, 0xCC(sp)
    lw v1, 0x0(s4)
    addiu v0, zero, 0x2C
    bnel v1, v0, L00128C10
    addiu v0, zero, 0x29
    jal func_0013C050
    addiu a0, s4, 0x10
    b L00128C28
    sw v0, 0x0(s4)
L00128C10:
    beq v1, v0, L00128C28
    nop
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4900
L00128C28:
    lw v1, 0x0(s4)
L00128C2C:
    addiu v0, zero, 0x29
    bnel v1, v0, L00128B44
    addiu v0, zero, 0x102
    jal func_0013C050
    addiu a0, s4, 0x10
    sw v0, 0x0(s4)
    lw s1, 0x4(s4)
L00128C48:
    daddu a0, s3, zero
    sw s3, 0x4(s4)
    lw a1, 0x1C(s4)
    lbu a2, 0x58(s4)
    jal func_00138130
    daddu a3, zero, zero
    lw v1, 0x0(s4)
    addiu v0, zero, 0x127
    beql v1, v0, L00129084
    daddu a0, s4, zero
    addiu v0, zero, 0x125
    beql v1, v0, L00129074
    daddu a0, s4, zero
    addiu v0, zero, 0x7B
    beql v1, v0, L00129034
    lw a0, 0x4(s4)
    addiu v0, zero, 0x133
    beql v1, v0, L00129024
    daddu a0, s4, zero
    addiu v0, zero, 0x11D
    beql v1, v0, L00129014
    daddu a0, s4, zero
    addiu v0, zero, 0x123
    beql v1, v0, L00128F6C
    lw v0, 0x4(s4)
    addiu v0, zero, 0x113
    beql v1, v0, L00128EC4
    lw v0, 0x4(s4)
    addiu v0, zero, 0x124
    beql v1, v0, L00128DBC
    addiu v0, zero, 0x11E
    addiu v0, zero, 0x11E
    beq v1, v0, L00128DB8
    nop
    addiu v0, zero, 0x11B
    beql v1, v0, L00128DA8
    daddu a0, s4, zero
    addiu v0, zero, 0x10C
    beql v1, v0, L00128D98
    daddu a0, s4, zero
    addiu v0, zero, 0x117
    beql v1, v0, L00128D88
    daddu a0, s4, zero
    addiu v0, zero, 0x114
    beql v1, v0, L00128D78
    daddu a0, s4, zero
    addiu v0, zero, 0x115
    beql v1, v0, L00128D68
    daddu a0, s4, zero
    addiu v0, zero, 0x112
    beql v1, v0, L00128D58
    daddu a0, s4, zero
    addiu v0, zero, 0x110
    beql v1, v0, L00128D48
    daddu a0, s4, zero
    addiu v0, zero, 0x3B
    beql v1, v0, L00128D38
    daddu a0, s4, zero
    b L001290C0
    daddu a0, s4, zero
L00128D38:
    jal func_00126AE0
    nop
    b L001290D4
    lw a0, 0x4(s4)
L00128D48:
    jal func_00131080
    nop
    b L001290D0
    nop
L00128D58:
    jal func_00130860
    nop
    b L001290D0
    nop
L00128D68:
    jal func_00130030
    nop
    b L001290D0
    nop
L00128D78:
    jal func_0012F470
    nop
    b L001290D0
    nop
L00128D88:
    jal func_0012E630
    nop
    b L001290D0
    nop
L00128D98:
    jal func_0012DDA0
    nop
    b L001290D0
    nop
L00128DA8:
    jal func_0012D880
    nop
    b L001290D0
    nop
L00128DB8:
    addiu v0, zero, 0x11E
L00128DBC:
    bnel v1, v0, L00128DCC
    lw v0, 0x4(s4)
    b L00128DD8
    addiu s2, zero, 0x13
L00128DCC:
    addiu v1, zero, 0x1
    addiu s2, zero, 0x31
    sb v1, 0x21(v0)
L00128DD8:
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00125320
    daddu a0, s4, zero
    bnel v0, zero, L00128E68
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s4)
    addiu s0, v0, 0x1
    jal func_00128410
    daddu a0, s4, zero
    addiu v0, zero, 0x13
    bnel s2, v0, L00128E38
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw a2, 0xC8(a0)
    blez a2, L00128E34
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00128E34:
    lw v0, 0x4(s4)
L00128E38:
    sw s0, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a1, s2, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001290D0
    nop
L00128E68:
    bnel s2, v0, L00128E98
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw a2, 0xC8(a0)
    blez a2, L00128E94
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00128E94:
    lw v0, 0x4(s4)
L00128E98:
    addiu v1, zero, -0x1
    daddu a1, s2, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s4)
    jal func_00126930
    daddu t1, zero, zero
    b L001290D0
    nop
L00128EC4:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L00128EE8
    lw v0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s4)
L00128EE8:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L00128F28
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s4)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00128F28:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    sw v0, 0xD4(sp)
    addiu a1, sp, 0xD4
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s4, zero
    b L001290D0
    nop
L00128F6C:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L00128F90
    lw v0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s4)
L00128F90:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L00128FD0
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s4)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00128FD0:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    sw v0, 0xD0(sp)
    addiu a1, sp, 0xD0
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s4, zero
    b L001290D0
    nop
L00129014:
    jal func_0012AAD0
    nop
    b L001290D0
    nop
L00129024:
    jal func_0012A4A0
    nop
    b L001290D0
    nop
L00129034:
    jal func_00137200
    nop
    daddu s0, v0, zero
    jal func_00126AE0
    daddu a0, s4, zero
    jal SQCompiler_Statement
    daddu a0, s4, zero
    addiu a0, sp, 0x68
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s0, zero
    b L001290D0
    nop
L00129074:
    jal func_00129260
    nop
    b L001290D0
    nop
L00129084:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s4, zero
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001290D0
    nop
L001290C0:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s4)
L001290D0:
    lw a0, 0x4(s4)
L001290D4:
    jal func_00124960
    nop
    lw v1, 0x18(s4)
    addiu v0, zero, 0xA
    bnel v1, v0, L001290F0
    lw a1, 0x1C(s4)
    lw a1, 0x20(s4)
L001290F0:
    lbu a2, 0x58(s4)
    daddu a0, s3, zero
    jal func_00138130
    addiu a3, zero, 0x1
    addiu v0, zero, 0x13
    daddu a0, s3, zero
    sb v0, 0xA4(sp)
    addiu a1, sp, 0xA0
    addiu v0, zero, 0xFF
    sw zero, 0xA0(sp)
    sb v0, 0xA5(sp)
    sb zero, 0xA6(sp)
    jal func_00138220
    sb zero, 0xA7(sp)
    daddu a0, s3, zero
    jal func_00137210
    daddu a1, zero, zero
    jal func_001387D0
    daddu a0, s3, zero
    lui v1, 0x800
    sw s1, 0x4(s4)
    ori a0, v1, 0x2000
    sw v0, 0xAC(sp)
    and v1, a0, v1
    beqz v1, L00129164
    sw a0, 0xA8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00129164:
    lw v0, 0x4(s4)
    lw v1, 0x40(v0)
    addiu s0, v0, 0x3C
    lw v0, 0x44(v0)
    sltu at, v1, v0
    bnel at, zero, L001291A8
    lw v1, 0x4(s0)
    sll s1, v1, 1
    beql s1, zero, L0012918C
    addiu s1, zero, 0x4
L0012918C:
    lw a0, 0x0(s0)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s1, 3
    sw v0, 0x0(s0)
    sw s1, 0x8(s0)
    lw v1, 0x4(s0)
L001291A8:
    addiu v0, v1, 0x1
    sw v0, 0x4(s0)
    sll v1, v1, 3
    lw v0, 0x0(s0)
    addu a0, v0, v1
    beql a0, zero, L001291FC
    lw v1, 0xA8(sp)
    lw v1, 0xA8(sp)
    lwc1 $f0, 0xAC(sp)
    lui v0, 0x800
    sw v1, 0x0(a0)
    swc1 $f0, 0x4(a0)
    lw v1, 0x0(a0)
    and v0, v1, v0
    beqz v0, L001291F8
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001291F8:
    lw v1, 0xA8(sp)
L001291FC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00129234
    lw a0, 0x4(s4)
    lw a0, 0xAC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00129230
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00129230:
    lw a0, 0x4(s4)
L00129234:
    jal func_001391D0
    nop
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

