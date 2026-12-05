/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00108500(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_00104E30(void) {
    addiu sp, sp, -0x1F0
    addiu v0, zero, 0x2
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
    lw v1, 0x278(a1)
    beq v1, v0, L00104E74
    daddu s5, a0, zero
    b L00104E78
    addiu s3, zero, 0x1
L00104E74:
    lw s3, 0x338(a1)
L00104E78:
    lui v0, 0x76
    daddu v1, zero, zero
    lq a0, -0x6150(v0)
    mtc1 zero, $f2
    addiu t2, zero, 0x13
    lui v0, 0x3F80
    mtc1 v0, $f1
    b L00104FB8
    sq a0, 0xA0(sp)
L00104E9C:
    daddu v0, zero, zero
    lwc1 $f3, 0xA4(sp)
    lwc1 $f0, 0xA8(sp)
    swc1 $f4, 0xC0(sp)
    swc1 $f3, 0xC4(sp)
    swc1 $f0, 0xC8(sp)
    lwc1 $f0, 0xAC(sp)
    mov.s $f5, $f2
    b L00104F98
    swc1 $f0, 0xCC(sp)
L00104EC4:
    daddu t1, zero, zero
    sll t0, t1, 2
L00104ECC:
    addu a2, t0, sp
    addu a0, a1, t0
    lw a3, 0xC0(a2)
    lw a0, 0x8B0(a0)
    slt at, a3, a0
    beql at, zero, L00104F14
    addiu t1, t1, 0x1
    addu a2, t0, t1
    sll a0, a3, 2
    sll a2, a2, 3
    addu a2, a1, a2
    addu a0, a2, a0
    lwc1 $f0, 0x810(a0)
    c.le.s $f5, $f0
    bc1t L00104F10
    nop
    mov.s $f5, $f0
L00104F10:
    addiu t1, t1, 0x1
L00104F14:
    sltiu a0, t1, 0x4
    bnel a0, zero, L00104ECC
    sll t0, t1, 2
    addiu v0, v0, 0x1
    slti a0, v0, 0x14
    bnel a0, zero, L00104F38
    daddu t3, zero, zero
    b L00104FA4
    daddu v0, t2, zero
L00104F38:
    sll t1, t3, 2
L00104F3C:
    addu a2, t1, sp
    addu a0, a1, t1
    addiu t0, a2, 0xC0
    lw a0, 0x8B0(a0)
    lw a3, 0x0(t0)
    slt at, a3, a0
    beql at, zero, L00104F8C
    addiu t3, t3, 0x1
    addu a2, t1, t3
    sll a0, a3, 2
    sll a2, a2, 3
    addu a2, a1, a2
    addu a0, a2, a0
    lwc1 $f0, 0x810(a0)
    c.lt.s $f5, $f0
    bc1t L00104F88
    nop
    addiu a0, a3, 0x1
    sw a0, 0x0(t0)
L00104F88:
    addiu t3, t3, 0x1
L00104F8C:
    sltiu a0, t3, 0x4
    bnel a0, zero, L00104F3C
    sll t1, t3, 2
L00104F98:
    c.lt.s $f5, $f1
    bc1tl L00104EC4
    mov.s $f5, $f1
L00104FA4:
    addiu a0, v0, 0x1
    sll v0, v1, 2
    addu v0, v0, sp
    addiu v1, v1, 0x1
    sw a0, 0x150(v0)
L00104FB8:
    slt v0, v1, s3
    bnel v0, zero, L00104E9C
    lwc1 $f4, 0xA0(sp)
    lui v0, 0x76
    daddu v1, zero, zero
    ld a0, -0x6140(v0)
    addiu t2, zero, 0x13
    mtc1 zero, $f2
    lui v0, 0x76
    sd a0, 0x1D0(sp)
    lwc1 $f0, -0x6138(v0)
    lui v0, 0x3F80
    mtc1 v0, $f1
    b L00105108
    swc1 $f0, 0x1D8(sp)
L00104FF4:
    daddu v0, zero, zero
    lwc1 $f3, 0x1D4(sp)
    lwc1 $f0, 0x1D8(sp)
    swc1 $f4, 0x1E0(sp)
    swc1 $f3, 0x1E4(sp)
    mov.s $f5, $f2
    b L001050E8
    swc1 $f0, 0x1E8(sp)
L00105014:
    daddu t1, zero, zero
    sll t0, t1, 2
L0010501C:
    addu a2, t0, sp
    addu a0, a1, t0
    lw a3, 0x1E0(a2)
    lw a0, 0xA3C(a0)
    slt at, a3, a0
    beql at, zero, L00105064
    addiu t1, t1, 0x1
    addu a2, t0, t1
    sll a0, a3, 2
    sll a2, a2, 3
    addu a2, a1, a2
    addu a0, a2, a0
    lwc1 $f0, 0x9C4(a0)
    c.le.s $f5, $f0
    bc1t L00105060
    nop
    mov.s $f5, $f0
L00105060:
    addiu t1, t1, 0x1
L00105064:
    sltiu a0, t1, 0x3
    bnel a0, zero, L0010501C
    sll t0, t1, 2
    addiu v0, v0, 0x1
    slti a0, v0, 0x14
    bnel a0, zero, L00105088
    daddu t3, zero, zero
    b L001050F4
    daddu v0, t2, zero
L00105088:
    sll t1, t3, 2
L0010508C:
    addu a2, t1, sp
    addu a0, a1, t1
    addiu t0, a2, 0x1E0
    lw a0, 0xA3C(a0)
    lw a3, 0x0(t0)
    slt at, a3, a0
    beql at, zero, L001050DC
    addiu t3, t3, 0x1
    addu a2, t1, t3
    sll a0, a3, 2
    sll a2, a2, 3
    addu a2, a1, a2
    addu a0, a2, a0
    lwc1 $f0, 0x9C4(a0)
    c.lt.s $f5, $f0
    bc1t L001050D8
    nop
    addiu a0, a3, 0x1
    sw a0, 0x0(t0)
L001050D8:
    addiu t3, t3, 0x1
L001050DC:
    sltiu a0, t3, 0x3
    bnel a0, zero, L0010508C
    sll t1, t3, 2
L001050E8:
    c.lt.s $f5, $f1
    bc1tl L00105014
    mov.s $f5, $f1
L001050F4:
    addiu a0, v0, 0x1
    sll v0, v1, 2
    addu v0, v0, sp
    addiu v1, v1, 0x1
    sw a0, 0xD0(v0)
L00105108:
    slt v0, v1, s3
    bnel v0, zero, L00104FF4
    lwc1 $f4, 0x1D0(sp)
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, -0x6130(v0)
    lwc1 $f2, -0x612C(v1)
    lui v0, 0x76
    swc1 $f0, 0xB0(sp)
    lui v1, 0x76
    lwc1 $f1, -0x6128(v0)
    swc1 $f2, 0xB4(sp)
    lwc1 $f0, -0x6124(v1)
    swc1 $f1, 0xB8(sp)
    daddu v0, zero, zero
    mtc1 zero, $f2
    lui v1, 0x3F80
    mtc1 v1, $f1
    b L0010522C
    swc1 $f0, 0xBC(sp)
L00105158:
    daddu t0, zero, zero
    sll a3, t0, 2
L00105160:
    addu a0, a3, sp
    addu v1, a1, a3
    lw a2, 0xB0(a0)
    lw v1, 0x608(v1)
    slt at, a2, v1
    beql at, zero, L001051A8
    addiu t0, t0, 0x1
    addu a0, a3, t0
    sll v1, a2, 2
    sll a0, a0, 3
    addu a0, a1, a0
    addu v1, a0, v1
    lwc1 $f0, 0x568(v1)
    c.le.s $f2, $f0
    bc1t L001051A4
    nop
    mov.s $f2, $f0
L001051A4:
    addiu t0, t0, 0x1
L001051A8:
    sltiu v1, t0, 0x4
    bnel v1, zero, L00105160
    sll a3, t0, 2
    addiu v0, v0, 0x1
    slti v1, v0, 0x14
    bnel v1, zero, L001051CC
    daddu t1, zero, zero
    b L00105238
    addiu v0, zero, 0x13
L001051CC:
    sll t0, t1, 2
L001051D0:
    addu a0, t0, sp
    addu v1, a1, t0
    addiu a3, a0, 0xB0
    lw v1, 0x608(v1)
    lw a2, 0x0(a3)
    slt at, a2, v1
    beql at, zero, L00105220
    addiu t1, t1, 0x1
    addu a0, t0, t1
    sll v1, a2, 2
    sll a0, a0, 3
    addu a0, a1, a0
    addu v1, a0, v1
    lwc1 $f0, 0x568(v1)
    c.lt.s $f2, $f0
    bc1t L0010521C
    nop
    addiu v1, a2, 0x1
    sw v1, 0x0(a3)
L0010521C:
    addiu t1, t1, 0x1
L00105220:
    sltiu v1, t1, 0x4
    bnel v1, zero, L001051D0
    sll t0, t1, 2
L0010522C:
    c.lt.s $f2, $f1
    bc1tl L00105158
    mov.s $f2, $f1
L00105238:
    lw a1, 0xBD8(a1)
    addiu a2, v0, 0x1
    sll s2, s3, 6
    sll s1, s3, 4
    sll s0, s3, 2
    daddu v1, zero, zero
    b L0010526C
    daddu a0, zero, zero
L00105258:
    addu v0, v0, sp
    addiu a0, a0, 0x1
    lw v0, 0x150(v0)
    sll v0, v0, 6
    addu v1, v1, v0
L0010526C:
    sltu v0, a0, s3
    bnel v0, zero, L00105258
    sll v0, a0, 2
    sll s6, s3, 4
    sll s7, s3, 2
    daddu v0, zero, zero
    b L001052A0
    daddu a3, zero, zero
L0010528C:
    addu a0, a0, sp
    addiu a3, a3, 0x1
    lw a0, 0xD0(a0)
    sll a0, a0, 6
    addu v0, v0, a0
L001052A0:
    sltu a0, a3, s3
    bnel a0, zero, L0010528C
    sll a0, a3, 2
    sll a0, a1, 6
    sll fp, a2, 6
    addu a1, s1, s0
    addu a1, a1, s6
    addu a1, a1, s7
    sll a1, a1, 1
    addu a1, a1, s2
    addu v1, a1, v1
    addu v0, v1, v0
    addu v0, v0, fp
    jal func_00108500
    addu a0, v0, a0
    daddu s4, v0, zero
    bnel s4, zero, L001052F0
    addu v0, s4, s2
    b L001053BC
    sw zero, 0x148(s5)
L001052F0:
    sw s4, 0x124(s5)
    sw v0, 0x64(s5)
    addu v1, v0, s1
    addu v0, v1, s1
    sw v1, 0x68(s5)
    sw v0, 0x6C(s5)
    addu v1, v0, s0
    addu v0, v1, s0
    sw v1, 0x70(s5)
    b L0010533C
    daddu a2, zero, zero
L0010531C:
    lw a0, 0x70(s5)
    addu v1, a1, sp
    addiu a2, a2, 0x1
    lw v1, 0x150(v1)
    addu a0, a0, a1
    sw v0, 0x0(a0)
    sll v1, v1, 6
    addu v0, v0, v1
L0010533C:
    sltu v1, a2, s3
    bnel v1, zero, L0010531C
    sll a1, a2, 2
    sw v0, 0x74(s5)
    addu v1, v0, s6
    addu v0, v1, s6
    sw v1, 0x78(s5)
    sw v0, 0x7C(s5)
    addu v1, v0, s7
    addu v0, v1, s7
    sw v1, 0x80(s5)
    b L00105390
    daddu a2, zero, zero
L00105370:
    lw a0, 0x80(s5)
    addu v1, a1, sp
    addiu a2, a2, 0x1
    lw v1, 0xD0(v1)
    addu a0, a0, a1
    sw v0, 0x0(a0)
    sll v1, v1, 6
    addu v0, v0, v1
L00105390:
    sltu v1, a2, s3
    bnel v1, zero, L00105370
    sll a1, a2, 2
    addu v1, v0, fp
    sw v0, 0xB4(s5)
    sw v1, 0x110(s5)
    daddu a2, s2, zero
    lw a0, 0x124(s5)
    jal func_0067ECC8
    daddu a1, zero, zero
    sw s4, 0x148(s5)
L001053BC:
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
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

