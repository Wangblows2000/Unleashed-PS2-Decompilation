/* ASM FALLBACK: 1 C attempt did not reproduce the original */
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
#pragma schedule off
extern "C" asm void func_00134F00(void) {
    addiu sp, sp, -0x90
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
    jal func_00126B10
    daddu a0, s2, zero
    daddu s0, v0, zero
L00134F40:
    lw v1, 0x0(s2)
L00134F44:
    addiu v0, zero, 0x28
    beql v1, v0, L001351C8
    addiu a0, s2, 0x64
    addiu v0, zero, 0x12F
    beql v1, v0, L0013511C
    addiu a0, s2, 0x64
    addiu v0, zero, 0x130
    beq v1, v0, L00135118
    nop
    addiu v0, zero, 0x5B
    beql v1, v0, L0013508C
    lw v1, 0x18(s2)
    addiu v0, zero, 0x2E
    beql v1, v0, L00134F88
    daddu a0, s2, zero
    b L001352BC
    lw a0, 0x4(s2)
L00134F88:
    jal func_00126AE0
    addiu s0, zero, -0x1
    lw v1, 0x0(s2)
    addiu v0, zero, 0x131
    bnel v1, v0, L00135008
    lw a0, 0x4(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_001269F0
    daddu a0, s2, zero
    bnel v0, zero, L00134FCC
    lw a0, 0x4(s2)
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4A40
    lw a0, 0x4(s2)
L00134FCC:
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
    b L00135070
    addiu a0, s2, 0x64
L00135008:
    jal func_00136F20
    daddu a1, s0, zero
    daddu s3, v0, zero
    addiu a0, sp, 0x80
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s2)
    jal func_00136AA0
    addiu a1, sp, 0x80
    lw a0, 0x4(s2)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_001269F0
    daddu a0, s2, zero
    beqz v0, L0013506C
    nop
    daddu a0, s2, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
L0013506C:
    addiu a0, s2, 0x64
L00135070:
    jal func_00126490
    addiu s3, zero, -0x2
    sw s3, 0x4(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    b L00134F40
    sb zero, 0x2(v0)
L0013508C:
    addiu v0, zero, 0xA
    bnel v1, v0, L001350AC
    daddu a0, s2, zero
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4A90
    daddu a0, s2, zero
L001350AC:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x78
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu a0, sp, 0x70
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    daddu a0, s2, zero
    jal func_001269F0
    addiu s0, zero, -0x1
    beql v0, zero, L001350FC
    addiu a0, s2, 0x64
    daddu a0, s2, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
    addiu a0, s2, 0x64
L001350FC:
    jal func_00126490
    addiu s3, zero, -0x2
    sw s3, 0x4(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    b L00134F40
    sb zero, 0x2(v0)
L00135118:
    addiu a0, s2, 0x64
L0013511C:
    jal func_00126490
    nop
    lw v1, 0x4(v0)
    addiu v0, zero, -0x1
    beq v1, v0, L001352B8
    nop
    jal func_00125320
    daddu a0, s2, zero
    bnez v0, L001352B8
    nop
    lw s3, 0x0(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    bgezl s0, L0013517C
    lw a0, 0x4(s2)
    addiu v0, zero, 0x130
    bnel s3, v0, L00135168
    addiu a2, zero, 0x1
    addiu a2, zero, -0x1
L00135168:
    daddu a0, s2, zero
    jal func_001264B0
    addiu a1, zero, 0x26
    b L001352B8
    nop
L0013517C:
    jal func_00137050
    nop
    daddu s4, v0, zero
    addiu v0, zero, 0x130
    bnel s3, v0, L00135198
    addiu s0, zero, 0x1
    addiu s0, zero, -0x1
L00135198:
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
    b L001352B8
    nop
L001351C8:
    jal func_00126490
    nop
    lw v0, 0x4(v0)
    addiu a1, zero, -0x1
    beql v0, a1, L0013526C
    lw a0, 0x4(s2)
    bgezl s0, L00135240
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
    b L00135294
    addiu a0, s2, 0x64
L00135240:
    jal func_00136F20
    nop
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00135290
    nop
L0013526C:
    jal func_00136F20
    nop
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00135290:
    addiu a0, s2, 0x64
L00135294:
    jal func_00126490
    addiu s3, zero, -0x1
    sw s3, 0x4(v0)
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00124430
    daddu a0, s2, zero
    b L00134F44
    lw v1, 0x0(s2)
L001352B8:
    lw a0, 0x4(s2)
L001352BC:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu a1, sp, 0x88
    sb v0, 0x8D(sp)
    sb s1, 0x8C(sp)
    sw s0, 0x88(sp)
    sb zero, 0x8E(sp)
    jal func_00138220
    sb zero, 0x8F(sp)
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

