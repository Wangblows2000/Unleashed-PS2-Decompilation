/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DDEB0(void);
extern "C" void func_000DDF30(void);
#pragma schedule off
extern "C" asm void func_0010B550(void) {
    addiu sp, sp, -0x40
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a1, 0x3C(sp)
    lw v1, 0x0(a0)
    beqz v1, L0010B5D4
    daddu a2, a0, zero
    lw v1, 0x4(a0)
    beql v1, zero, L0010B5D8
    lw a1, 0x0(a2)
    lw a1, 0x4(a0)
    beql a1, zero, L0010B5BC
    lw a1, 0x8(a2)
    b L0010B598
    lw v1, 0x0(a1)
L0010B590:
    daddu a1, v1, zero
    lw v1, 0x0(a1)
L0010B598:
    nop
    nop
    nop
    bnez v1, L0010B590
    nop
    b L0010B5D4
    daddu a2, a1, zero
L0010B5B4:
    daddu a2, a1, zero
    lw a1, 0x8(a2)
L0010B5BC:
    addiu v1, zero, -0x2
    and a1, a1, v1
    lw v1, 0x0(a1)
    bne a2, v1, L0010B5B4
    nop
    daddu a2, a1, zero
L0010B5D4:
    lw a1, 0x0(a2)
L0010B5D8:
    beql a1, zero, L0010B5E0
    lw a1, 0x4(a2)
L0010B5E0:
    lw a3, 0x8(a2)
    addiu v1, zero, -0x2
    beqz a1, L0010B600
    and s1, a3, v1
    lw v1, 0x8(a1)
    andi v1, v1, 0x1
    or v1, s1, v1
    sw v1, 0x8(a1)
L0010B600:
    lw a3, 0x8(a2)
    addiu v1, zero, -0x2
    and a3, a3, v1
    lw v1, 0x0(a3)
    bnel a2, v1, L0010B624
    sw a1, 0x4(a3)
    sw a1, 0x0(a3)
    b L0010B628
    daddiu s0, zero, 0x1
L0010B624:
    daddu s0, zero, zero
L0010B628:
    lw v1, 0x8(a2)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    xor v1, v1, zero
    beq a2, a0, L0010B6FC
    sltiu v1, v1, 0x1
    lw a3, 0x8(a2)
    addiu t1, zero, -0x2
    lw t0, 0x8(a0)
    andi a3, a3, 0x1
    and t0, t0, t1
    or a3, t0, a3
    and t0, a3, t1
    sw a3, 0x8(a2)
    lw a3, 0x0(t0)
    bnel a0, a3, L0010B670
    sw a2, 0x4(t0)
    sw a2, 0x0(t0)
L0010B670:
    lw t0, 0x0(a0)
    beqz t0, L0010B690
    sw t0, 0x0(a2)
    lw a3, 0x8(t0)
    andi a3, a3, 0x1
    or a3, a2, a3
    b L0010B694
    sw a3, 0x8(t0)
L0010B690:
    daddu s1, a2, zero
L0010B694:
    lw t0, 0x4(a0)
    beqz t0, L0010B6B4
    sw t0, 0x4(a2)
    lw a3, 0x8(t0)
    andi a3, a3, 0x1
    or a3, a2, a3
    b L0010B6B8
    sw a3, 0x8(t0)
L0010B6B4:
    daddu s1, a2, zero
L0010B6B8:
    lw a3, 0x8(a0)
    andi a3, a3, 0x1
    sltu a3, zero, a3
    beql a3, zero, L0010B6DC
    lw t0, 0x8(a2)
    lw a3, 0x8(a2)
    ori a3, a3, 0x1
    b L0010B6E8
    sw a3, 0x8(a2)
L0010B6DC:
    addiu a3, zero, -0x2
    and a3, t0, a3
    sw a3, 0x8(a2)
L0010B6E8:
    lw a3, 0x3C(sp)
    bne a3, a0, L0010B714
    nop
    b L0010B714
    sw a2, 0x3C(sp)
L0010B6FC:
    bnez a1, L0010B714
    nop
    lw a2, 0x3C(sp)
    bne a0, a2, L0010B714
    nop
    daddu v1, zero, zero
L0010B714:
    beql v1, zero, L0010BA20
    ld ra, 0x20(sp)
    b L0010B9E0
    lw v1, 0x3C(sp)
L0010B724:
    beql s0, zero, L0010B888
    lw a0, 0x0(s1)
    lw a0, 0x4(s1)
    addiu v1, zero, 0x1
    lw a2, 0x8(a0)
    andi a1, a2, 0x1
    sltu a1, zero, a1
    bnel a1, v1, L0010B774
    lw a2, 0x0(a0)
    addiu v0, zero, -0x2
    addiu a1, sp, 0x3C
    and v0, a2, v0
    sw v0, 0x8(a0)
    lw v0, 0x8(s1)
    daddu a0, s1, zero
    ori v0, v0, 0x1
    jal func_000DDF30
    sw v0, 0x8(s1)
    lw a0, 0x4(s1)
    lw a2, 0x0(a0)
L0010B774:
    beql a2, zero, L0010B794
    lw v1, 0x4(a0)
    lw v1, 0x8(a2)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnel v1, zero, L0010B7E0
    lw v0, 0x4(a0)
    lw v1, 0x4(a0)
L0010B794:
    beql v1, zero, L0010B7B4
    lw a2, 0x8(a0)
    lw v1, 0x8(v1)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnez v1, L0010B7DC
    nop
    lw a2, 0x8(a0)
L0010B7B4:
    daddu a1, s1, zero
    addiu v1, zero, -0x2
    ori a2, a2, 0x1
    sw a2, 0x8(a0)
    lw a0, 0x8(s1)
    and s1, a0, v1
    lw v1, 0x0(s1)
    xor s0, a1, v1
    b L0010B9DC
    sltiu s0, s0, 0x1
L0010B7DC:
    lw v0, 0x4(a0)
L0010B7E0:
    beql v0, zero, L0010B800
    lw v1, 0x8(a2)
    lw v0, 0x8(v0)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnel v0, zero, L0010B828
    lw v0, 0x8(s1)
    lw v1, 0x8(a2)
L0010B800:
    addiu v0, zero, -0x2
    addiu a1, sp, 0x3C
    and v0, v1, v0
    sw v0, 0x8(a2)
    lw v0, 0x8(a0)
    ori v0, v0, 0x1
    jal func_000DDEB0
    sw v0, 0x8(a0)
    lw a0, 0x4(s1)
    lw v0, 0x8(s1)
L0010B828:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0010B848
    lw v1, 0x8(a0)
    lw v0, 0x8(a0)
    ori v0, v0, 0x1
    b L0010B854
    sw v0, 0x8(a0)
L0010B848:
    addiu v0, zero, -0x2
    and v0, v1, v0
    sw v0, 0x8(a0)
L0010B854:
    lw v0, 0x8(s1)
    addiu a2, zero, -0x2
    addiu a1, sp, 0x3C
    and v0, v0, a2
    sw v0, 0x8(s1)
    lw v1, 0x4(a0)
    lw v0, 0x8(v1)
    daddu a0, s1, zero
    and v0, v0, a2
    jal func_000DDF30
    sw v0, 0x8(v1)
    b L0010B9DC
    lw a1, 0x3C(sp)
L0010B888:
    addiu v1, zero, 0x1
    lw a2, 0x8(a0)
    andi a1, a2, 0x1
    sltu a1, zero, a1
    bnel a1, v1, L0010B8CC
    lw a1, 0x0(a0)
    addiu v0, zero, -0x2
    addiu a1, sp, 0x3C
    and v0, a2, v0
    sw v0, 0x8(a0)
    lw v0, 0x8(s1)
    daddu a0, s1, zero
    ori v0, v0, 0x1
    jal func_000DDEB0
    sw v0, 0x8(s1)
    lw a0, 0x0(s1)
    lw a1, 0x0(a0)
L0010B8CC:
    beql a1, zero, L0010B8EC
    lw v1, 0x4(a0)
    lw v1, 0x8(a1)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnez v1, L0010B934
    nop
    lw v1, 0x4(a0)
L0010B8EC:
    beql v1, zero, L0010B90C
    lw a2, 0x8(a0)
    lw v1, 0x8(v1)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnez v1, L0010B934
    nop
    lw a2, 0x8(a0)
L0010B90C:
    daddu a1, s1, zero
    addiu v1, zero, -0x2
    ori a2, a2, 0x1
    sw a2, 0x8(a0)
    lw a0, 0x8(s1)
    and s1, a0, v1
    lw v1, 0x0(s1)
    xor s0, a1, v1
    b L0010B9DC
    sltiu s0, s0, 0x1
L0010B934:
    beql a1, zero, L0010B954
    lw a2, 0x4(a0)
    lw v0, 0x8(a1)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnel v0, zero, L0010B980
    lw v0, 0x8(s1)
    lw a2, 0x4(a0)
L0010B954:
    addiu v0, zero, -0x2
    addiu a1, sp, 0x3C
    lw v1, 0x8(a2)
    and v0, v1, v0
    sw v0, 0x8(a2)
    lw v0, 0x8(a0)
    ori v0, v0, 0x1
    jal func_000DDF30
    sw v0, 0x8(a0)
    lw a0, 0x0(s1)
    lw v0, 0x8(s1)
L0010B980:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0010B9A0
    lw v1, 0x8(a0)
    lw v0, 0x8(a0)
    ori v0, v0, 0x1
    b L0010B9AC
    sw v0, 0x8(a0)
L0010B9A0:
    addiu v0, zero, -0x2
    and v0, v1, v0
    sw v0, 0x8(a0)
L0010B9AC:
    lw v0, 0x8(s1)
    addiu a2, zero, -0x2
    addiu a1, sp, 0x3C
    and v0, v0, a2
    sw v0, 0x8(s1)
    lw v1, 0x0(a0)
    lw v0, 0x8(v1)
    daddu a0, s1, zero
    and v0, v0, a2
    jal func_000DDEB0
    sw v0, 0x8(v1)
    lw a1, 0x3C(sp)
L0010B9DC:
    lw v1, 0x3C(sp)
L0010B9E0:
    beq a1, v1, L0010BA04
    nop
    beqz a1, L0010B724
    nop
    lw v1, 0x8(a1)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    beqz v1, L0010B724
    nop
L0010BA04:
    beqz a1, L0010BA1C
    nop
    lw a0, 0x8(a1)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x8(a1)
L0010BA1C:
    ld ra, 0x20(sp)
L0010BA20:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

