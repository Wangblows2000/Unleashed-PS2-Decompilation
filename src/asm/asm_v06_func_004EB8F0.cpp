/* ASM FALLBACK: C reached 131/195 but the final static member-pointer copy addressing was not reproduced */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_0029DDC0(void);
extern "C" void func_00364F90(void);
extern "C" void func_00368A80(void);
extern "C" void func_00368AF0(void);
extern "C" void func_004E7920(void);
extern "C" void func_004E7B50(void);
extern "C" void WorldMap_GetFlagPosition(void);
#pragma schedule off
extern "C" asm void func_004EB8F0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, zero, zero
    sq s0, 0x0(sp)
    daddu s1, zero, zero
L004EB914:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368A80
    daddu a1, s1, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L004EBB48
    addiu s1, s1, 0x1
    sll v0, s1, 3
    lui a3, 0x81
    subu v0, v0, s1
    addiu t0, zero, 0x1
    sll v0, v0, 4
    addiu a0, sp, 0xA0
    addu v0, s3, v0
    addiu a3, a3, 0x4920
    sb t0, 0x80(v0)
    addiu s0, v0, 0x30
    lw a2, 0x38(v0)
    jal func_002194A0
    addiu a1, s0, 0x58
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0x98
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368AF0
    daddu a1, s1, zero
    andi v0, v0, 0xFFFF
    andi v0, v0, 0x38
    beql v0, zero, L004EBA18
    addiu a0, sp, 0x60
    addiu v0, zero, 0x2
    lui a3, 0x81
    sb v0, 0x50(s0)
    addiu a0, sp, 0x90
    lw a2, 0xC(s0)
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    addiu a0, sp, 0x60
L004EBA18:
    daddu a1, s3, zero
    daddu a2, s1, zero
    jal WorldMap_GetFlagPosition
    daddu a3, zero, zero
    addiu a0, sp, 0x50
    addiu a1, s0, 0x20
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a1, sp, 0xB8
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    lwc1 $f0, 0x20(s0)
    lui v0, 0x88
    lw a3, -0x3CDC(v0)
    swc1 $f0, 0xA8(sp)
    lwc1 $f0, 0x24(s0)
    lui v0, 0x88
    lw t0, -0x3CD8(v0)
    swc1 $f0, 0xAC(sp)
    lwc1 $f0, 0x28(s0)
    swc1 $f0, 0xB0(sp)
    lw v0, 0x530(s3)
    lw a0, 0xDC(v0)
    jal func_0029DDC0
    addiu a2, sp, 0xA8
    lwc1 $f3, 0x4E8(s3)
    lwc1 $f2, -0x777C(gp)
    lwc1 $f1, -0x7D94(gp)
    sub.s $f2, $f2, $f3
    add.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L004EBAAC
    lw a2, 0x8(s0)
    b L004EBB44
    addiu s2, s2, 0x1
L004EBAAC:
    lui a3, 0x81
    addiu a0, sp, 0x88
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0x80
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw a2, 0xC(s0)
    lui a3, 0x81
    addiu a0, sp, 0x78
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
L004EBB44:
    addiu s1, s1, 0x1
L004EBB48:
    slti v0, s1, 0x8
    bnez v0, L004EB914
    nop
    sw s2, 0x678(s3)
    addiu v0, zero, -0x1
    sw zero, 0x674(s3)
    daddu a0, s3, zero
    jal func_004E7920
    sw v0, 0x8(s3)
    daddu a0, s3, zero
    jal func_004E7B50
    daddu a1, zero, zero
    beql s2, zero, L004EBBA8
    lwc1 $f2, 0x7C4(s3)
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f2, 0x7E40(v1)
    lwc1 $f1, 0x7E44(a0)
    lui v1, 0x76
    lwc1 $f0, 0x7E48(v1)
    swc1 $f2, 0x7B8(s3)
    swc1 $f1, 0x7BC(s3)
    b L004EBBE0
    swc1 $f0, 0x7C0(s3)
L004EBBA8:
    lui a0, 0x8A
    lwc1 $f1, 0x7C8(s3)
    addiu a0, a0, 0x4618
    lwc1 $f0, 0x7CC(s3)
    lui v1, 0x8A
    swc1 $f2, 0x7B8(s3)
    swc1 $f1, 0x7BC(s3)
    swc1 $f0, 0x7C0(s3)
    lwc1 $f2, 0x4618(v1)
    lwc1 $f1, 0x4(a0)
    lwc1 $f0, 0x8(a0)
    swc1 $f2, 0x7C4(s3)
    swc1 $f1, 0x7C8(s3)
    swc1 $f0, 0x7CC(s3)
L004EBBE0:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

