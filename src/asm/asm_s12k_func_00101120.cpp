/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000FEE10(void);
extern "C" void func_00525660(void);
extern "C" void func_00525EF0(void);
extern "C" void func_00526050(void);
extern "C" void func_005265A0(void);
extern "C" void func_005267A0(void);
extern "C" void func_00527EB0(void);
extern "C" void func_00527F50(void);
extern "C" void func_00528130(void);
#pragma schedule off
extern "C" asm void func_00101120(void) {
    addiu sp, sp, -0x1A0
    lui v0, 0x3F80
    sd ra, 0x70(sp)
    mtc1 v0, $f0
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, t2, zero
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    lwc1 $f1, 0x0(a3)
    c.le.s $f1, $f0
    bc1t L0010117C
    daddu s0, t1, zero
    b L00101194
    swc1 $f0, 0x0(s2)
L0010117C:
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L00101198
    lwc1 $f1, 0x4(s2)
    swc1 $f0, 0x0(s2)
L00101194:
    lwc1 $f1, 0x4(s2)
L00101198:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1t L001011B8
    nop
    b L001011D0
    swc1 $f0, 0x4(s2)
L001011B8:
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L001011D4
    lwc1 $f1, 0x8(s2)
    swc1 $f0, 0x4(s2)
L001011D0:
    lwc1 $f1, 0x8(s2)
L001011D4:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1t L001011F4
    nop
    b L0010120C
    swc1 $f0, 0x8(s2)
L001011F4:
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L00101210
    lwc1 $f1, 0xC(s2)
    swc1 $f0, 0x8(s2)
L0010120C:
    lwc1 $f1, 0xC(s2)
L00101210:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1t L00101230
    nop
    b L00101248
    swc1 $f0, 0xC(s2)
L00101230:
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L00101248
    nop
    swc1 $f0, 0xC(s2)
L00101248:
    beql s4, zero, L00101280
    addiu a0, sp, 0x120
    jal func_000FEE10
    addiu a0, sp, 0x160
    lw t9, 0x24(s4)
    daddu a1, s2, zero
    daddu a2, s1, zero
    daddu t0, s6, zero
    daddu a0, s4, zero
    lw t9, 0x28(t9)
    jalr ra, t9
    addiu a3, sp, 0x160
    b L00101560
    ld ra, 0x70(sp)
L00101280:
    jal func_000FEE10
    nop
    jal func_00525EF0
    addiu a0, sp, 0x120
    bnel s0, zero, L0010129C
    daddu a0, zero, zero
    addiu a0, zero, 0x1
L0010129C:
    jal func_00525660
    nop
    lwc1 $f1, 0x0(s2)
    lui v1, 0x437F
    mtc1 v1, $f2
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L001012DC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L001012F4
    lwc1 $f1, 0x4(s2)
L001012DC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    lwc1 $f1, 0x4(s2)
L001012F4:
    lui v0, 0x437F
    mtc1 v0, $f2
    sll a0, v1, 24
    lui v0, 0x4F00
    mul.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L0010132C
    addiu a2, s2, 0x4
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00101348
    lwc1 $f1, 0x4(a2)
L0010132C:
    sub.s $f0, $f1, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    lwc1 $f1, 0x4(a2)
L00101348:
    lui v0, 0x437F
    mtc1 v0, $f2
    sll v1, v1, 16
    lui v0, 0x4F00
    or a0, a0, v1
    mul.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L00101384
    addiu a1, a2, 0x4
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L001013A0
    sll v0, v1, 8
L00101384:
    sub.s $f0, $f1, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    sll v0, v1, 8
L001013A0:
    lui v1, 0x437F
    or a0, a0, v0
    lwc1 $f1, 0x4(a1)
    lui v0, 0x4F00
    mtc1 v1, $f2
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L001013DC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L001013F4
    lw v0, 0x1C(s5)
L001013DC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    lw v0, 0x1C(s5)
L001013F4:
    andi v0, v0, 0x1
    beqz v0, L0010144C
    or s0, a0, v1
    addiu a0, zero, 0x1
    addiu a1, zero, 0x6
    daddu a2, zero, zero
    jal func_00527F50
    daddu a3, zero, zero
    lw v0, 0x1C(s5)
    andi v0, v0, 0x2
    beql v0, zero, L00101428
    addiu a0, zero, 0x1
    addiu a0, zero, 0x2
L00101428:
    jal func_00528130
    nop
    lw v0, 0x1C(s5)
    andi v0, v0, 0x4
    beql v0, zero, L00101444
    daddu a0, zero, zero
    addiu a0, zero, 0x1
L00101444:
    jal func_00527EB0
    nop
L0010144C:
    beql s3, zero, L001014E0
    lui a2, 0x76
    lui a2, 0x76
    addiu a1, sp, 0xC0
    addiu a2, a2, -0x6120
    addiu a0, zero, 0xC
L00101464:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L00101464
    addiu a1, a1, 0x8
    b L001014A0
    daddu v1, zero, zero
L0010148C:
    addu v0, v0, v1
    sll v0, v0, 3
    addiu v1, v1, 0x1
    addu v0, v0, sp
    sw s0, 0xCC(v0)
L001014A0:
    sltiu v0, v1, 0x4
    bnel v0, zero, L0010148C
    sll v0, v1, 1
    addiu a0, zero, 0x4
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    jal func_00526050
    daddu a3, zero, zero
    addiu a0, zero, 0x1
    addiu a1, sp, 0xC0
    jal func_005265A0
    addiu a2, zero, 0x4
    jal func_005267A0
    nop
    b L0010155C
    nop
L001014E0:
    addiu a1, sp, 0x80
    addiu a2, a2, -0x60C0
    addiu a0, zero, 0x8
L001014EC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L001014EC
    addiu a1, a1, 0x8
    b L00101524
    daddu v1, zero, zero
L00101514:
    sll v0, v1, 4
    addu v0, v0, sp
    addiu v1, v1, 0x1
    sw s0, 0x8C(v0)
L00101524:
    sltiu v0, v1, 0x4
    bnez v0, L00101514
    nop
    addiu a0, zero, 0x2
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    jal func_00526050
    daddu a3, zero, zero
    addiu a0, zero, 0x1
    addiu a1, sp, 0x80
    jal func_005265A0
    addiu a2, zero, 0x4
    jal func_005267A0
    nop
L0010155C:
    ld ra, 0x70(sp)
L00101560:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1A0
}
#pragma schedule on

