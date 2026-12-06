/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00167510(void);
extern "C" void func_00193130(void);
extern "C" void func_002D6230(void);
extern "C" void func_003BC4A0(void);
extern "C" void func_003BC700(void);
extern "C" void func_003BC720(void);
extern "C" void func_003BC8D0(void);
extern "C" void func_005182E0(void);
extern "C" void func_00525660(void);
extern "C" void func_00525EF0(void);
extern "C" void func_00526050(void);
extern "C" void func_005265A0(void);
extern "C" void func_005267A0(void);
extern "C" void __dynamic_cast(void);
#pragma schedule off
extern "C" asm void func_003BC140(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x70(a0)
    beqz v1, L003BC478
    daddu s4, a0, zero
    jal func_002D6230
    lw a0, 0x20(s4)
    lui a2, 0x7C
    lui a3, 0x7B
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, a2, -0x2000
    addiu a3, a3, 0x1BB8
    jal __dynamic_cast
    daddu t0, zero, zero
    daddu s1, v0, zero
    jal func_003BC8D0
    addiu a0, s4, 0x74
    daddu s0, v0, zero
    jal func_003BC700
    addiu a0, s4, 0x74
    slti at, s0, 0x2
    bnez at, L003BC478
    daddu s3, v0, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0xBC
    addiu a2, sp, 0xB8
    jal func_00167510
    addiu a3, zero, 0x138
    beql v0, zero, L003BC238
    lbu v0, -0x4AB8(gp)
    jal func_00193130
    lw a0, 0xBC(sp)
    bltzl v0, L003BC1F4
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003BC20C
    cvt.s.w $f2, $f0
    srl v1, v0, 1
L003BC1F4:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003BC20C:
    lwc1 $f1, 0xB8(sp)
    mtc1 zero, $f0
    nop
    mul.s $f1, $f1, $f2
    c.eq.s $f1, $f0
    bc1f L003BC238
    addiu v0, zero, 0x1
    daddu v0, zero, zero
    b L003BC23C
    andi v0, v0, 0xFF
    lbu v0, -0x4AB8(gp)
L003BC238:
    andi v0, v0, 0xFF
L003BC23C:
    beql v0, zero, L003BC258
    addiu a0, zero, 0x1
    jal func_00525660
    daddu a0, zero, zero
    b L003BC264
    lw a0, -0x52C4(gp)
    addiu a0, zero, 0x1
L003BC258:
    jal func_00525660
    nop
    lw a0, -0x52C4(gp)
L003BC264:
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x70
    jal func_00525EF0
    addiu a0, sp, 0x70
    addiu a1, zero, 0x1
    addiu a0, zero, 0x2
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal func_00526050
    daddiu s2, zero, 0x1
    b L003BC464
    daddu s1, zero, zero
    daddu a1, s3, zero
L003BC2AC:
    addiu a0, s4, 0x74
    jal func_003BC720
    daddu s5, s3, zero
    sll v1, s5, 1
    lw a2, 0x60(s4)
    addu v1, v1, s5
    sll a1, v1, 4
    addu a0, a2, a1
    lbu v1, 0x0(a0)
    beqz v1, L003BC2E0
    daddu s3, v0, zero
    b L003BC460
    daddiu s2, zero, 0x1
L003BC2E0:
    addiu v1, s0, -0x1
    bnel s1, v1, L003BC2FC
    sll v1, v0, 1
    lw a3, 0x54(s4)
    b L003BC444
    lw a2, 0x24(a0)
    sll v1, v0, 1
L003BC2FC:
    addu v0, v1, v0
    sll a0, v0, 4
    addu v1, a2, a0
    lbu v0, 0x0(v1)
    beqz v0, L003BC398
    nop
    sb zero, 0x1(v1)
    daddu a2, zero, zero
    lw v1, 0x60(s4)
    addiu v0, zero, -0x100
    b L003BC388
    addu v1, v1, a0
L003BC32C:
    bgez a2, L003BC340
    andi a3, a2, 0x1
    beqz a3, L003BC340
    nop
    addiu a3, a3, -0x2
L003BC340:
    bnel a3, zero, L003BC368
    lw t2, 0x4(v1)
    lw t1, 0x4(v1)
    sll t0, a2, 4
    lw a3, 0x24(v1)
    and t1, t1, v0
    addu a3, a3, t0
    b L003BC384
    sw t1, 0xC(a3)
    lw t2, 0x4(v1)
L003BC368:
    sll t0, a2, 4
    lw a3, 0x24(v1)
    lbu t1, 0x1(v1)
    and t2, t2, v0
    addu a3, a3, t0
    or t1, t2, t1
    sw t1, 0xC(a3)
L003BC384:
    addiu a2, a2, 0x1
L003BC388:
    lw a3, -0x6258(gp)
    sltu a3, a2, a3
    bnez a3, L003BC32C
    nop
L003BC398:
    beql s2, zero, L003BC434
    lw v0, 0x60(s4)
    lw v1, 0x60(s4)
    daddu s2, zero, zero
    daddu a2, zero, zero
    addiu v0, zero, -0x100
    addu v1, v1, a1
    sb zero, 0x1(v1)
    lw v1, 0x60(s4)
    b L003BC420
    addu v1, v1, a1
L003BC3C4:
    bgez a2, L003BC3D8
    andi a3, a2, 0x1
    beqz a3, L003BC3D8
    nop
    addiu a3, a3, -0x2
L003BC3D8:
    bnel a3, zero, L003BC400
    lw t2, 0x4(v1)
    lw t1, 0x4(v1)
    sll t0, a2, 4
    lw a3, 0x24(v1)
    and t1, t1, v0
    addu a3, a3, t0
    b L003BC41C
    sw t1, 0xC(a3)
    lw t2, 0x4(v1)
L003BC400:
    sll t0, a2, 4
    lw a3, 0x24(v1)
    lbu t1, 0x1(v1)
    and t2, t2, v0
    addu a3, a3, t0
    or t1, t2, t1
    sw t1, 0xC(a3)
L003BC41C:
    addiu a2, a2, 0x1
L003BC420:
    lw a3, -0x6258(gp)
    sltu a3, a2, a3
    bnez a3, L003BC3C4
    nop
    lw v0, 0x60(s4)
L003BC434:
    addu v1, v0, a1
    addu v0, v0, a0
    lw a2, 0x24(v1)
    lw a3, 0x24(v0)
L003BC444:
    lw a1, 0x68(s4)
    jal func_003BC4A0
    daddu a0, s4, zero
    lw a2, -0x4AC0(gp)
    lw a1, 0x68(s4)
    jal func_005265A0
    addiu a0, zero, 0x1
L003BC460:
    addiu s1, s1, 0x1
L003BC464:
    slt v0, s1, s0
    bnel v0, zero, L003BC2AC
    daddu a1, s3, zero
    jal func_005267A0
    nop
L003BC478:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

