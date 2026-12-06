/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void HeapStack_Push(void);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216E70(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00217530(void);
extern "C" void func_00217920(void);
extern "C" void func_00218430(void);
extern "C" void func_00218A10(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_002C5C30(void);
extern "C" void func_003400B0(void);
extern "C" void func_00340820(void);
extern "C" void func_003432D0(void);
extern "C" void func_00344200(void);
extern "C" void func_003444B0(void);
extern "C" void func_003457F0(void);
extern "C" void func_00345A40(void);
extern "C" void func_00364F90(void);
extern "C" void func_00368620(void);
extern "C" void func_00368A80(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E590(void);
extern "C" void func_0046B420(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_005396D0(void);
extern "C" void __construct_array(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0046CC50(void) {
    addiu sp, sp, -0x180
    lui v0, 0x76
    sd ra, 0x40(sp)
    lui v1, 0x76
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lwc1 $f2, 0x6198(v0)
    daddu s0, zero, zero
    lwc1 $f1, 0x619C(v1)
    lui v0, 0x76
    lwc1 $f0, 0x61A0(v0)
    swc1 $f2, 0x170(sp)
    swc1 $f1, 0x174(sp)
    b L0046CCE4
    swc1 $f0, 0x178(sp)
L0046CC98:
    addiu a0, s3, 0x24C
    jal func_00217530
    addiu a1, a1, -0x3370
    beql v0, zero, L0046CCE4
    addiu s0, s0, 0x1
    lw a3, 0x170(sp)
    lui a2, 0x80
    addiu a0, sp, 0x128
    addiu a1, s3, 0x24C
    addiu a2, a2, -0x3370
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
    addiu s0, s0, 0x1
L0046CCE4:
    sll v0, s0, 2
    addu v0, v0, sp
    lw a2, 0x170(v0)
    bnel a2, zero, L0046CC98
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x24C
    addiu a1, a1, -0x3370
    jal func_00217530
    addiu a2, a2, -0x3230
    beql v0, zero, L0046DA00
    sw zero, 0x74(s3)
    lbu a0, 0x2C(s3)
    addiu v0, zero, -0x41
    daddiu v1, zero, 0x40
    and v0, a0, v0
    or v0, v0, v1
    jal func_00364F90
    sb v0, 0x2C(s3)
    daddu a0, v0, zero
    jal func_00368A80
    addiu a1, zero, 0x3
    addiu v1, zero, 0x2
    beql v0, v1, L0046CD5C
    lw a0, 0x588(s3)
    lbu v1, -0x47AC(gp)
    beql v1, zero, L0046CD74
    lw a0, 0x74(s3)
    lw a0, 0x588(s3)
L0046CD5C:
    jal func_003432D0
    nop
    jal func_0046B420
    daddu a0, s3, zero
    b L0046DA04
    ld ra, 0x40(sp)
L0046CD74:
    addiu a1, zero, 0x3E7
    beq a0, a1, L0046D9BC
    nop
    addiu v1, zero, 0x20
    beql a0, v1, L0046D8F0
    lw a0, 0x7C(s3)
    addiu v1, zero, 0x1F
    beql a0, v1, L0046D8AC
    lw s0, 0x7C(s3)
    addiu v1, zero, 0x1E
    beql a0, v1, L0046D768
    lw s0, 0x7C(s3)
    addiu v1, zero, 0x16
    beql a0, v1, L0046D704
    lui v0, 0x76
    addiu v1, zero, 0x15
    beql a0, v1, L0046D464
    lw v0, -0x52B0(gp)
    addiu v1, zero, 0x14
    beql a0, v1, L0046D2A4
    lw v0, 0x7C(s3)
    addiu v1, zero, 0xB
    beql a0, v1, L0046D160
    lw s0, 0x7C(s3)
    addiu v1, zero, 0xA
    beql a0, v1, L0046CFE8
    lw s0, 0x7C(s3)
    addiu v1, zero, 0x6F
    beql a0, v1, L0046CF70
    lw v0, 0x7C(s3)
    addiu v1, zero, 0x6E
    beql a0, v1, L0046CF48
    lw v0, 0x7C(s3)
    addiu v1, zero, 0x65
    beql a0, v1, L0046CEB0
    lw v0, 0x7C(s3)
    addiu v1, zero, 0x64
    beql a0, v1, L0046CE88
    lw v0, 0x7C(s3)
    beql a0, zero, L0046CE20
    lw v0, 0x7C(s3)
    b L0046DA00
    nop
L0046CE20:
    bnel v0, zero, L0046CE80
    addiu v0, zero, 0x64
    jal func_000D6BD0
    addiu a0, zero, 0x78
    beqz v0, L0046CE78
    daddu s0, v0, zero
    lui a1, 0x21
    lui a2, 0x21
    daddu a0, s0, zero
    addiu a1, a1, 0x6C70
    addiu a2, a2, 0x6D00
    addiu a3, zero, 0x18
    jal __construct_array
    addiu t0, zero, 0x1
    lui a1, 0x10
    lui a2, 0x10
    addiu a0, s0, 0x18
    addiu a1, a1, -0x2F70
    addiu a2, a2, -0x2F40
    addiu a3, zero, 0x2C
    jal __construct_array
    addiu t0, zero, 0x2
L0046CE78:
    sw s0, 0x7C(s3)
    addiu v0, zero, 0x64
L0046CE80:
    sw v0, 0x74(s3)
    lw v0, 0x7C(s3)
L0046CE88:
    addiu a1, zero, 0x749
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x18
    lw v0, 0x74(s3)
    addiu v0, v0, 0x1
    sw v0, 0x74(s3)
    lw v0, 0x7C(s3)
L0046CEB0:
    addiu s2, v0, 0x18
    jal func_000FD610
    daddu a0, s2, zero
    beqz v0, L0046DA00
    nop
    jal func_000FD720
    daddu a0, s2, zero
    beqz v0, L0046DA00
    nop
    lw s0, 0xC(s3)
    lw s1, 0x7C(s3)
    jal HeapStack_Push
    addiu a0, zero, 0x6
    daddu a0, s0, zero
    jal LoadNcpFilesFromArchive
    daddu a1, s2, zero
    jal HeapStack_Pop
    nop
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00222FE0
    addiu a1, a1, -0x3150
    daddu a1, v0, zero
    jal func_00216E00
    daddu a0, s1, zero
    jal func_00216F00
    daddu a0, s1, zero
    jal func_00217140
    daddu a0, s1, zero
    jal func_00217220
    daddu a0, s1, zero
    jal func_00218430
    daddu a0, s1, zero
    jal func_000FD190
    daddu a0, s2, zero
    addiu v1, zero, 0x6E
    b L0046DA00
    sw v1, 0x74(s3)
L0046CF48:
    addiu a1, zero, 0x19
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x44
    lw v0, 0x74(s3)
    addiu v0, v0, 0x1
    sw v0, 0x74(s3)
    lw v0, 0x7C(s3)
L0046CF70:
    addiu s0, v0, 0x44
    jal func_000FD610
    daddu a0, s0, zero
    beqz v0, L0046DA00
    nop
    jal func_000FD720
    daddu a0, s0, zero
    beqz v0, L0046DA00
    nop
    lw v0, 0x264(s3)
    bnel v0, zero, L0046CFD4
    lw a0, 0x264(s3)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L0046CFC0
    sw v0, 0x264(s3)
    lw a1, 0x0(s3)
    jal func_003457F0
    daddu a0, v0, zero
    sw v0, 0x264(s3)
L0046CFC0:
    addiu v1, zero, 0x1
    sb v1, 0x94(v0)
    addiu v1, zero, 0x3EA
    sw v1, 0xA4(v0)
    lw a0, 0x264(s3)
L0046CFD4:
    jal func_00345A40
    daddu a1, s0, zero
    addiu v1, zero, 0xA
    b L0046DA00
    sw v1, 0x74(s3)
L0046CFE8:
    lui a1, 0x80
    addiu a1, a1, -0x3140
    jal func_00217920
    daddu a0, s0, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x120
    daddu a1, s0, zero
    addiu a2, a2, -0x3140
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00217920
    addiu a1, a1, -0x3130
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x118
    daddu a1, s0, zero
    addiu a2, a2, -0x3130
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00217920
    addiu a1, a1, -0x3120
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x110
    daddu a1, s0, zero
    addiu a2, a2, -0x3120
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00217920
    addiu a1, a1, -0x3170
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x108
    daddu a1, s0, zero
    addiu a2, a2, -0x3170
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00217920
    addiu a1, a1, -0x3160
    lui a2, 0x80
    lui a3, 0x80
    daddu a1, s0, zero
    addiu a0, sp, 0x100
    addiu a2, a2, -0x3160
    addiu a3, a3, -0x3458
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    lw v1, 0x74(s3)
    addiu v1, v1, 0x1
    b L0046DA00
    sw v1, 0x74(s3)
L0046D160:
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x3120
    addiu a2, a2, -0x3458
    jal func_00217530
    daddu a0, s0, zero
    beqz v0, L0046DA00
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xF8
    daddu a1, s0, zero
    addiu a2, a2, -0x3140
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xF0
    daddu a1, s0, zero
    addiu a2, a2, -0x3130
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xE8
    daddu a1, s0, zero
    addiu a2, a2, -0x3120
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    addiu a2, a2, -0x3170
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    lui a2, 0x80
    lui a3, 0x80
    daddu a1, s0, zero
    addiu a0, sp, 0xD8
    addiu a2, a2, -0x3160
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    addiu v1, zero, 0x14
    b L0046DA00
    sw v1, 0x74(s3)
L0046D2A4:
    addiu v1, zero, -0x1
    lui a2, 0x80
    addiu a0, sp, 0xC8
    sw v1, 0x70(v0)
    lw v0, 0x7C(s3)
    sw v1, 0x74(v0)
    lw a1, 0x7C(s3)
    jal func_00218A10
    addiu a2, a2, -0x3120
    jal func_002864C0
    addiu a0, sp, 0xC8
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0xC0
    jal func_00287870
    addiu a2, a2, -0x3110
    jal func_002864C0
    addiu a0, sp, 0xC0
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xD0
    lwc1 $f1, 0xD0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xD4(sp)
    addiu v0, v0, 0x380
    sw v0, 0xC0(sp)
    addiu a0, sp, 0xC0
    swc1 $f1, 0x168(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x16C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    lw a1, 0x7C(s3)
    lui a2, 0x80
    addiu a0, sp, 0xB0
    jal func_00218A10
    addiu a2, a2, -0x3120
    jal func_002864C0
    addiu a0, sp, 0xB0
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0xA8
    jal func_00287870
    addiu a2, a2, -0x3108
    jal func_002864C0
    addiu a0, sp, 0xA8
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xB8
    lwc1 $f1, 0xB8(sp)
    lui v0, 0x85
    lwc1 $f0, 0xBC(sp)
    addiu v0, v0, 0x380
    sw v0, 0xA8(sp)
    addiu a0, sp, 0xA8
    swc1 $f1, 0x160(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x164(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    lwc1 $f13, 0x16C(sp)
    addiu a2, zero, 0x1
    lwc1 $f0, 0x164(sp)
    lw a0, 0x264(s3)
    lwc1 $f1, 0x160(sp)
    daddu a1, zero, zero
    lwc1 $f12, 0x168(sp)
    addiu a3, zero, -0x1
    sub.s $f15, $f0, $f13
    daddu t0, a2, zero
    daddu t1, zero, zero
    jal func_00340820
    sub.s $f14, $f1, $f12
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0046D438
    lw a0, 0x264(s3)
    lw a0, 0x264(s3)
    lwc1 $f12, -0x5C44(gp)
    jal func_003444B0
    daddu a1, zero, zero
    lw a0, 0x264(s3)
    lwc1 $f12, -0x5C40(gp)
    jal func_00344200
    daddu a1, zero, zero
    b L0046D458
    lw v0, 0x74(s3)
L0046D438:
    lwc1 $f12, -0x5C3C(gp)
    jal func_003444B0
    daddu a1, zero, zero
    lw a0, 0x264(s3)
    lwc1 $f12, -0x5C38(gp)
    jal func_00344200
    daddu a1, zero, zero
    lw v0, 0x74(s3)
L0046D458:
    addiu v0, v0, 0x1
    sw v0, 0x74(s3)
    lw v0, -0x52B0(gp)
L0046D464:
    bnel v0, zero, L0046D4B8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0046D4A8
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7EB0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0046D4A8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0046D4B8:
    jal func_000E19A0
    nop
    lw v1, 0x7C(s3)
    daddu s0, v0, zero
    addiu v0, zero, -0x1
    lw a0, 0x70(v1)
    addiu a1, v1, 0x70
    bne a0, v0, L0046D4E0
    daddu s2, a0, zero
    addiu s2, zero, 0x1
L0046D4E0:
    lw v1, 0x8(s0)
    andi v0, v1, 0x40
    beql v0, zero, L0046D514
    andi v0, v1, 0x80
    addiu v0, zero, -0x1
    bnel s2, v0, L0046D504
    addiu v0, zero, 0x1
    b L0046D53C
    addiu s2, zero, 0x1
L0046D504:
    bnel s2, v0, L0046D540
    sw s2, 0x0(a1)
    b L0046D53C
    daddu s2, zero, zero
L0046D514:
    beqz v0, L0046D53C
    nop
    addiu v0, zero, -0x1
    bne s2, v0, L0046D530
    nop
    b L0046D53C
    addiu s2, zero, 0x1
L0046D530:
    bnez s2, L0046D53C
    nop
    addiu s2, zero, 0x1
L0046D53C:
    sw s2, 0x0(a1)
L0046D540:
    beql s2, a0, L0046D658
    lw v0, 0x8(s0)
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x61A8(v0)
    lw s1, 0x7C(s3)
    lwc1 $f1, 0x61AC(v1)
    lui v0, 0x76
    lwc1 $f0, 0x61B0(v0)
    swc1 $f2, 0x150(sp)
    swc1 $f1, 0x154(sp)
    bltz s2, L0046D618
    swc1 $f0, 0x158(sp)
    addiu v0, zero, -0x1
    beql a0, v0, L0046D5C0
    sll v0, s2, 2
    sll v0, a0, 2
    lui a3, 0x80
    addu v0, v0, sp
    addiu a0, sp, 0xA0
    lw a2, 0x150(v0)
    daddu a1, s1, zero
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    sll v0, s2, 2
L0046D5C0:
    lui a3, 0x80
    addu v0, v0, sp
    daddu a1, s1, zero
    lw a2, 0x150(v0)
    addiu a0, sp, 0x98
    addiu a3, a3, -0x3318
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lui v0, 0x8
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L0046D654
    nop
L0046D618:
    sll v0, a0, 2
    lui a3, 0x80
    addu v0, v0, sp
    daddu a1, s1, zero
    lw a2, 0x150(v0)
    addiu a0, sp, 0x90
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
L0046D654:
    lw v0, 0x8(s0)
L0046D658:
    andi v0, v0, 0x1
    beql v0, zero, L0046D6F4
    lw a0, 0x264(s3)
    bltz s2, L0046D6F0
    nop
    lui v0, 0x76
    sll v1, s2, 2
    lwc1 $f0, 0x61B8(v0)
    addu a2, v1, sp
    lui v1, 0x76
    lui a3, 0x80
    lwc1 $f1, 0x61BC(v1)
    lw a1, 0x7C(s3)
    swc1 $f0, 0x140(sp)
    lui v0, 0x76
    lwc1 $f0, 0x61C0(v0)
    addiu a0, sp, 0x88
    swc1 $f1, 0x144(sp)
    addiu a3, a3, -0x3230
    swc1 $f0, 0x148(sp)
    lw a2, 0x140(a2)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lui v0, 0x1
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw v0, 0x74(s3)
    addiu v0, v0, 0x1
    sw v0, 0x74(s3)
L0046D6F0:
    lw a0, 0x264(s3)
L0046D6F4:
    jal func_003400B0
    nop
    b L0046DA00
    nop
L0046D704:
    lui v1, 0x76
    lwc1 $f2, 0x61C8(v0)
    lui a2, 0x80
    lw a0, 0x7C(s3)
    lwc1 $f1, 0x61CC(v1)
    lui v0, 0x76
    lwc1 $f0, 0x61D0(v0)
    swc1 $f2, 0x130(sp)
    swc1 $f1, 0x134(sp)
    lw v0, 0x70(a0)
    swc1 $f0, 0x138(sp)
    sll v0, v0, 2
    addu v0, v0, sp
    lw a1, 0x130(v0)
    jal func_00217530
    addiu a2, a2, -0x3230
    beql v0, zero, L0046D758
    lw a0, 0x264(s3)
    addiu v0, zero, 0x1E
    sw v0, 0x74(s3)
    lw a0, 0x264(s3)
L0046D758:
    jal func_003400B0
    nop
    b L0046DA00
    nop
L0046D768:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x80
    addiu a2, a2, -0x3140
    addiu a3, a3, -0x3440
    addiu t0, zero, 0x1
    jal func_002194A0
    daddu a1, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x78
    daddu a1, s0, zero
    addiu a2, a2, -0x3130
    addiu a3, a3, -0x3440
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x70
    daddu a1, s0, zero
    addiu a2, a2, -0x3120
    addiu a3, a3, -0x3440
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x68
    daddu a1, s0, zero
    addiu a2, a2, -0x3170
    addiu a3, a3, -0x3440
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lui a2, 0x80
    lui a3, 0x80
    daddu a1, s0, zero
    addiu a0, sp, 0x60
    addiu a2, a2, -0x3160
    addiu a3, a3, -0x3440
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lw a0, 0x264(s3)
    beql a0, zero, L0046D8A0
    lw v1, 0x74(s3)
    lhu v1, 0x4(a0)
    ori v1, v1, 0x1
    sh v1, 0x4(a0)
    sw zero, 0x264(s3)
    lw v1, 0x74(s3)
L0046D8A0:
    addiu v1, v1, 0x1
    b L0046DA00
    sw v1, 0x74(s3)
L0046D8AC:
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x3130
    addiu a2, a2, -0x3440
    jal func_00217530
    daddu a0, s0, zero
    beqz v0, L0046DA00
    nop
    jal func_00216E70
    daddu a0, s0, zero
    lw v0, 0x7C(s3)
    jal func_000FD190
    addiu a0, v0, 0x44
    lw v1, 0x74(s3)
    addiu v1, v1, 0x1
    b L0046DA00
    sw v1, 0x74(s3)
L0046D8F0:
    addiu v1, zero, 0x1
    lw a0, 0x70(a0)
    beql a0, v1, L0046D90C
    andi v0, zero, 0x1
    beql a0, zero, L0046D964
    sw a1, 0x74(s3)
    andi v0, zero, 0x1
L0046D90C:
    lbu a2, 0x2C(s3)
    sll v1, v0, 6
    lui a3, 0x80
    addiu v0, zero, -0x41
    addiu a0, sp, 0x58
    and v0, a2, v0
    addiu a1, s3, 0x24C
    lui a2, 0x80
    or v0, v0, v1
    addiu a2, a2, -0x3370
    addiu a3, a3, -0x3278
    sb v0, 0x2C(s3)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    addiu v1, zero, -0x1
    sw v1, 0x74(s3)
L0046D964:
    lw s0, 0x7C(s3)
    beqz s0, L0046DA00
    nop
    beql s0, zero, L0046DA00
    sw zero, 0x7C(s3)
    lui a1, 0x10
    addiu a0, s0, 0x18
    addiu a1, a1, -0x2F40
    addiu a2, zero, 0x2C
    jal func_005396D0
    addiu a3, zero, 0x2
    lui a1, 0x21
    daddu a0, s0, zero
    addiu a1, a1, 0x6D00
    addiu a2, zero, 0x18
    jal func_005396D0
    addiu a3, zero, 0x1
    jal func_000D6BF0
    daddu a0, s0, zero
    sw zero, 0x7C(s3)
    b L0046DA00
    nop
L0046D9BC:
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E590
    addiu a1, zero, 0x2
    jal func_0040E580
    nop
    addiu v1, zero, 0x9
    jal func_00364F90
    sw v1, 0x4(v0)
    daddu a0, v0, zero
    jal func_00368620
    addiu a1, zero, 0x13
    addiu v0, zero, -0x1
    sw v0, 0x74(s3)
    jal func_003432D0
    lw a0, 0x588(s3)
L0046DA00:
    ld ra, 0x40(sp)
L0046DA04:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

