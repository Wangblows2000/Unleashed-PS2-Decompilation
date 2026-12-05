/* ASM FALLBACK: 4 C attempts did not reproduce the original (callee-saved register count differs) */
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
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_00123FC0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00126B10
    sq s0, 0x0(sp)
    daddu s0, v0, zero
L00123FE8:
    lw a0, 0x0(s1)
L00123FEC:
    addiu v1, zero, 0x28
    beql a0, v1, L00124270
    addiu a0, s1, 0x64
    addiu v1, zero, 0x12F
    beql a0, v1, L001241C4
    addiu a0, s1, 0x64
    addiu v1, zero, 0x130
    beq a0, v1, L001241C0
    nop
    addiu v1, zero, 0x5B
    beql a0, v1, L00124134
    lw v1, 0x18(s1)
    addiu v1, zero, 0x2E
    beql a0, v1, L00124030
    daddu a0, s1, zero
    b L00124364
    lw s0, 0x0(s1)
L00124030:
    jal func_00126AE0
    addiu s0, zero, -0x1
    lw v1, 0x0(s1)
    addiu v0, zero, 0x131
    bnel v1, v0, L001240B0
    lw a0, 0x4(s1)
    jal func_00126AE0
    daddu a0, s1, zero
    jal func_001269F0
    daddu a0, s1, zero
    bnel v0, zero, L00124074
    lw a0, 0x4(s1)
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4A40
    lw a0, 0x4(s1)
L00124074:
    jal func_00137050
    nop
    lw a0, 0x4(s1)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    daddu a3, s2, zero
    addiu a1, zero, 0x21
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00124118
    addiu a0, s1, 0x64
L001240B0:
    jal func_00136F20
    daddu a1, s0, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x70
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s1)
    jal func_00136AA0
    addiu a1, sp, 0x70
    lw a0, 0x4(s1)
    daddu a2, s2, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_001269F0
    daddu a0, s1, zero
    beqz v0, L00124114
    nop
    daddu a0, s1, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
L00124114:
    addiu a0, s1, 0x64
L00124118:
    jal func_00126490
    addiu s2, zero, -0x2
    sw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s1, 0x64
    b L00123FE8
    sb zero, 0x2(v0)
L00124134:
    addiu v0, zero, 0xA
    bnel v1, v0, L00124154
    daddu a0, s1, zero
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4A90
    daddu a0, s1, zero
L00124154:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x68
    daddu a1, s1, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu a0, sp, 0x60
    daddu a1, s1, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    daddu a0, s1, zero
    jal func_001269F0
    addiu s0, zero, -0x1
    beql v0, zero, L001241A4
    addiu a0, s1, 0x64
    daddu a0, s1, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
    addiu a0, s1, 0x64
L001241A4:
    jal func_00126490
    addiu s2, zero, -0x2
    sw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s1, 0x64
    b L00123FE8
    sb zero, 0x2(v0)
L001241C0:
    addiu a0, s1, 0x64
L001241C4:
    jal func_00126490
    nop
    lw a0, 0x4(v0)
    addiu v1, zero, -0x1
    beq a0, v1, L00124360
    nop
    jal func_00125320
    daddu a0, s1, zero
    bnez v0, L00124360
    nop
    lw s2, 0x0(s1)
    jal func_00126AE0
    daddu a0, s1, zero
    bgezl s0, L00124224
    lw a0, 0x4(s1)
    addiu v0, zero, 0x130
    bnel s2, v0, L00124210
    addiu a2, zero, 0x1
    addiu a2, zero, -0x1
L00124210:
    daddu a0, s1, zero
    jal func_001264B0
    addiu a1, zero, 0x26
    b L00124360
    nop
L00124224:
    jal func_00137050
    nop
    daddu s3, v0, zero
    addiu v0, zero, 0x130
    bnel s2, v0, L00124240
    addiu s0, zero, 0x1
    addiu s0, zero, -0x1
L00124240:
    lw a0, 0x4(s1)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    daddu a3, s3, zero
    daddu t1, s0, zero
    addiu a1, zero, 0x27
    daddu a2, v0, zero
    jal func_00126930
    daddu t0, zero, zero
    b L00124360
    nop
L00124270:
    jal func_00126490
    nop
    lw v0, 0x4(v0)
    addiu a1, zero, -0x1
    beql v0, a1, L00124314
    lw a0, 0x4(s1)
    bgezl s0, L001242E8
    lw a0, 0x4(s1)
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    jal func_00137050
    daddu s4, v0, zero
    lw a0, 0x4(s1)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    daddu a2, s2, zero
    daddu a3, s4, zero
    daddu t0, s3, zero
    daddu t1, v0, zero
    jal func_00126930
    addiu a1, zero, 0x7
    b L0012433C
    addiu a0, s1, 0x64
L001242E8:
    jal func_00136F20
    nop
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00124338
    nop
L00124314:
    jal func_00136F20
    nop
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00124338:
    addiu a0, s1, 0x64
L0012433C:
    jal func_00126490
    addiu s2, zero, -0x1
    sw s2, 0x4(v0)
    jal func_00126AE0
    daddu a0, s1, zero
    jal func_00124430
    daddu a0, s1, zero
    b L00123FEC
    lw a0, 0x0(s1)
L00124360:
    lw s0, 0x0(s1)
L00124364:
    addiu v1, zero, 0x25
    beq s0, v1, L00124390
    nop
    addiu v1, zero, 0x2F
    beq s0, v1, L00124390
    nop
    addiu v1, zero, 0x2A
    beq s0, v1, L00124390
    nop
    b L00124410
    ld ra, 0x50(sp)
L00124390:
    lui v1, 0x76
    lui v0, 0x76
    ld v1, -0x5820(v1)
    lwc1 $f0, -0x5818(v0)
    addiu a0, s1, 0x10
    sd v1, 0x80(sp)
    jal func_0013C050
    swc1 $f0, 0x88(sp)
    sw v0, 0x0(s1)
    daddu a0, s1, zero
    jal func_0053A030
    addiu t9, sp, 0x80
    jal func_00137050
    lw a0, 0x4(s1)
    lw a0, 0x4(s1)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s1)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    addiu v1, zero, 0x11
    addiu a1, sp, 0x78
    sb v1, 0x7C(sp)
    sb v0, 0x7D(sp)
    sw s3, 0x78(sp)
    sb s2, 0x7E(sp)
    jal func_00138220
    sb s0, 0x7F(sp)
    b L00124360
    nop
L00124410:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

