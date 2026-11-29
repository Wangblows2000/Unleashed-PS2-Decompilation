/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118DB0(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011A890(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_0012B0E0(void);
extern "C" void func_0012B1A0(void);
extern "C" void func_0012D7A0(void);
extern "C" void func_00136AA0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137050(void);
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
#pragma schedule off
extern "C" asm void func_0012AAD0(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    jal func_0013C050
    addiu a0, s1, 0x10
    addiu v1, zero, 0x102
    beq v0, v1, L0012AB38
    sw v0, 0x0(s1)
    addiu v1, zero, 0x136
    beql v0, v1, L0012AB3C
    addiu a0, sp, 0xB0
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s1, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s1, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L0012AB38:
    addiu a0, sp, 0xB0
L0012AB3C:
    jal func_00118E10
    nop
    lw a1, 0x4(s1)
    addiu a0, sp, 0xA8
    lw a2, 0x28(s1)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_0011A890
    addiu a1, sp, 0xA8
    jal func_00126AE0
    daddu a0, s1, zero
    lw v1, 0xB0(sp)
    addiu a0, sp, 0xB0
    lw v0, 0xB4(sp)
    addiu a1, zero, -0x1
    sw v1, 0xF0(sp)
    jal func_001162C0
    sw v0, 0xF4(sp)
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xF8(sp)
    sw v0, 0xFC(sp)
    lw a0, 0x4(s1)
    jal func_00136F20
    daddu a1, zero, zero
    lw a0, 0x4(s1)
    jal func_00136AA0
    addiu a1, sp, 0xF8
    lw a0, 0x4(s1)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, zero, 0x1
    addiu a1, sp, 0xE0
    sb v1, 0xE4(sp)
    sb v0, 0xE5(sp)
    sw s0, 0xE0(sp)
    sb zero, 0xE6(sp)
    jal func_00138220
    sb zero, 0xE7(sp)
    lw v1, 0x0(s1)
    addiu v0, zero, 0x12B
    bnel v1, v0, L0012AD8C
    lw v1, 0x0(s1)
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s1)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, zero, 0xE
    addiu a1, sp, 0xC8
    sb v1, 0xCC(sp)
    sb v0, 0xCD(sp)
    sw s0, 0xC8(sp)
    sb s2, 0xCE(sp)
    jal func_00138220
    sb zero, 0xCF(sp)
    b L0012AD88
    nop
L0012AC44:
    jal func_0013C050
    addiu a0, s1, 0x10
    addiu v1, zero, 0x102
    beq v0, v1, L0012AC90
    sw v0, 0x0(s1)
    addiu v1, zero, 0x136
    beql v0, v1, L0012AC94
    addiu a0, sp, 0xA0
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s1, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s1, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L0012AC90:
    addiu a0, sp, 0xA0
L0012AC94:
    jal func_00118E10
    nop
    lw a1, 0x4(s1)
    addiu a0, sp, 0x98
    lw a2, 0x28(s1)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xA0
    jal func_0011A890
    addiu a1, sp, 0x98
    jal func_00126AE0
    daddu a0, s1, zero
    lw v1, 0xA0(sp)
    addiu a0, sp, 0xA0
    lw v0, 0xA4(sp)
    addiu a1, zero, -0x1
    sw v1, 0xE8(sp)
    jal func_001162C0
    sw v0, 0xEC(sp)
    lw v1, 0xE8(sp)
    lw v0, 0xEC(sp)
    sw v1, 0xF8(sp)
    sw v0, 0xFC(sp)
    lw a0, 0x4(s1)
    jal func_00136AA0
    addiu a1, sp, 0xF8
    lw a0, 0x4(s1)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, zero, 0x1
    addiu a1, sp, 0xD8
    sb v1, 0xDC(sp)
    sb v0, 0xDD(sp)
    sw s0, 0xD8(sp)
    sb zero, 0xDE(sp)
    jal func_00138220
    sb zero, 0xDF(sp)
    lw v1, 0x0(s1)
    addiu v0, zero, 0x12B
    bne v1, v0, L0012AD88
    nop
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s1)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, zero, 0xE
    addiu a1, sp, 0xC0
    sb v1, 0xC4(sp)
    sb v0, 0xC5(sp)
    sw s0, 0xC0(sp)
    sb s2, 0xC6(sp)
    jal func_00138220
    sb zero, 0xC7(sp)
L0012AD88:
    lw v1, 0x0(s1)
L0012AD8C:
    addiu v0, zero, 0x12B
    beq v1, v0, L0012AC44
    nop
    addiu a2, zero, 0x28
    beql v1, a2, L0012ADB8
    addiu a0, sp, 0x90
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x90
L0012ADB8:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s1, zero
    addiu a0, sp, 0x90
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x150(s1)
    lw a1, 0x80(v0)
    jal func_00139110
    lw a0, 0x4(s1)
    daddu s0, v0, zero
    addiu a1, sp, 0xF8
    jal func_0011A890
    addiu a0, s0, 0x88
    lw a1, 0x4(s1)
    lui a2, 0x7B
    addiu a0, sp, 0x80
    addiu a2, a2, -0x48B8
    jal func_001386C0
    addiu a3, zero, -0x1
    daddu a0, s0, zero
    jal func_00138000
    addiu a1, sp, 0x80
    addiu a0, s0, 0x90
    jal func_00118C60
    addiu a1, s1, 0x8
    b L0012AECC
    lw v1, 0x0(s1)
L0012AE2C:
    bnel v1, v0, L0012AE6C
    addiu a0, sp, 0x78
    addiu v0, zero, 0x1
    daddu a0, s1, zero
    jal func_00126AE0
    sb v0, 0x20(s0)
    lw v1, 0x0(s1)
    addiu v0, zero, 0x29
    beql v1, v0, L0012AEDC
    addiu a0, sp, 0x70
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x48C8
    b L0012AED8
    nop
L0012AE6C:
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x88
    jal func_0012D7A0
    addiu a1, sp, 0x78
    daddu a0, s0, zero
    jal func_00138000
    addiu a1, sp, 0x88
    lw v1, 0x0(s1)
    addiu v0, zero, 0x2C
    bnel v1, v0, L0012AEB0
    addiu v0, zero, 0x29
    jal func_00126AE0
    daddu a0, s1, zero
    b L0012AEC8
    nop
L0012AEB0:
    beq v1, v0, L0012AEC8
    nop
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x48E0
L0012AEC8:
    lw v1, 0x0(s1)
L0012AECC:
    addiu v0, zero, 0x29
    bnel v1, v0, L0012AE2C
    addiu v0, zero, 0x138
L0012AED8:
    addiu a0, sp, 0x70
L0012AEDC:
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x29
    lw v1, 0x0(s1)
    addiu v0, zero, 0x3A
    bnel v1, v0, L0012AF90
    lw s2, 0x4(s1)
    jal func_00126AE0
    daddu a0, s1, zero
    addiu a0, sp, 0x68
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x28
    b L0012AF78
    lw v1, 0x0(s1)
L0012AF18:
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x88
    jal func_0012D7A0
    addiu a1, sp, 0x60
    daddu a0, s0, zero
    jal func_001377F0
    addiu a1, sp, 0x88
    lw v1, 0x0(s1)
    addiu v0, zero, 0x2C
    bnel v1, v0, L0012AF5C
    addiu v0, zero, 0x29
    jal func_00126AE0
    daddu a0, s1, zero
    b L0012AF74
    nop
L0012AF5C:
    beq v1, v0, L0012AF74
    nop
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4900
L0012AF74:
    lw v1, 0x0(s1)
L0012AF78:
    addiu v0, zero, 0x29
    bnel v1, v0, L0012AF18
    addiu a0, sp, 0x60
    jal func_00126AE0
    daddu a0, s1, zero
    lw s2, 0x4(s1)
L0012AF90:
    daddu a0, s1, zero
    jal func_0012B1A0
    sw s0, 0x4(s1)
    lw v1, 0x18(s1)
    addiu v0, zero, 0xA
    bnel v1, v0, L0012AFB0
    lw a1, 0x1C(s1)
    lw a1, 0x20(s1)
L0012AFB0:
    lbu a2, 0x58(s1)
    daddu a0, s0, zero
    jal func_00138130
    addiu a3, zero, 0x1
    daddu a0, s0, zero
    addiu a1, zero, 0x13
    addiu a2, zero, -0x1
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00137210
    daddu a1, zero, zero
    jal func_001387D0
    daddu a0, s0, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x58
    jal func_00118DB0
    sw s2, 0x4(s1)
    lw v0, 0x4(s1)
    addiu a1, sp, 0x58
    jal func_0012B0E0
    addiu a0, v0, 0x3C
    addiu a0, sp, 0x58
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_001391D0
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    lw s0, 0x40(a0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, s0, -0x1
    addiu a2, zero, 0x30
    addiu a1, sp, 0xD0
    sb a2, 0xD4(sp)
    sb v0, 0xD5(sp)
    sw v1, 0xD0(sp)
    sb zero, 0xD6(sp)
    jal func_00138220
    sb zero, 0xD7(sp)
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s1)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s1)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, zero, 0xB
    addiu a1, sp, 0xB8
    sb v1, 0xBC(sp)
    sb v0, 0xBD(sp)
    sw s0, 0xB8(sp)
    sb s2, 0xBE(sp)
    jal func_00138220
    sb s3, 0xBF(sp)
    jal func_00137050
    lw a0, 0x4(s1)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

