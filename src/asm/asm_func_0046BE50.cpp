/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367270(void);
extern "C" void func_0036D000(void);
extern "C" void func_003AEBA0(void);
extern "C" void func_00467AC0(void);
extern "C" void func_00467CF0(void);
extern "C" void func_00469D10(void);
extern "C" void func_00469E50(void);
extern "C" void UiCapTime_PlayAreaLaboAnim(void);
extern "C" void UiCapTime_PlayAreaEggAnim(void);
extern "C" void UiCapTime_PlayAreaEntAnim(void);
extern "C" void func_0046A360(void);
extern "C" void func_0046B630(void);
extern "C" void func_0046DA20(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0046BE50(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00364F90
    sq s0, 0x0(sp)
    daddu a0, v0, zero
    jal func_00367270
    daddu a1, zero, zero
    beql v0, zero, L0046C1E4
    ld ra, 0x40(sp)
    lw v0, 0x58(s2)
    addiu v1, zero, 0x5
    beql v0, v1, L0046BF7C
    daddu a0, s2, zero
    lbu v0, -0x47B0(gp)
    beqz v0, L0046BF78
    nop
    sw v1, 0x58(s2)
    jal func_00469D10
    daddu a0, s2, zero
    beql v0, zero, L0046BF70
    addiu v1, zero, 0xA
    jal func_0046A360
    daddu a0, s2, zero
    jal UiCapTime_PlayAreaEggAnim
    daddu a0, s2, zero
    jal UiCapTime_PlayAreaEntAnim
    daddu a0, s2, zero
    jal UiCapTime_PlayAreaLaboAnim
    daddu a0, s2, zero
    lui a1, 0x80
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, -0x3370
    lw v1, 0x58(s2)
    addiu v0, zero, 0x4
    bnel v1, v0, L0046BF30
    lui a3, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xB8
    addiu a1, s2, 0x24C
    addiu a2, sp, 0x50
    addiu a3, a3, -0x3318
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    b L0046BF64
    daddu a0, s2, zero
L0046BF30:
    addiu a0, sp, 0xB0
    addiu a1, s2, 0x24C
    addiu a2, sp, 0x50
    addiu a3, a3, -0x3278
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    daddu a0, s2, zero
L0046BF64:
    jal func_00469E50
    nop
    addiu v1, zero, 0xA
L0046BF70:
    b L0046C1E0
    sw v1, 0x4C(s2)
L0046BF78:
    daddu a0, s2, zero
L0046BF7C:
    jal func_0046DA20
    nop
    andi s0, v0, 0xFF
    jal func_0046B630
    daddu a0, s2, zero
    andi s0, s0, 0xFF
    bnel s0, zero, L0046C020
    lui v1, 0x76
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x5D20(v1)
    daddu s1, zero, zero
    lwc1 $f2, 0x5D24(v0)
    lui v1, 0x76
    swc1 $f0, 0x80(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5D28(v1)
    swc1 $f2, 0x84(sp)
    lwc1 $f0, 0x5D2C(v0)
    swc1 $f1, 0x88(sp)
    b L0046C004
    swc1 $f0, 0x8C(sp)
L0046BFD4:
    addiu a0, sp, 0xC8
    addiu a1, s2, 0x24C
    addiu a3, a3, -0x32E0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    addiu s1, s1, 0x1
L0046C004:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a2, 0x80(v0)
    bnel a2, zero, L0046BFD4
    lui a3, 0x80
    b L0046C09C
    lw v0, -0x5368(gp)
L0046C020:
    lui v0, 0x76
    lwc1 $f0, 0x5D10(v1)
    daddu s1, zero, zero
    lwc1 $f2, 0x5D14(v0)
    lui v1, 0x76
    swc1 $f0, 0x70(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5D18(v1)
    swc1 $f2, 0x74(sp)
    lwc1 $f0, 0x5D1C(v0)
    swc1 $f1, 0x78(sp)
    b L0046C084
    swc1 $f0, 0x7C(sp)
L0046C054:
    addiu a0, sp, 0xC0
    addiu a1, s2, 0x24C
    addiu a3, a3, -0x32F0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    addiu s1, s1, 0x1
L0046C084:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a2, 0x70(v0)
    bnel a2, zero, L0046C054
    lui a3, 0x80
    lw v0, -0x5368(gp)
L0046C09C:
    bnel v0, zero, L0046C0F0
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0046C0E0
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0x7EE8
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0046C0E0:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0046C0F0:
    lw v0, 0x28(v0)
    xori v0, v0, 0x6
    sltiu v0, v0, 0x1
    beql v0, zero, L0046C11C
    lbu v0, 0x70(s2)
    jal func_00364F90
    nop
    jal func_0036D000
    daddu a0, v0, zero
    b L0046C130
    nop
L0046C11C:
    addiu v0, v0, 0x1
    sb v0, 0x70(s2)
    lbu v0, 0x70(s2)
    andi v0, v0, 0x1
    sb v0, 0x70(s2)
L0046C130:
    lui a2, 0x76
    addiu a1, sp, 0x90
    addiu a2, a2, 0x6150
    addiu a0, zero, 0x3
L0046C140:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L0046C140
    addiu a1, a1, 0x8
    jal func_0046DA20
    daddu a0, s2, zero
    andi s1, v0, 0xFF
    b L0046C188
    daddu s3, zero, zero
L0046C174:
    addiu a0, s2, 0x24C
    addiu a1, a1, -0x3370
    jal func_00218A70
    daddu a3, s1, zero
    addiu s3, s3, 0x1
L0046C188:
    sll v0, s3, 2
    addu v0, v0, sp
    lw a2, 0x90(v0)
    bnel a2, zero, L0046C174
    lui a1, 0x80
    bnel s0, zero, L0046C1B4
    daddu a0, s2, zero
    jal func_00467AC0
    daddu a0, s2, zero
    b L0046C1C0
    daddu a0, s2, zero
L0046C1B4:
    jal func_00467CF0
    nop
    daddu a0, s2, zero
L0046C1C0:
    jal func_003AEBA0
    nop
    lui v0, 0x14
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L0046C1E0:
    ld ra, 0x40(sp)
L0046C1E4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

