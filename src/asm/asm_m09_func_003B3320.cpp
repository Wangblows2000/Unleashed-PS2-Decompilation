/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DD520(void);
extern "C" void func_000DD560(void);
extern "C" void func_000DD5C0(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD090(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FD9C0(void);
extern "C" void func_001EE080(void);
extern "C" void func_001EE090(void);
extern "C" void func_001EE0A0(void);
extern "C" void func_001EE170(void);
extern "C" void func_00364F90(void);
extern "C" void func_003653E0(void);
extern "C" void func_003673F0(void);
extern "C" void func_003B74E0(void);
extern "C" void func_003B7830(void);
extern "C" void TItemGet_Construct(void);
extern "C" void func_00450540(void);
extern "C" void func_004505F0(void);
extern "C" void func_00450640(void);
extern "C" void func_004506B0(void);
extern "C" void func_00450720(void);
extern "C" void func_00450750(void);
extern "C" void func_004673E0(void);
extern "C" void func_00467430(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_003B3320(void) {
    addiu sp, sp, -0xC0
    lbu v0, -0x4AE0(gp)
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v0, L003B33E8
    daddu s1, a0, zero
    lw v0, -0x52B0(gp)
    bnel v0, zero, L003B339C
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L003B338C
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
    addiu a2, a2, 0xF80
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003B338C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L003B339C:
    jal func_000E19A0
    nop
    lw v0, 0x8(v0)
    andi v0, v0, 0x2000
    beql v0, zero, L003B3408
    lw a0, -0x5028(gp)
    b L003B33D0
    daddu s0, zero, zero
    lw a1, -0x62CC(gp)
L003B33C0:
    lw a2, -0x4ADC(gp)
    jal func_001EE0A0
    lw a0, -0x5028(gp)
    addiu s0, s0, 0x1
L003B33D0:
    lw v0, -0x62D0(gp)
    sltu v0, s0, v0
    bnel v0, zero, L003B33C0
    lw a1, -0x62CC(gp)
    b L003B3404
    nop
L003B33E8:
    jal func_00364F90
    nop
    jal func_003653E0
    daddu a0, v0, zero
    addiu v1, zero, 0x3
    bnel v0, v1, L003B398C
    ld ra, 0x40(sp)
L003B3404:
    lw a0, -0x5028(gp)
L003B3408:
    jal func_001EE080
    nop
    daddu s0, v0, zero
    bgtzl s0, L003B3438
    lbu a1, 0x24(s1)
    addiu a0, s1, 0x24
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x1
    b L003B3988
    nop
    lbu a1, 0x24(s1)
L003B3438:
    addiu v1, zero, 0x28
    beql a1, v1, L003B390C
    lw a0, 0x28(s1)
    addiu a0, zero, 0x1E
    beql a1, a0, L003B37E0
    addiu a0, zero, 0x114
    addiu v1, zero, 0x15
    beql a1, v1, L003B3760
    lw s3, 0x318(s1)
    addiu v1, zero, 0x14
    beq a1, v1, L003B365C
    nop
    addiu v1, zero, 0x10
    beql a1, v1, L003B3614
    addiu a0, s1, 0x76C
    addiu v1, zero, 0xF
    beq a1, v1, L003B35E4
    nop
    addiu v1, zero, 0xB
    beql a1, v1, L003B3584
    addiu a0, s1, 0x294
    addiu v1, zero, 0xA
    beql a1, v1, L003B34F0
    addiu a0, s1, 0x294
    addiu v1, zero, 0x1
    beql a1, v1, L003B34D0
    daddu a0, s1, zero
    beql a1, zero, L003B34B8
    daddu a0, s1, zero
    b L003B3988
    nop
    daddu a0, s1, zero
L003B34B8:
    jal func_004673E0
    nop
    addiu v1, zero, 0x1
    b L003B3988
    sb v1, 0x24(s1)
    daddu a0, s1, zero
L003B34D0:
    jal func_00467430
    nop
    beqz v0, L003B3988
    nop
    addiu v1, zero, 0xA
    b L003B3988
    sb v1, 0x24(s1)
    addiu a0, s1, 0x294
L003B34F0:
    jal func_000FD610
    nop
    beql v0, zero, L003B353C
    daddu v1, zero, zero
    jal func_000FD720
    addiu a0, s1, 0x294
    beqz v0, L003B3538
    nop
    jal func_000FD610
    addiu a0, s1, 0x268
    beqz v0, L003B3538
    nop
    jal func_000FD720
    addiu a0, s1, 0x268
    beqz v0, L003B3538
    nop
    b L003B353C
    daddiu v1, zero, 0x1
L003B3538:
    daddu v1, zero, zero
L003B353C:
    bnel v1, zero, L003B3578
    addiu v1, zero, 0xB
    addiu a0, s1, 0x294
    addiu a1, zero, 0xF
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, s1, 0x268
    addiu a1, zero, 0x1E
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v1, zero, 0xB
L003B3578:
    b L003B3988
    sb v1, 0x24(s1)
    addiu a0, s1, 0x294
L003B3584:
    jal func_000FD610
    nop
    beql v0, zero, L003B35D0
    daddu v1, zero, zero
    jal func_000FD720
    addiu a0, s1, 0x294
    beqz v0, L003B35CC
    nop
    jal func_000FD610
    addiu a0, s1, 0x268
    beqz v0, L003B35CC
    nop
    jal func_000FD720
    addiu a0, s1, 0x268
    beqz v0, L003B35CC
    nop
    b L003B35D0
    daddiu v1, zero, 0x1
L003B35CC:
    daddu v1, zero, zero
L003B35D0:
    beqz v1, L003B3988
    nop
    addiu v1, zero, 0xF
    b L003B3988
    sb v1, 0x24(s1)
L003B35E4:
    jal func_000DD5C0
    nop
    addiu a0, s1, 0x76C
    addiu a1, zero, 0xB27
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v1, zero, 0x10
    b L003B3988
    sb v1, 0x24(s1)
    addiu a0, s1, 0x76C
L003B3614:
    jal func_000FD610
    nop
    beqz v0, L003B3988
    nop
    jal func_000FD720
    addiu a0, s1, 0x76C
    beqz v0, L003B3988
    nop
    addiu a0, s1, 0x76C
    jal func_000FD9C0
    daddu a1, zero, zero
    jal func_000DD520
    daddu a0, v0, zero
    jal func_000FD190
    addiu a0, s1, 0x76C
    addiu v1, zero, 0x14
    b L003B3988
    sb v1, 0x24(s1)
L003B365C:
    lui a3, 0x76
    addiu a2, sp, 0x80
    addiu a3, a3, 0x1960
    addiu a1, zero, 0x6
L003B366C:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    sw v1, 0x4(a2)
    addiu a3, a3, 0x8
    bgtz a1, L003B366C
    addiu a2, a2, 0x8
    b L003B36DC
    daddu s2, zero, zero
L003B3694:
    jal func_000FD090
    addiu a0, sp, 0x50
    lw a1, 0x314(s1)
    addiu a0, s1, 0x310
    lw v0, 0x318(s1)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x50
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 1
    addu v1, v1, a1
    sll v1, v1, 2
    jal func_003B7830
    addu a1, v0, v1
    addiu a0, sp, 0x50
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L003B36DC:
    sltu v1, s2, s0
    bnez v1, L003B3694
    nop
    lw s3, 0x318(s1)
    b L003B3744
    daddu s2, zero, zero
    lw a0, -0x5028(gp)
L003B36F8:
    jal func_001EE090
    daddu a1, s2, zero
    lhu a0, 0x0(v0)
    addiu v1, zero, 0xB
    beql a0, v1, L003B3738
    dsll32 v1, s3, 0
    sll v0, a0, 2
    addiu a2, zero, 0x9
    addu v0, v0, sp
    dsll32 a0, s3, 0
    lw a1, 0x80(v0)
    dsra32 a0, a0, 0
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    dsll32 v1, s3, 0
L003B3738:
    addiu s2, s2, 0x1
    dsra32 v1, v1, 0
    addiu s3, v1, 0x2C
L003B3744:
    sltu v1, s2, s0
    bnel v1, zero, L003B36F8
    lw a0, -0x5028(gp)
    addiu v1, zero, 0x15
    b L003B3988
    sb v1, 0x24(s1)
    lw s3, 0x318(s1)
L003B3760:
    b L003B37C4
    daddu s2, zero, zero
    lw a0, -0x5028(gp)
L003B376C:
    jal func_001EE090
    daddu a1, s2, zero
    lhu a0, 0x0(v0)
    addiu v1, zero, 0xB
    beql a0, v1, L003B37B8
    dsll32 v1, s3, 0
    dsll32 a0, s3, 0
    jal func_000FD610
    dsra32 a0, a0, 0
    beqz v0, L003B3988
    nop
    dsll32 a0, s3, 0
    jal func_000FD720
    dsra32 a0, a0, 0
    bnez v0, L003B37B4
    nop
    b L003B3988
    nop
L003B37B4:
    dsll32 v1, s3, 0
L003B37B8:
    addiu s2, s2, 0x1
    dsra32 v1, v1, 0
    addiu s3, v1, 0x2C
L003B37C4:
    sltu v1, s2, s0
    bnel v1, zero, L003B376C
    lw a0, -0x5028(gp)
    addiu v1, zero, 0x1E
    b L003B3988
    sb v1, 0x24(s1)
    addiu a0, zero, 0x114
L003B37E0:
    jal func_000D6BD0
    nop
    beqz v0, L003B3860
    daddu s2, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L003B3848
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L003B3838
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0xF90
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L003B3838:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L003B3848:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s2, zero
    jal TItemGet_Construct
    daddu a1, v0, zero
    daddu s2, v0, zero
L003B3860:
    daddu a0, s2, zero
    addiu a1, s1, 0x37C
    jal func_00450640
    sw s2, 0x28(s1)
    lw a0, 0x28(s1)
    jal func_004506B0
    addiu a1, s1, 0x294
    lw a0, 0x28(s1)
    jal func_00450720
    addiu a1, s1, 0x268
    lw a0, 0x28(s1)
    jal func_00450540
    daddu a1, s0, zero
    b L003B38F0
    daddu s2, zero, zero
    lw a0, -0x5028(gp)
L003B38A0:
    jal func_001EE090
    daddu a1, s2, zero
    lhu a2, 0x0(v0)
    daddu s3, v0, zero
    lhu a3, 0x2(v0)
    lw a0, 0x28(s1)
    jal func_004505F0
    daddu a1, s2, zero
    lhu a0, 0x0(s3)
    addiu v1, zero, 0xB
    beql a0, v1, L003B38F0
    addiu s2, s2, 0x1
    addiu a0, s1, 0x310
    jal func_003B74E0
    daddu a1, s2, zero
    lw a0, 0x28(s1)
    daddu a1, s2, zero
    jal func_00450750
    daddu a2, v0, zero
    addiu s2, s2, 0x1
L003B38F0:
    sltu v1, s2, s0
    bnel v1, zero, L003B38A0
    lw a0, -0x5028(gp)
    addiu v1, zero, 0x28
    b L003B3988
    sb v1, 0x24(s1)
    lw a0, 0x28(s1)
L003B390C:
    lbu v1, 0x8C(a0)
    beqz v1, L003B3988
    nop
    beql a0, zero, L003B3934
    lw s1, 0x318(s1)
    lhu v0, 0x4(a0)
    ori v0, v0, 0x1
    sh v0, 0x4(a0)
    sw zero, 0x28(s1)
    lw s1, 0x318(s1)
L003B3934:
    b L003B3958
    daddu s2, zero, zero
    dsll32 a0, s1, 0
L003B3940:
    jal func_000FD190
    dsra32 a0, a0, 0
    dsll32 v0, s1, 0
    addiu s2, s2, 0x1
    dsra32 v0, v0, 0
    addiu s1, v0, 0x2C
L003B3958:
    sltu v0, s2, s0
    bnel v0, zero, L003B3940
    dsll32 a0, s1, 0
    jal func_000DD560
    nop
    jal func_001EE170
    lw a0, -0x5028(gp)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_003673F0
    addiu a1, zero, 0x2
L003B3988:
    ld ra, 0x40(sp)
L003B398C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

