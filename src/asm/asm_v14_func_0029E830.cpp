/* ASM FALLBACK: C attempts did not reproduce the original (register allocation) */
#include "common.h"
extern "C" void func_000D23E0(void);
extern "C" void func_000D2760(void);
extern "C" void func_000D2990(void);
extern "C" void func_000DA1A0(void);
extern "C" void func_000DA330(void);
extern "C" void func_000DAC00(void);
extern "C" void func_000DB830(void);
extern "C" void func_000DB920(void);
extern "C" void func_000DCC90(void);
extern "C" void func_0020EE70(void);
extern "C" void StdVector_AssignFill_U32(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2130(void);
extern "C" void func_002E2170(void);
extern "C" void func_002E21D0(void);
extern "C" void func_002E2220(void);
extern "C" void func_002E27B0(void);
extern "C" void func_002E2AC0(void);
extern "C" void func_002E2AF0(void);
#pragma schedule off
extern "C" asm void func_0029E830(void) {
    addiu sp, sp, -0xE0
    lui a1, 0x7D
    sd ra, 0x50(sp)
    addiu a1, a1, -0x3538
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_000DCC90
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xDC
    addiu a1, s0, 0xC
    jal func_002E27B0
    addiu a2, sp, 0xB0
    jal func_002E2130
    addiu a0, sp, 0xDC
    lw t9, 0x20(s0)
    daddu a1, v0, zero
    lw t9, 0x10(t9)
    jalr ra, t9
    addiu a0, s0, 0x20
    addiu a0, sp, 0xDC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x28(s0)
    addiu a0, s0, 0x160
    lw s1, 0x0(v0)
    jal func_000DA1A0
    daddu a1, s1, zero
    lw v0, 0x28(s0)
    lw s3, 0x4(v0)
    b L0029E934
    daddu s2, zero, zero
L0029E8C8:
    jal func_000DCC90
    addiu a0, sp, 0xA0
    addiu a0, s0, 0xC
    jal func_002E2AC0
    addiu a1, sp, 0xA0
    daddu s4, v0, zero
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    bltzl s4, L0029E930
    addiu s2, s2, 0x1
    daddu a2, s4, zero
    addiu a0, sp, 0xD8
    jal func_002E2220
    addiu a1, s0, 0xC
    jal func_002E2130
    addiu a0, sp, 0xD8
    daddu a2, v0, zero
    addiu a0, s0, 0x160
    daddu a1, s2, zero
    jal func_000DA330
    daddu a3, zero, zero
    addiu a0, sp, 0xD8
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L0029E930:
    addiu s3, s3, 0x14
L0029E934:
    sltu v0, s2, s1
    bnel v0, zero, L0029E8C8
    lw a1, 0x4(s3)
    jal func_000DAC00
    addiu a0, s0, 0x160
    lui a1, 0x7D
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, -0x3530
    addiu a0, s0, 0xC
    jal func_002E21D0
    addiu a1, sp, 0x90
    andi s1, v0, 0xFF
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    beqz s1, L0029E9D8
    nop
    lw v0, 0x8(s0)
    lui a1, 0x7D
    addiu a0, sp, 0x80
    addiu a1, a1, -0x3530
    ori v0, v0, 0x1
    jal func_000DCC90
    sw v0, 0x8(s0)
    addiu a0, sp, 0xD4
    addiu a1, s0, 0x14
    jal func_002E27B0
    addiu a2, sp, 0x80
    jal func_002E2130
    addiu a0, sp, 0xD4
    daddu a2, v0, zero
    addiu a0, s0, 0x178
    jal func_0020EE70
    addiu a1, s0, 0x20
    addiu a0, sp, 0xD4
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
L0029E9D8:
    lui a1, 0x7D
    addiu a0, sp, 0x70
    jal func_000DCC90
    addiu a1, a1, -0x3528
    addiu a0, sp, 0xC0
    addiu a1, s0, 0x14
    jal func_002E2170
    addiu a2, sp, 0x70
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0xC4(sp)
    beql v0, zero, L0029EAF4
    lw a1, 0x0(s0)
    lw v0, 0x8(s0)
    ori v0, v0, 0x2
    sw v0, 0x8(s0)
    lw a1, 0xC4(sp)
    jal func_000DB830
    addiu a0, s0, 0x20
    addiu a0, s0, 0x14
    jal func_002E2AF0
    daddu s2, zero, zero
    daddu a1, v0, zero
    addiu a0, s0, 0x1DC
    jal StdVector_AssignFill_U32
    addiu a2, gp, -0x6B30
    b L0029EAE0
    daddu s1, zero, zero
L0029EA4C:
    lw v0, 0xC8(sp)
    addu v1, v1, s1
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L0029EA70
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L0029EA70:
    jal func_000DCC90
    addiu a0, sp, 0x60
    addiu a0, s0, 0x14
    jal func_002E2AC0
    addiu a1, sp, 0x60
    daddu s3, v0, zero
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x1E4(s0)
    sll v1, s3, 2
    daddu a2, s3, zero
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x14
    addu v0, v0, v1
    sw s2, 0x0(v0)
    jal func_002E2220
    addiu s2, s2, 0x1
    jal func_002E2130
    addiu a0, sp, 0xD0
    daddu a2, v0, zero
    addiu a0, s0, 0x20
    jal func_000DB920
    daddu a1, s1, zero
    addiu a0, sp, 0xD0
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L0029EAE0:
    lw v0, 0xC4(sp)
    sltu v0, s1, v0
    bnel v0, zero, L0029EA4C
    sll v1, s1, 1
    lw a1, 0x0(s0)
L0029EAF4:
    lui a3, 0x76
    addiu a0, s0, 0x184
    addiu a2, zero, 0x2
    addiu a3, a3, -0x1CD0
    jal func_000D2990
    addiu t0, zero, 0x64
    lw a1, 0x0(s0)
    lui a3, 0x76
    addiu a0, s0, 0x1B0
    addiu a2, zero, 0x4
    addiu a3, a3, -0x1CC0
    jal func_000D2990
    addiu t0, zero, 0x64
    addiu a0, sp, 0xC0
    jal func_000D23E0
    daddu a1, zero, zero
    addiu v1, zero, 0x1
    sb v1, 0x6(s0)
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

