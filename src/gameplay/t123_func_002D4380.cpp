/* ASM FALLBACK: C attempt (sentry/clear inline) left operand order of and(state,exceptions) unreproducible after 6 attempts */
#include "common.h"
extern "C" void func_002D27D0(void);
extern "C" void func_002D4610(void);
extern "C" void func_002D4620(void);
extern "C" void func_002D4640(void);
extern "C" void func_002D46B0(void);
extern "C" void func_002D46D0(void);
extern "C" void func_002D46E0(void);
extern "C" void func_002D4760(void);
extern "C" void func_002D4770(void);
extern "C" void func_002D4780(void);
extern "C" void func_002D4990(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002D4380(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s1, 0x0(a0)
    daddu s0, a0, zero
    sb zero, 0x58(sp)
    sb zero, 0x59(sp)
    lbu v0, 0x3A(s1)
    bnez v0, @L002D4478
    sw s0, 0x5C(sp)
    lw v0, 0x40(s1)
    beql v0, zero, @L002D4434
    lw v0, 0x5C(sp)
    jal func_002D4780
    daddu a0, s1, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x50
    jal func_002D4990
    daddu a1, s2, zero
    addiu v0, zero, 0x1
    sb v0, 0x51(sp)
    jal func_002D4770
    lw a0, 0x0(s2)
    beql v0, zero, @L002D4428
    addiu a0, sp, 0x50
    lw a0, 0x0(s2)
    jal func_002D4770
    daddu s1, zero, zero
    jal func_002D4760
    daddu a0, v0, zero
    addiu v1, zero, -0x1
    bne v0, v1, @L002D4410
    nop
    daddiu s1, zero, 0x1
@L002D4410:
    beqz s1, @L002D4424
    nop
    lw a0, 0x0(s2)
    jal func_002D46E0
    addiu a1, zero, 0x1
@L002D4424:
    addiu a0, sp, 0x50
@L002D4428:
    jal func_002D27D0
    addiu a1, zero, -0x1
    lw v0, 0x5C(sp)
@L002D4434:
    lw s1, 0x0(v0)
    lbu v0, 0x3A(s1)
    bnel v0, zero, @L002D4450
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    b @L002D4498
    sb v0, 0x58(sp)
@L002D4450:
    jal func_002D46D0
    nop
    daddu a0, v0, zero
    jal func_002D46B0
    addiu a1, zero, 0x4
    daddu a0, s1, zero
    jal func_002D4640
    daddu a1, v0, zero
    b @L002D449C
    lw v0, 0x0(s0)
@L002D4478:
    jal func_002D46D0
    daddu a0, s1, zero
    daddu a0, v0, zero
    jal func_002D46B0
    addiu a1, zero, 0x4
    daddu a0, s1, zero
    jal func_002D4640
    daddu a1, v0, zero
@L002D4498:
    lw v0, 0x0(s0)
@L002D449C:
    addiu v1, zero, 0x1
    lw a0, 0x20(v0)
    beqz a0, @L002D4534
    sb v1, 0x59(sp)
    lw t9, 0x0(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    daddu s1, zero, zero
    addiu v1, zero, -0x1
    bne v0, v1, @L002D44CC
    nop
    daddiu s1, zero, 0x1
@L002D44CC:
    beql s1, zero, @L002D4538
    lw v0, 0x5C(sp)
    lw a0, 0x0(s0)
    lbu v0, 0x3A(a0)
    ori v0, v0, 0x1
    sb v0, 0x3A(a0)
    lw v0, 0x20(a0)
    bnel v0, zero, @L002D4500
    lbu v1, 0x3B(a0)
    lbu v0, 0x3A(a0)
    ori v0, v0, 0x1
    sb v0, 0x3A(a0)
    lbu v1, 0x3B(a0)
@L002D4500:
    lbu v0, 0x3A(a0)
    and v0, v0, v1
    andi v0, v0, 0xFF
    beqz v0, @L002D4534
    nop
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0xF60
    jal func_0067B560
    nop
@L002D4534:
    lw v0, 0x5C(sp)
@L002D4538:
    addiu a0, zero, 0x4
    lw s1, 0x0(v0)
    jal func_002D46B0
    addiu a1, zero, 0x1
    lb a0, 0x3A(s1)
    jal func_002D4620
    daddu a1, v0, zero
    bnel v0, zero, @L002D45F8
    daddu v0, s0, zero
    lw v0, 0x5C(sp)
    jal func_002D4610
    lw a0, 0x0(v0)
    andi v0, v0, 0xFFFF
    andi v0, v0, 0x2000
    andi v0, v0, 0xFFFF
    beqz v0, @L002D45F4
    nop
    lbu v0, 0x59(sp)
    bnez v0, @L002D45F4
    nop
    lw s1, 0x5C(sp)
    addiu a0, sp, 0x48
    jal func_002D4990
    daddu a1, s1, zero
    addiu v0, zero, 0x1
    sb v0, 0x49(sp)
    jal func_002D4770
    lw a0, 0x0(s1)
    beql v0, zero, @L002D45EC
    addiu a0, sp, 0x48
    lw a0, 0x0(s1)
    jal func_002D4770
    daddu s2, zero, zero
    jal func_002D4760
    daddu a0, v0, zero
    addiu v1, zero, -0x1
    bne v0, v1, @L002D45D4
    nop
    daddiu s2, zero, 0x1
@L002D45D4:
    beqz s2, @L002D45E8
    nop
    lw a0, 0x0(s1)
    jal func_002D46E0
    addiu a1, zero, 0x1
@L002D45E8:
    addiu a0, sp, 0x48
@L002D45EC:
    jal func_002D27D0
    addiu a1, zero, -0x1
@L002D45F4:
    daddu v0, s0, zero
@L002D45F8:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
