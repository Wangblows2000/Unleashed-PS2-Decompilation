/* ASM FALLBACK: 4 C attempts did not reproduce the original (argument load order of the factory calls) */
#include "common.h"
extern "C" void func_001ECFC0(void);
extern "C" void func_001ED170(void);
extern "C" void func_001EFBE0(void);
extern "C" void func_00238EC0(void);
extern "C" void func_00238FC0(void);
extern "C" void func_00238FE0(void);
extern "C" void func_00239160(void);
extern "C" void func_00239670(void);
#pragma schedule off
extern "C" asm void func_002332A0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    daddu s0, t0, zero
    beqz s2, L002332D4
    daddu v0, s2, zero
    addiu v0, v0, 0x20
L002332D4:
    daddu a0, a1, zero
    jal func_001ED170
    daddu a1, v0, zero
    lw a0, 0x120(s2)
    jal func_00238EC0
    daddu a1, s1, zero
    lw a0, 0x120(s2)
    jal func_00238FC0
    daddu a1, s0, zero
    lw a1, 0x11C(s2)
    daddu a0, s3, zero
    jal func_00239670
    addiu a2, sp, 0x6C
    lw a0, 0x134(s2)
    addiu v1, zero, 0x2
    beq a0, v1, L0023354C
    daddu t0, v0, zero
    addiu v1, zero, 0x1
    beql a0, v1, L0023344C
    daddu a2, s2, zero
    beql a0, zero, L00233334
    daddu a2, s2, zero
    b L00233664
    ld ra, 0x40(sp)
L00233334:
    beql s2, zero, L00233344
    lw t1, 0x6C(sp)
    addiu a2, s2, 0x20
    lw t1, 0x6C(sp)
L00233344:
    lwc1 $f12, 0x138(s2)
    lw a1, 0x120(s2)
    lw a3, 0x130(s2)
    jal func_00238FE0
    addiu a0, sp, 0x60
    lw v0, 0x60(sp)
    beql v0, zero, L0023336C
    sw v0, 0x128(s2)
    addiu v0, v0, 0xD0
    sw v0, 0x128(s2)
L0023336C:
    lw s0, 0x64(sp)
    lw v0, 0x12C(s2)
    beql s0, v0, L002333E4
    lw s0, 0x64(sp)
    beql s0, zero, L00233394
    lw s1, 0x12C(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0x12C(s2)
L00233394:
    beql s1, zero, L002333E0
    sw s0, 0x12C(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002333DC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002333DC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002333DC:
    sw s0, 0x12C(s2)
L002333E0:
    lw s0, 0x64(sp)
L002333E4:
    beql s0, zero, L00233430
    lw a0, 0x128(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0023342C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0023342C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0023342C:
    lw a0, 0x128(s2)
L00233430:
    beqz a0, L0023343C
    nop
    addiu a0, a0, -0xD0
L0023343C:
    jal func_001EFBE0
    nop
    b L00233660
    nop
L0023344C:
    beql s2, zero, L0023345C
    lw t1, 0x6C(sp)
    addiu a2, s2, 0x20
    lw t1, 0x6C(sp)
L0023345C:
    lwc1 $f12, 0x138(s2)
    lw a1, 0x120(s2)
    lw a3, 0x130(s2)
    jal func_00239160
    addiu a0, sp, 0x58
    lw v1, 0x58(sp)
    beql v1, zero, L00233484
    sw v1, 0x128(s2)
    addiu v1, v1, 0x3C
    sw v1, 0x128(s2)
L00233484:
    lw s0, 0x5C(sp)
    lw v1, 0x12C(s2)
    beql s0, v1, L002334FC
    lw s0, 0x5C(sp)
    beql s0, zero, L002334AC
    lw s1, 0x12C(s2)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s1, 0x12C(s2)
L002334AC:
    beql s1, zero, L002334F8
    sw s0, 0x12C(s2)
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L002334F4
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L002334F4
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002334F4:
    sw s0, 0x12C(s2)
L002334F8:
    lw s0, 0x5C(sp)
L002334FC:
    beqz s0, L00233660
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00233660
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00233660
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    b L00233660
    nop
L0023354C:
    beqz s2, L00233558
    daddu a2, s2, zero
    addiu a2, s2, 0x20
L00233558:
    lw t1, 0x6C(sp)
    lwc1 $f12, 0x138(s2)
    lw a1, 0x120(s2)
    lw a3, 0x130(s2)
    jal func_00239160
    addiu a0, sp, 0x50
    lw v0, 0x50(sp)
    beql v0, zero, L00233584
    sw v0, 0x128(s2)
    addiu v0, v0, 0x3C
    sw v0, 0x128(s2)
L00233584:
    lw s0, 0x54(sp)
    lw v0, 0x12C(s2)
    beql s0, v0, L002335FC
    lw s0, 0x54(sp)
    beql s0, zero, L002335AC
    lw s1, 0x12C(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0x12C(s2)
L002335AC:
    beql s1, zero, L002335F8
    sw s0, 0x12C(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002335F4
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002335F4
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002335F4:
    sw s0, 0x12C(s2)
L002335F8:
    lw s0, 0x54(sp)
L002335FC:
    beql s0, zero, L00233648
    lw a1, 0x128(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00233644
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00233644
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00233644:
    lw a1, 0x128(s2)
L00233648:
    beql a1, zero, L00233658
    lw a0, -0x5028(gp)
    addiu a1, a1, -0x3C
    lw a0, -0x5028(gp)
L00233658:
    jal func_001ECFC0
    nop
L00233660:
    ld ra, 0x40(sp)
L00233664:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

