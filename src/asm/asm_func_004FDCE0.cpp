/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0034E1A0(void);
extern "C" void func_0034E1E0(void);
extern "C" void func_004F73E0(void);
extern "C" void func_004F75E0(void);
extern "C" void func_004F76F0(void);
extern "C" void func_004F7790(void);
extern "C" void func_004F77E0(void);
extern "C" void func_004F7920(void);
extern "C" void func_004F7930(void);
extern "C" void func_004FE180(void);
#pragma schedule off
extern "C" asm void func_004FDCE0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0xC(a0)
    beqz v1, L004FE064
    daddu s1, a0, zero
    lw v1, 0x14(s1)
    addiu a0, sp, 0x6C
    addiu a1, s1, 0xC
    addiu a2, sp, 0x68
    lw v0, 0x8(v1)
    sw v0, 0x18(s1)
    lw v0, 0xC(v1)
    sw v0, 0x1C(s1)
    lw v0, 0x14(s1)
    jal func_004FE180
    sw v0, 0x68(sp)
    lw v1, 0x1C(s1)
    addiu v0, zero, 0x7
    bnel v1, v0, L004FDD64
    addiu v0, zero, 0x1
    jal func_004F73E0
    nop
    lui a1, 0x81
    daddu a0, v0, zero
    jal func_004F7920
    addiu a1, a1, 0x5970
    b L004FE03C
    nop
L004FDD64:
    beql v1, v0, L004FDD7C
    lw s0, 0x18(s1)
    addiu v0, zero, 0x4
    bnel v1, v0, L004FDEE0
    lw s0, 0x18(s1)
    lw s0, 0x18(s1)
L004FDD7C:
    addiu v0, zero, 0x6
    bne s0, v0, L004FDDD0
    nop
    jal func_004F73E0
    nop
    jal func_004F73E0
    daddu s3, v0, zero
    jal func_004F7930
    daddu a0, v0, zero
    lw a0, -0x4BF0(gp)
    jal func_0034E1A0
    daddu s2, v0, zero
    lui a2, 0x81
    daddu a0, s3, zero
    daddu a1, s2, zero
    daddu a3, v0, zero
    addiu a2, a2, 0x56B0
    jal func_004F76F0
    addiu t0, zero, 0x10
    b L004FDE40
    nop
L004FDDD0:
    bltzl s0, L004FDE00
    daddu s4, zero, zero
    slti v0, s0, 0x6
    bnel v0, zero, L004FDDF0
    lui v0, 0x77
    daddu s4, zero, zero
    b L004FDE00
    nop
L004FDDF0:
    sll v1, s0, 2
    addiu v0, v0, -0x7820
    addu v0, v0, v1
    lw s4, 0x0(v0)
L004FDE00:
    jal func_004F73E0
    nop
    jal func_004F73E0
    daddu s3, v0, zero
    jal func_004F7930
    daddu a0, v0, zero
    lw a0, -0x4BF0(gp)
    daddu s2, v0, zero
    jal func_0034E1E0
    daddu a1, s0, zero
    daddu a0, s3, zero
    daddu a1, s2, zero
    daddu a2, s4, zero
    daddu a3, v0, zero
    jal func_004F76F0
    addiu t0, zero, 0x5490
L004FDE40:
    jal func_004F73E0
    nop
    lw a2, 0x0(s1)
    lui a1, 0x81
    lw a3, 0x4(s1)
    daddu a0, v0, zero
    jal func_004F7790
    addiu a1, a1, 0x5948
    addiu v0, zero, 0x6
    bne s0, v0, L004FDE90
    nop
    jal func_004F73E0
    nop
    lui a1, 0x81
    daddu a0, v0, zero
    addiu a1, a1, 0x5780
    jal func_004F77E0
    addiu a2, zero, 0x1E
    b L004FE03C
    nop
L004FDE90:
    bltzl s0, L004FDEC0
    daddu s0, zero, zero
    slti v0, s0, 0x6
    bnel v0, zero, L004FDEB0
    lui v0, 0x77
    daddu s0, zero, zero
    b L004FDEC0
    nop
L004FDEB0:
    sll v1, s0, 2
    addiu v0, v0, -0x7800
    addu v0, v0, v1
    lw s0, 0x0(v0)
L004FDEC0:
    jal func_004F73E0
    nop
    daddu a0, v0, zero
    daddu a1, s0, zero
    jal func_004F77E0
    addiu a2, zero, 0x1E
    b L004FE03C
    nop
L004FDEE0:
    addiu v0, zero, 0x6
    bne s0, v0, L004FDF34
    nop
    jal func_004F73E0
    nop
    jal func_004F73E0
    daddu s3, v0, zero
    jal func_004F7930
    daddu a0, v0, zero
    lw a0, -0x4BF0(gp)
    jal func_0034E1A0
    daddu s2, v0, zero
    lui a2, 0x81
    daddu a0, s3, zero
    daddu a1, s2, zero
    daddu a3, v0, zero
    addiu a2, a2, 0x56B0
    jal func_004F76F0
    addiu t0, zero, 0x10
    b L004FDFA4
    nop
L004FDF34:
    bltzl s0, L004FDF64
    daddu s4, zero, zero
    slti v0, s0, 0x6
    bnel v0, zero, L004FDF54
    lui v0, 0x77
    daddu s4, zero, zero
    b L004FDF64
    nop
L004FDF54:
    sll v1, s0, 2
    addiu v0, v0, -0x7820
    addu v0, v0, v1
    lw s4, 0x0(v0)
L004FDF64:
    jal func_004F73E0
    nop
    jal func_004F73E0
    daddu s3, v0, zero
    jal func_004F7930
    daddu a0, v0, zero
    lw a0, -0x4BF0(gp)
    daddu s2, v0, zero
    jal func_0034E1E0
    daddu a1, s0, zero
    daddu a0, s3, zero
    daddu a1, s2, zero
    daddu a2, s4, zero
    daddu a3, v0, zero
    jal func_004F76F0
    addiu t0, zero, 0x5490
L004FDFA4:
    jal func_004F73E0
    nop
    lw a3, 0x4(s1)
    lui a1, 0x81
    daddu a0, v0, zero
    addiu a1, a1, 0x5948
    jal func_004F7790
    daddu a2, zero, zero
    addiu v0, zero, 0x6
    bne s0, v0, L004FDFF4
    nop
    jal func_004F73E0
    nop
    lui a1, 0x81
    daddu a0, v0, zero
    addiu a1, a1, 0x5780
    jal func_004F77E0
    addiu a2, zero, 0x1E
    b L004FE03C
    nop
L004FDFF4:
    bltzl s0, L004FE024
    daddu s0, zero, zero
    slti v0, s0, 0x6
    bnel v0, zero, L004FE014
    lui v0, 0x77
    daddu s0, zero, zero
    b L004FE024
    nop
L004FE014:
    sll v1, s0, 2
    addiu v0, v0, -0x7800
    addu v0, v0, v1
    lw s0, 0x0(v0)
L004FE024:
    jal func_004F73E0
    nop
    daddu a0, v0, zero
    daddu a1, s0, zero
    jal func_004F77E0
    addiu a2, zero, 0x1E
L004FE03C:
    jal func_004F73E0
    nop
    lw a1, 0x1C(s1)
    lui a2, 0x50
    daddu a0, v0, zero
    addiu a2, a2, -0x2A40
    jal func_004F75E0
    daddu a3, s1, zero
    addiu v1, zero, -0x6E
    sw v1, 0x8(s1)
L004FE064:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

