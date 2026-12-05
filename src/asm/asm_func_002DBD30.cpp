/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000DB420(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA490(void);
extern "C" void func_002DC590(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002DBD30(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    beqz s3, L002DC4E4
    sq s0, 0x0(sp)
    lui at, 0x111
    ori at, at, 0x1112
    sltu at, s3, at
    beqz at, L002DBDA0
    nop
    lui v1, 0x111
    lw a0, 0x4(s5)
    ori v1, v1, 0x1111
    subu v1, v1, s3
    sltu at, v1, a0
    beql at, zero, L002DBDC4
    lw a1, 0x4(s5)
L002DBDA0:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x9E0
    jal func_0067B560
    nop
    lw a1, 0x4(s5)
L002DBDC4:
    lw v1, 0x0(s5)
    addu a0, a1, s3
    sltu at, v1, a0
    bnel at, zero, L002DC1CC
    sw zero, 0xE0(sp)
    sll v1, a1, 4
    lw a0, 0x8(s5)
    subu a1, v1, a1
    sll a1, a1, 4
    addiu v1, zero, 0xF0
    addu s0, a0, a1
    subu a0, s0, s4
    div a0, v1
    mflo s7
    sltu at, s7, s3
    beql at, zero, L002DBF80
    sll v1, s3, 4
    b L002DBEB4
    daddu s1, s0, zero
L002DBE10:
    beql s1, zero, L002DBEA4
    lw v1, 0x4(s5)
    lw v1, 0x0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s2, 0x10
    sw v1, 0x0(s1)
    lw v1, 0x4(s2)
    sw v1, 0x4(s1)
    lwc1 $f0, 0x8(s2)
    swc1 $f0, 0x8(s1)
    lw v1, 0xC(s2)
    sw v1, 0xC(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x20
    jal func_001F9760
    sw v0, 0x2C(s1)
    addiu a0, s1, 0x30
    jal func_001FA490
    addiu a1, s2, 0x30
    addiu a3, s2, 0x70
    addiu a2, s1, 0x70
    addiu a1, zero, 0x10
L002DBE80:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002DBE80
    addiu a2, a2, 0x8
    lw v1, 0x4(s5)
L002DBEA4:
    addiu s1, s1, 0xF0
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002DBEB4:
    sltu at, s7, s3
    bnez at, L002DBE10
    nop
    b L002DBF6C
    daddu s6, s4, zero
L002DBEC8:
    beql s1, zero, L002DBF5C
    lw v1, 0x4(s5)
    lw v1, 0x0(s6)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s6, 0x10
    sw v1, 0x0(s1)
    lw v1, 0x4(s6)
    sw v1, 0x4(s1)
    lwc1 $f0, 0x8(s6)
    swc1 $f0, 0x8(s1)
    lw v1, 0xC(s6)
    sw v1, 0xC(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, s6, 0x20
    jal func_001F9760
    sw v0, 0x2C(s1)
    addiu a0, s1, 0x30
    jal func_001FA490
    addiu a1, s6, 0x30
    addiu a3, s6, 0x70
    addiu a2, s1, 0x70
    addiu a1, zero, 0x10
L002DBF38:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002DBF38
    addiu a2, a2, 0x8
    lw v1, 0x4(s5)
L002DBF5C:
    addiu s6, s6, 0xF0
    addiu s1, s1, 0xF0
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002DBF6C:
    sltu v1, s6, s0
    bnez v1, L002DBEC8
    nop
    b L002DC120
    nop
L002DBF80:
    daddu s1, s0, zero
    subu v1, v1, s3
    sll fp, v1, 4
    b L002DC038
    subu s6, s0, fp
L002DBF94:
    beql s1, zero, L002DC028
    lw v1, 0x4(s5)
    lw v1, 0x0(s6)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s6, 0x10
    sw v1, 0x0(s1)
    lw v1, 0x4(s6)
    sw v1, 0x4(s1)
    lwc1 $f0, 0x8(s6)
    swc1 $f0, 0x8(s1)
    lw v1, 0xC(s6)
    sw v1, 0xC(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, s6, 0x20
    jal func_001F9760
    sw v0, 0x2C(s1)
    addiu a0, s1, 0x30
    jal func_001FA490
    addiu a1, s6, 0x30
    addiu a3, s6, 0x70
    addiu a2, s1, 0x70
    addiu a1, zero, 0x10
L002DC004:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002DC004
    addiu a2, a2, 0x8
    lw v1, 0x4(s5)
L002DC028:
    addiu s6, s6, 0xF0
    addiu s1, s1, 0xF0
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L002DC038:
    sltu v1, s6, s0
    bnez v1, L002DBF94
    nop
    subu a0, s7, s3
    sll v1, a0, 4
    subu v1, v1, a0
    sll a0, v1, 4
    subu v1, s0, a0
    sltu at, s2, v1
    bnel at, zero, L002DC114
    addu s1, s4, a0
    sltu at, s2, s0
    beqz at, L002DC074
    nop
    addu s2, s2, fp
L002DC074:
    addu s1, s4, a0
    b L002DC114
    nop
L002DC080:
    addiu s0, s0, -0xF0
    lw v0, 0x0(s1)
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x10
    addiu a2, s1, 0x10
    sw v0, 0x0(s0)
    lw v0, 0x4(s1)
    sw v0, 0x4(s0)
    lwc1 $f0, 0x8(s1)
    swc1 $f0, 0x8(s0)
    lw v0, 0xC(s1)
    jal func_000DB420
    sw v0, 0xC(s0)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x20
    sw v0, 0xDC(sp)
    jal func_000DB420
    addiu a2, s1, 0x20
    lui v0, 0x85
    addiu a0, s0, 0x30
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x30
    jal func_001FA490
    sw v0, 0xCC(sp)
    addiu a3, s1, 0x70
    addiu a2, s0, 0x70
    addiu a1, zero, 0x10
L002DC0F4:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002DC0F4
    addiu a2, a2, 0x8
L002DC114:
    sltu at, s4, s1
    bnel at, zero, L002DC080
    addiu s1, s1, -0xF0
L002DC120:
    b L002DC1BC
    nop
L002DC128:
    addiu a0, sp, 0xB0
    addiu a1, s4, 0x10
    addiu a2, s2, 0x10
    sw v0, 0x0(s4)
    lw v0, 0x4(s2)
    sw v0, 0x4(s4)
    lwc1 $f0, 0x8(s2)
    swc1 $f0, 0x8(s4)
    lw v0, 0xC(s2)
    jal func_000DB420
    sw v0, 0xC(s4)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x20
    sw v0, 0xBC(sp)
    jal func_000DB420
    addiu a2, s2, 0x20
    lui v0, 0x85
    addiu a0, s4, 0x30
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x30
    jal func_001FA490
    sw v0, 0xAC(sp)
    addiu a3, s2, 0x70
    addiu a2, s4, 0x70
    addiu a1, zero, 0x10
L002DC194:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002DC194
    addiu a2, a2, 0x8
    addiu s4, s4, 0xF0
    addiu s3, s3, -0x1
L002DC1BC:
    bnel s3, zero, L002DC128
    lw v0, 0x0(s2)
    b L002DC4E8
    ld ra, 0x90(sp)
L002DC1CC:
    sw zero, 0xE4(sp)
    sw zero, 0xE8(sp)
    lw s0, 0x0(s5)
    beql s0, zero, L002DC1E0
    addiu s0, zero, 0x1
L002DC1E0:
    lui v0, 0x111
    b L002DC200
    ori v0, v0, 0x1111
L002DC1EC:
    ori at, at, 0x8888
    sltu at, s0, at
    beql at, zero, L002DC200
    daddu s0, v0, zero
    sll s0, s0, 1
L002DC200:
    sltu at, s0, a0
    bnel at, zero, L002DC1EC
    lui at, 0x88
    sll v0, s0, 4
    subu v0, v0, s0
    jal func_000D6BD0
    sll a0, v0, 4
    daddu s1, v0, zero
    bnel s1, zero, L002DC24C
    sw s0, 0xE0(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x9C0
    jal func_0067B560
    nop
    sw s0, 0xE0(sp)
L002DC24C:
    sw s1, 0xE8(sp)
    lw v1, 0x4(s5)
    lw s0, 0x8(s5)
    sll v0, v1, 4
    subu v0, v0, v1
    sll v0, v0, 4
    b L002DC310
    addu s6, s0, v0
L002DC26C:
    beql s1, zero, L002DC300
    lw v0, 0xE4(sp)
    lw v1, 0x0(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s0, 0x10
    sw v1, 0x0(s1)
    lw v1, 0x4(s0)
    sw v1, 0x4(s1)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(s1)
    lw v1, 0xC(s0)
    sw v1, 0xC(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x20
    jal func_001F9760
    sw v0, 0x2C(s1)
    addiu a0, s1, 0x30
    jal func_001FA490
    addiu a1, s0, 0x30
    addiu a2, s0, 0x70
    addiu a1, s1, 0x70
    addiu a0, zero, 0x10
L002DC2DC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L002DC2DC
    addiu a1, a1, 0x8
    lw v0, 0xE4(sp)
L002DC300:
    addiu s0, s0, 0xF0
    addiu s1, s1, 0xF0
    addiu v0, v0, 0x1
    sw v0, 0xE4(sp)
L002DC310:
    sltu v0, s0, s4
    bnez v0, L002DC26C
    nop
    b L002DC3C8
    nop
L002DC324:
    beql s1, zero, L002DC3B8
    lw v0, 0xE4(sp)
    lw v1, 0x0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s2, 0x10
    sw v1, 0x0(s1)
    lw v1, 0x4(s2)
    sw v1, 0x4(s1)
    lwc1 $f0, 0x8(s2)
    swc1 $f0, 0x8(s1)
    lw v1, 0xC(s2)
    sw v1, 0xC(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x20
    jal func_001F9760
    sw v0, 0x2C(s1)
    addiu a0, s1, 0x30
    jal func_001FA490
    addiu a1, s2, 0x30
    addiu a2, s2, 0x70
    addiu a1, s1, 0x70
    addiu a0, zero, 0x10
L002DC394:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L002DC394
    addiu a1, a1, 0x8
    lw v0, 0xE4(sp)
L002DC3B8:
    addiu s1, s1, 0xF0
    addiu s3, s3, -0x1
    addiu v0, v0, 0x1
    sw v0, 0xE4(sp)
L002DC3C8:
    bnez s3, L002DC324
    nop
    b L002DC480
    sltu v0, s0, s6
L002DC3D8:
    beql s1, zero, L002DC46C
    lw v0, 0xE4(sp)
    lw v1, 0x0(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s0, 0x10
    sw v1, 0x0(s1)
    lw v1, 0x4(s0)
    sw v1, 0x4(s1)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(s1)
    lw v1, 0xC(s0)
    sw v1, 0xC(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x20
    jal func_001F9760
    sw v0, 0x2C(s1)
    addiu a0, s1, 0x30
    jal func_001FA490
    addiu a1, s0, 0x30
    addiu a2, s0, 0x70
    addiu a1, s1, 0x70
    addiu a0, zero, 0x10
L002DC448:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L002DC448
    addiu a1, a1, 0x8
    lw v0, 0xE4(sp)
L002DC46C:
    addiu s0, s0, 0xF0
    addiu s1, s1, 0xF0
    addiu v0, v0, 0x1
    sw v0, 0xE4(sp)
    sltu v0, s0, s6
L002DC480:
    bnez v0, L002DC3D8
    nop
    addiu v0, sp, 0xE0
    beql v0, s5, L002DC4C8
    addiu a0, sp, 0xE0
    lw v1, 0xE0(sp)
    lw v0, 0x0(s5)
    sw v0, 0xE0(sp)
    sw v1, 0x0(s5)
    lw v1, 0xE8(sp)
    lw v0, 0x8(s5)
    sw v0, 0xE8(sp)
    sw v1, 0x8(s5)
    lw v1, 0xE4(sp)
    lw v0, 0x4(s5)
    sw v0, 0xE4(sp)
    sw v1, 0x4(s5)
    addiu a0, sp, 0xE0
L002DC4C8:
    jal func_002DC590
    nop
    lw a0, 0xE8(sp)
    beqz a0, L002DC4E4
    nop
    jal func_000D6BF0
    nop
L002DC4E4:
    ld ra, 0x90(sp)
L002DC4E8:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

