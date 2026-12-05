/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124980(void);
extern "C" void func_00124AC0(void);
extern "C" void func_00124B60(void);
extern "C" void func_00125290(void);
extern "C" void func_00125370(void);
extern "C" void func_00126490(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_001374D0(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00124430(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    addiu s3, zero, 0x1
    sq s1, 0x10(sp)
    b L00124860
    sq s0, 0x0(sp)
L0012445C:
    jal func_00125290
    daddu a0, s4, zero
    jal func_00126490
    addiu a0, s4, 0x64
    sb zero, 0x0(v0)
    addiu a0, s4, 0x64
    jal func_00126490
    addiu s0, zero, 0x1
    sb s0, 0x1(v0)
    jal func_00124B60
    daddu a0, s4, zero
    lw s2, 0x0(s4)
    addiu v0, zero, 0x3F
    beql s2, v0, L00124680
    daddu a0, s4, zero
    addiu v0, zero, 0x13F
    beql s2, v0, L001244F8
    addiu a0, s4, 0x64
    addiu v0, zero, 0x13E
    beq s2, v0, L001244F4
    nop
    addiu v0, zero, 0x13D
    beq s2, v0, L001244F4
    nop
    addiu v0, zero, 0x121
    beq s2, v0, L001244F4
    nop
    addiu v0, zero, 0x122
    beq s2, v0, L001244F4
    nop
    addiu v0, zero, 0x119
    beq s2, v0, L001244F4
    nop
    addiu v0, zero, 0x3D
    beq s2, v0, L001244F4
    nop
    b L001247CC
    addiu a0, sp, 0xA8
L001244F4:
    addiu a0, s4, 0x64
L001244F8:
    jal func_00126490
    nop
    lw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    lbu s0, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s1, v0, L00124530
    daddu a0, s4, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s4, zero
L00124530:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x90
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s2, v0, L00124664
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s2, v0, L00124660
    nop
    addiu v0, zero, 0x13D
    beq s2, v0, L00124660
    nop
    addiu v0, zero, 0x121
    beq s2, v0, L00124660
    nop
    addiu v0, zero, 0x122
    beq s2, v0, L00124660
    nop
    addiu v0, zero, 0x3D
    beq s2, v0, L001245F0
    nop
    addiu v0, zero, 0x119
    beq s2, v0, L001245A4
    nop
    b L001247C8
    nop
L001245A4:
    beql s0, zero, L001245C0
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L001245C0:
    bnel s1, v0, L001245DC
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L001247C8
    nop
L001245DC:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L001247C8
    nop
L001245F0:
    beql s0, zero, L0012460C
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L0012460C:
    bnel s1, v0, L00124628
    lw a0, 0x4(s4)
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L001247C8
    nop
L00124628:
    jal func_00137050
    nop
    lw a0, 0x4(s4)
    jal func_00137030
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    daddu a3, s0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001247C8
    nop
L00124660:
    addiu v0, zero, -0x2
L00124664:
    daddu a1, s2, zero
    xor v0, s1, v0
    daddu a0, s4, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L001247C8
    nop
L00124680:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s5, v0, zero
    addiu a0, sp, 0x88
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s5, v0, L00124708
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s5, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00124708:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x80
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s2, v0, zero
    addiu a0, sp, 0x78
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s5, v0, L0012478C
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s5, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012478C:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    subu a3, v0, s2
    daddu a1, s2, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
    subu v0, s1, s0
    daddu a1, s0, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s4)
L001247C8:
    addiu a0, sp, 0xA8
L001247CC:
    jal func_00124910
    daddu a1, s4, zero
    jal func_00137030
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_001374D0
    daddu a1, v0, zero
    beql v0, zero, L00124830
    lw v1, 0x0(s4)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x98
    sb v1, 0x9C(sp)
    sb v0, 0x9D(sp)
    sw s0, 0x98(sp)
    sb zero, 0x9E(sp)
    jal func_00138220
    sb zero, 0x9F(sp)
    lw v1, 0x0(s4)
L00124830:
    addiu v0, zero, 0x2C
    bne v1, v0, L00124860
    addiu s3, s3, 0x1
    jal func_0013C050
    addiu a0, s4, 0x10
    addiu v1, zero, 0x29
    bne v0, v1, L00124860
    sw v0, 0x0(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x49F0
L00124860:
    lw v1, 0x0(s4)
    addiu v0, zero, 0x29
    bne v1, v0, L0012445C
    nop
    jal func_0013C050
    addiu a0, s4, 0x10
    sw v0, 0x0(s4)
    b L00124890
    daddu s0, zero, zero
L00124884:
    jal func_00137050
    lw a0, 0x4(s4)
    addiu s0, s0, 0x1
L00124890:
    addiu v0, s3, -0x1
    slt v0, s0, v0
    bnez v0, L00124884
    nop
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s1, v0, zero
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    addiu v1, zero, 0x6
    addiu a1, sp, 0xA0
    sb v1, 0xA4(sp)
    sb v0, 0xA5(sp)
    sw s0, 0xA0(sp)
    sb s1, 0xA6(sp)
    jal func_00138220
    sb s3, 0xA7(sp)
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

