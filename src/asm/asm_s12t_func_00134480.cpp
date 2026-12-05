/* ASM FALLBACK: 4 C attempts did not reproduce the original */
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
extern "C" asm void func_00134480(void) {
    addiu sp, sp, -0x80
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    jal func_0013C050
    addiu a0, s1, 0x10
    sw v0, 0x0(s1)
    lw v1, 0x68(s1)
    lw v0, 0x6C(s1)
    sltu at, v1, v0
    bnel at, zero, L001344E8
    lw v1, 0x68(s1)
    sll s0, v1, 1
    beql s0, zero, L001344CC
    addiu s0, zero, 0x4
L001344CC:
    lw a0, 0x64(s1)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x64(s1)
    sw s0, 0x6C(s1)
    lw v1, 0x68(s1)
L001344E8:
    addiu v0, v1, 0x1
    sw v0, 0x68(s1)
    sll v1, v1, 3
    lw v0, 0x64(s1)
    addu v1, v0, v1
    beql v1, zero, L0013451C
    lw v1, 0x68(s1)
    sb zero, 0x0(v1)
    addiu v0, zero, -0x1
    sb zero, 0x1(v1)
    sb zero, 0x2(v1)
    sw v0, 0x4(v1)
    lw v1, 0x68(s1)
L0013451C:
    addiu a1, zero, 0x1
    lw v0, 0x64(s1)
    daddu a0, s1, zero
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    sb a1, 0x0(v0)
    lw v1, 0x68(s1)
    lw v0, 0x64(s1)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_00126B10
    sb zero, 0x1(v0)
    daddu s0, v0, zero
L00134558:
    lw v1, 0x0(s1)
L0013455C:
    addiu v0, zero, 0x28
    beql v1, v0, L001347E0
    addiu a0, s1, 0x64
    addiu v0, zero, 0x12F
    beql v1, v0, L00134734
    addiu a0, s1, 0x64
    addiu v0, zero, 0x130
    beq v1, v0, L00134730
    nop
    addiu v0, zero, 0x5B
    beql v1, v0, L001346A4
    lw v1, 0x18(s1)
    addiu v0, zero, 0x2E
    beql v1, v0, L001345A0
    daddu a0, s1, zero
    b L001348D4
    lw a1, 0x68(s1)
L001345A0:
    jal func_00126AE0
    addiu s0, zero, -0x1
    lw v1, 0x0(s1)
    addiu v0, zero, 0x131
    bnel v1, v0, L00134620
    lw a0, 0x4(s1)
    jal func_00126AE0
    daddu a0, s1, zero
    jal func_001269F0
    daddu a0, s1, zero
    bnel v0, zero, L001345E4
    lw a0, 0x4(s1)
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4A40
    lw a0, 0x4(s1)
L001345E4:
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
    b L00134688
    addiu a0, s1, 0x64
L00134620:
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
    beqz v0, L00134684
    nop
    daddu a0, s1, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
L00134684:
    addiu a0, s1, 0x64
L00134688:
    jal func_00126490
    addiu s2, zero, -0x2
    sw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s1, 0x64
    b L00134558
    sb zero, 0x2(v0)
L001346A4:
    addiu v0, zero, 0xA
    bnel v1, v0, L001346C4
    daddu a0, s1, zero
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4A90
    daddu a0, s1, zero
L001346C4:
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
    beql v0, zero, L00134714
    addiu a0, s1, 0x64
    daddu a0, s1, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
    addiu a0, s1, 0x64
L00134714:
    jal func_00126490
    addiu s2, zero, -0x2
    sw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s1, 0x64
    b L00134558
    sb zero, 0x2(v0)
L00134730:
    addiu a0, s1, 0x64
L00134734:
    jal func_00126490
    nop
    lw v1, 0x4(v0)
    addiu v0, zero, -0x1
    beq v1, v0, L001348D0
    nop
    jal func_00125320
    daddu a0, s1, zero
    bnez v0, L001348D0
    nop
    lw s2, 0x0(s1)
    jal func_00126AE0
    daddu a0, s1, zero
    bgezl s0, L00134794
    lw a0, 0x4(s1)
    addiu v0, zero, 0x130
    bnel s2, v0, L00134780
    addiu a2, zero, 0x1
    addiu a2, zero, -0x1
L00134780:
    daddu a0, s1, zero
    jal func_001264B0
    addiu a1, zero, 0x26
    b L001348D0
    nop
L00134794:
    jal func_00137050
    nop
    daddu s3, v0, zero
    addiu v0, zero, 0x130
    bnel s2, v0, L001347B0
    addiu s0, zero, 0x1
    addiu s0, zero, -0x1
L001347B0:
    lw a0, 0x4(s1)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    daddu a3, s3, zero
    daddu t1, s0, zero
    addiu a1, zero, 0x27
    jal func_00126930
    daddu t0, zero, zero
    b L001348D0
    nop
L001347E0:
    jal func_00126490
    nop
    lw v0, 0x4(v0)
    addiu a1, zero, -0x1
    beql v0, a1, L00134884
    lw a0, 0x4(s1)
    bgezl s0, L00134858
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
    b L001348AC
    addiu a0, s1, 0x64
L00134858:
    jal func_00136F20
    nop
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001348A8
    nop
L00134884:
    jal func_00136F20
    nop
    lw a0, 0x4(s1)
    daddu a2, v0, zero
    addiu a1, zero, 0xA
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L001348A8:
    addiu a0, s1, 0x64
L001348AC:
    jal func_00126490
    addiu s2, zero, -0x1
    sw s2, 0x4(v0)
    jal func_00126AE0
    daddu a0, s1, zero
    jal func_00124430
    daddu a0, s1, zero
    b L0013455C
    lw v1, 0x0(s1)
L001348D0:
    lw a1, 0x68(s1)
L001348D4:
    addiu v0, zero, -0x1
    lw v1, 0x68(s1)
    lw a0, 0x64(s1)
    addiu a1, a1, -0x1
    sll a1, a1, 3
    addiu v1, v1, -0x1
    addu a0, a0, a1
    lw s0, 0x4(a0)
    bne s0, v0, L0013490C
    sw v1, 0x68(s1)
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4920
L0013490C:
    addiu v0, zero, -0x2
    bnel s0, v0, L00134968
    lui a1, 0x7B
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
    addiu v1, zero, 0xC
    addiu a1, sp, 0x78
    sb v1, 0x7C(sp)
    sb v0, 0x7D(sp)
    sw s0, 0x78(sp)
    sb s2, 0x7E(sp)
    jal func_00138220
    sb zero, 0x7F(sp)
    b L00134978
    ld ra, 0x50(sp)
L00134968:
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4940
    ld ra, 0x50(sp)
L00134978:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

