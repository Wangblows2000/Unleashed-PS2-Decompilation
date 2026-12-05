/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0010B540(void);
extern "C" void func_00341DD0(void);
extern "C" void func_00349A80(void);
extern "C" void func_0034BD30(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00349540(void) {
    addiu sp, sp, -0x180
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x140(sp)
    sw a1, 0x150(sp)
    sw a2, 0x160(sp)
    lw a0, 0x160(sp)
    lw v1, 0x150(sp)
    subu a0, a0, v1
    addiu v1, zero, 0x30
    div a0, v1
    mflo v1
    sw v1, 0x114(sp)
    lw v1, 0x114(sp)
    sw v1, 0x110(sp)
    lw v1, 0x110(sp)
    sw v1, 0x10C(sp)
    lw v1, 0x10C(sp)
    sw v1, 0x13C(sp)
    lw v1, 0x140(sp)
    sw v1, 0x108(sp)
    lw v1, 0x108(sp)
    lw v1, 0x0(v1)
    sw v1, 0x104(sp)
    lw a0, 0x13C(sp)
    lw v1, 0x104(sp)
    sltu at, v1, a0
    bnez at, L00349874
    nop
    lw v1, 0x140(sp)
    lw a0, 0x4(v1)
    lw v1, 0x13C(sp)
    sltu at, a0, v1
    beqz at, L003495FC
    nop
    lw v1, 0x140(sp)
    addiu s5, v1, 0x4
    b L00349600
    nop
L003495FC:
    addiu s5, sp, 0x13C
L00349600:
    sw s5, 0x100(sp)
    lw v1, 0x100(sp)
    lw v1, 0x0(v1)
    sw v1, 0x138(sp)
    lw v1, 0x140(sp)
    addiu v1, v1, 0x8
    sw v1, 0xFC(sp)
    lw v1, 0xFC(sp)
    lw v1, 0x0(v1)
    sw v1, 0xF8(sp)
    lw s0, 0xF8(sp)
    lw a0, 0x138(sp)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 4
    addu s3, s0, v1
    b L00349748
    nop
L00349648:
    lw v1, 0x150(sp)
    lbu v1, 0x0(v1)
    sb v1, 0x0(s0)
    lw v1, 0x150(sp)
    lwc1 $f0, 0x4(v1)
    swc1 $f0, 0x4(s0)
    lw v1, 0x150(sp)
    lwc1 $f0, 0x8(v1)
    swc1 $f0, 0x8(s0)
    lw v1, 0x150(sp)
    lw v1, 0xC(v1)
    sw v1, 0xC(s0)
    lw v1, 0x150(sp)
    lw v1, 0x10(v1)
    sw v1, 0x10(s0)
    lw v1, 0x150(sp)
    lwc1 $f0, 0x14(v1)
    swc1 $f0, 0x14(s0)
    lw v1, 0x150(sp)
    lwc1 $f0, 0x18(v1)
    swc1 $f0, 0x18(s0)
    lw v1, 0x150(sp)
    lwc1 $f0, 0x1C(v1)
    swc1 $f0, 0x1C(s0)
    addiu a0, s0, 0x20
    lw v1, 0x150(sp)
    addiu v1, v1, 0x20
    beq a0, v1, L0034972C
    nop
    lw v0, 0x150(sp)
    addiu v0, v0, 0x28
    sw v0, 0xF4(sp)
    lw v0, 0x150(sp)
    lw v1, 0x24(v0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0xF4(sp)
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0xF0(sp)
    lw v0, 0x150(sp)
    addiu v0, v0, 0x28
    sw v0, 0xEC(sp)
    lw v0, 0xEC(sp)
    lw v0, 0x0(v0)
    sw v0, 0xE8(sp)
    addiu v0, sp, 0x118
    addiu v1, sp, 0x11C
    lbu v0, 0x0(v0)
    sb v0, 0x0(v1)
    addiu a0, s0, 0x20
    lw a1, 0xE8(sp)
    lw a2, 0xF0(sp)
    lb a3, 0x11C(sp)
    jal func_00349540
    nop
L0034972C:
    lw v1, 0x150(sp)
    lw v1, 0x2C(v1)
    sw v1, 0x2C(s0)
    addiu s0, s0, 0x30
    lw v1, 0x150(sp)
    addiu v1, v1, 0x30
    sw v1, 0x150(sp)
L00349748:
    sltu v1, s0, s3
    bnez v1, L00349648
    nop
    lw a0, 0x13C(sp)
    lw v1, 0x140(sp)
    lw v1, 0x4(v1)
    sltu at, a0, v1
    beqz at, L003497E4
    nop
    lw v1, 0x140(sp)
    addiu v1, v1, 0x8
    sw v1, 0xE4(sp)
    lw v1, 0x140(sp)
    lw a0, 0x4(v1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll a0, v1, 4
    lw v1, 0xE4(sp)
    lw v1, 0x0(v1)
    addu v1, v1, a0
    sw v1, 0xE0(sp)
    lw s3, 0xE0(sp)
    b L003497C4
    nop
L003497A8:
    lw v0, 0x140(sp)
    sw v0, 0xDC(sp)
    daddu a0, s0, zero
    addiu a1, zero, -0x1
    jal func_00341DD0
    nop
    addiu s0, s0, 0x30
L003497C4:
    sltu v1, s0, s3
    bnez v1, L003497A8
    nop
    lw a0, 0x13C(sp)
    lw v1, 0x140(sp)
    sw a0, 0x4(v1)
    b L00349A4C
    nop
L003497E4:
    lw v1, 0x140(sp)
    lw a0, 0x4(v1)
    lw v1, 0x13C(sp)
    sltu at, a0, v1
    beqz at, L00349A4C
    nop
    b L0034985C
    nop
L00349804:
    lw v0, 0x140(sp)
    sw v0, 0xD8(sp)
    addiu a0, zero, 0x30
    daddu a1, s0, zero
    jal func_0010B540
    nop
    daddu s2, v0, zero
    beqz s2, L0034983C
    nop
    daddu a0, s2, zero
    lw a1, 0x150(sp)
    jal func_00349A80
    nop
    daddu s2, v0, zero
L0034983C:
    lw v1, 0x150(sp)
    addiu v1, v1, 0x30
    sw v1, 0x150(sp)
    addiu s0, s0, 0x30
    lw a0, 0x140(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0034985C:
    lw a0, 0x150(sp)
    lw v1, 0x160(sp)
    bne a0, v1, L00349804
    nop
    b L00349A4C
    nop
L00349874:
    lw v0, 0x140(sp)
    sw v0, 0xD4(sp)
    lui v0, 0x555
    ori v0, v0, 0x5555
    sw v0, 0xD0(sp)
    lw v0, 0xD0(sp)
    sw v0, 0xCC(sp)
    lw v0, 0xCC(sp)
    sw v0, 0xC8(sp)
    lw v1, 0x13C(sp)
    lw v0, 0xC8(sp)
    sltu at, v0, v1
    beqz at, L003498D0
    nop
    lui v0, 0x78
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    lui a1, 0x7D
    addiu a1, a1, 0x5820
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L003498D0:
    lw a0, 0x140(sp)
    jal func_0034BD30
    nop
    lw v0, 0x140(sp)
    addiu v0, v0, 0x8
    sw v0, 0xC4(sp)
    lw v0, 0xC4(sp)
    lw v0, 0x0(v0)
    beqz v0, L00349940
    nop
    lw v0, 0x140(sp)
    addiu v0, v0, 0x8
    sw v0, 0xC0(sp)
    lw v0, 0xC0(sp)
    lw v0, 0x0(v0)
    sw v0, 0x130(sp)
    lw a0, 0x130(sp)
    jal func_000D6BF0
    nop
    lw v0, 0x140(sp)
    addiu v0, v0, 0x8
    sw v0, 0xBC(sp)
    lw v0, 0xBC(sp)
    sw zero, 0x0(v0)
    lw v0, 0x140(sp)
    sw v0, 0xB8(sp)
    lw v0, 0xB8(sp)
    sw zero, 0x0(v0)
L00349940:
    lw v0, 0x140(sp)
    addiu v0, v0, 0x8
    sw v0, 0x12C(sp)
    lw v0, 0x140(sp)
    sw v0, 0xB4(sp)
    lw v0, 0xB4(sp)
    sw v0, 0x128(sp)
    lw v0, 0x13C(sp)
    sw v0, 0x120(sp)
    lw v1, 0x120(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll a0, v0, 4
    jal func_000D6BD0
    nop
    daddu s6, v0, zero
    bnez s6, L003499AC
    nop
    lui v0, 0x78
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    lui a1, 0x7D
    addiu a1, a1, 0x58C0
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L003499AC:
    sw s6, 0x124(sp)
    lw a0, 0x124(sp)
    lw v1, 0x12C(sp)
    sw a0, 0x0(v1)
    lw fp, 0x140(sp)
    lw v1, 0x13C(sp)
    sw v1, 0x0(fp)
    lw v1, 0x140(sp)
    addiu s7, v1, 0x8
    lw v1, 0x0(s7)
    sw v1, 0xB0(sp)
    lw s4, 0xB0(sp)
    b L00349A3C
    nop
L003499E4:
    lw v0, 0x140(sp)
    sw v0, 0xAC(sp)
    addiu a0, zero, 0x30
    daddu a1, s4, zero
    jal func_0010B540
    nop
    daddu s1, v0, zero
    beqz s1, L00349A1C
    nop
    daddu a0, s1, zero
    lw a1, 0x150(sp)
    jal func_00349A80
    nop
    daddu s1, v0, zero
L00349A1C:
    lw v1, 0x150(sp)
    addiu v1, v1, 0x30
    sw v1, 0x150(sp)
    addiu s4, s4, 0x30
    lw a0, 0x140(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L00349A3C:
    lw a0, 0x150(sp)
    lw v1, 0x160(sp)
    bne a0, v1, L003499E4
    nop
L00349A4C:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x180
    jr ra
    nop
}
#pragma schedule on

