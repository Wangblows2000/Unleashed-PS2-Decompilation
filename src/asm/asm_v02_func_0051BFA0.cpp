/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00517130(void);
extern "C" void func_005176C0(void);
extern "C" void func_00517A20(void);
extern "C" void func_00517B50(void);
extern "C" void func_00517C80(void);
extern "C" void func_0051B9A0(void);
#pragma schedule off
extern "C" asm void func_0051BFA0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a2, zero
    sq s2, 0x30(sp)
    daddu a2, a1, zero
    sq s1, 0x20(sp)
    daddu s3, a3, zero
    sq s0, 0x10(sp)
    sltiu at, a2, 0x2
    swc1 $f20, 0x0(sp)
    bnez at, L0051C018
    daddu a3, zero, zero
    addu v0, a3, a2
L0051BFDC:
    srl v1, v0, 1
    sll v0, v1, 4
    addu v0, a0, v0
    lwc1 $f0, 0x0(v0)
    c.lt.s $f12, $f0
    bc1t L0051C000
    nop
    b L0051C008
    daddu a3, v1, zero
L0051C000:
    daddu a2, v1, zero
    nop
L0051C008:
    subu v0, a2, a3
    sltiu at, v0, 0x2
    beql at, zero, L0051BFDC
    addu v0, a3, a2
L0051C018:
    sll v0, a3, 4
    addu s2, a0, v0
    addiu v0, a1, -0x1
    slt v0, a3, v0
    bnel v0, zero, L0051C088
    addiu s1, s2, 0x10
    addiu v0, zero, 0x400
    lw a2, 0x8(s2)
    lw a1, 0x4(s2)
    beq s3, v0, L0051C068
    lw a3, 0xC(s2)
    addiu v0, zero, 0x100
    beql s3, v0, L0051C058
    daddu a0, s4, zero
    b L0051C078
    daddu a0, s4, zero
L0051C058:
    jal func_00517B50
    nop
    b L0051C080
    nop
L0051C068:
    jal func_00517C80
    daddu a0, s4, zero
    b L0051C080
    nop
L0051C078:
    jal func_00517A20
    nop
L0051C080:
    b L0051C268
    ld ra, 0x60(sp)
L0051C088:
    beql a3, zero, L0051C0B0
    daddu a2, s4, zero
    addiu v0, a1, -0x2
    slt at, a3, v0
    beqz at, L0051C0AC
    nop
    addiu v0, s2, -0x10
    b L0051C0C0
    addiu s0, s2, 0x20
L0051C0AC:
    daddu a2, s4, zero
L0051C0B0:
    jal func_0051B9A0
    daddu a3, s3, zero
    b L0051C264
    nop
L0051C0C0:
    lwc1 $f2, 0x0(s2)
    lw a3, 0xC(v0)
    lwc1 $f0, 0x0(s1)
    lw a2, 0x8(v0)
    lw a1, 0x4(v0)
    sub.s $f1, $f12, $f2
    addiu v0, zero, 0x400
    sub.s $f0, $f0, $f2
    div.s $f20, $f1, $f0
    nop
    nop
    beq s3, v0, L0051C118
    nop
    addiu v0, zero, 0x100
    beql s3, v0, L0051C108
    addiu a0, sp, 0xC0
    b L0051C128
    addiu a0, sp, 0xC0
L0051C108:
    jal func_00517B50
    nop
    b L0051C134
    lw a3, 0xC(s2)
L0051C118:
    jal func_00517C80
    addiu a0, sp, 0xC0
    b L0051C130
    nop
L0051C128:
    jal func_00517A20
    nop
L0051C130:
    lw a3, 0xC(s2)
L0051C134:
    addiu v0, zero, 0x400
    lw a1, 0x4(s2)
    beq s3, v0, L0051C168
    lw a2, 0x8(s2)
    addiu v0, zero, 0x100
    beql s3, v0, L0051C158
    addiu a0, sp, 0xB0
    b L0051C178
    addiu a0, sp, 0xB0
L0051C158:
    jal func_00517B50
    nop
    b L0051C184
    lw a3, 0xC(s1)
L0051C168:
    jal func_00517C80
    addiu a0, sp, 0xB0
    b L0051C180
    nop
L0051C178:
    jal func_00517A20
    nop
L0051C180:
    lw a3, 0xC(s1)
L0051C184:
    addiu v0, zero, 0x400
    lw a1, 0x4(s1)
    beq s3, v0, L0051C1B8
    lw a2, 0x8(s1)
    addiu v0, zero, 0x100
    beql s3, v0, L0051C1A8
    addiu a0, sp, 0xA0
    b L0051C1C8
    addiu a0, sp, 0xA0
L0051C1A8:
    jal func_00517B50
    nop
    b L0051C1D4
    lw a3, 0xC(s0)
L0051C1B8:
    jal func_00517C80
    addiu a0, sp, 0xA0
    b L0051C1D0
    nop
L0051C1C8:
    jal func_00517A20
    nop
L0051C1D0:
    lw a3, 0xC(s0)
L0051C1D4:
    addiu v0, zero, 0x400
    lw a1, 0x4(s0)
    beq s3, v0, L0051C208
    lw a2, 0x8(s0)
    addiu v0, zero, 0x100
    beql s3, v0, L0051C1F8
    addiu a0, sp, 0x90
    b L0051C218
    addiu a0, sp, 0x90
L0051C1F8:
    jal func_00517B50
    nop
    b L0051C224
    addiu a0, sp, 0x80
L0051C208:
    jal func_00517C80
    addiu a0, sp, 0x90
    b L0051C220
    nop
L0051C218:
    jal func_00517A20
    nop
L0051C220:
    addiu a0, sp, 0x80
L0051C224:
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xB0
    jal func_00517130
    addiu a3, sp, 0xA0
    addiu a0, sp, 0x70
    addiu a1, sp, 0xB0
    addiu a2, sp, 0xA0
    jal func_00517130
    addiu a3, sp, 0x90
    daddu a0, s4, zero
    addiu a1, sp, 0xB0
    mov.s $f12, $f20
    addiu a2, sp, 0x80
    addiu a3, sp, 0x70
    jal func_005176C0
    addiu t0, sp, 0xA0
L0051C264:
    ld ra, 0x60(sp)
L0051C268:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

