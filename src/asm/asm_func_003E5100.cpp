/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00343A90(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365470(void);
extern "C" void func_00365570(void);
extern "C" void func_0036A100(void);
extern "C" void func_003AEBA0(void);
extern "C" void Mainframe_PlayAnimation(void);
extern "C" void func_003E58F0(void);
extern "C" void func_003E59A0(void);
extern "C" void func_003E5CF0(void);
extern "C" void func_003E5F90(void);
extern "C" void func_003E6020(void);
extern "C" void func_003E60B0(void);
extern "C" void func_003E61B0(void);
extern "C" void func_003E62B0(void);
extern "C" void func_003E6340(void);
extern "C" void func_003E7DB0(void);
extern "C" void func_003E81B0(void);
extern "C" void func_003E82C0(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003E5100(void) {
    addiu sp, sp, -0x120
    lui a3, 0x76
    sd ra, 0x70(sp)
    addiu a3, a3, 0x2150
    sq s6, 0x60(sp)
    addiu a2, sp, 0xA0
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    addiu a0, zero, 0x3
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
L003E5138:
    lw v1, 0x0(a3)
    addiu a0, a0, -0x1
    lw v0, 0x4(a3)
    sw v1, 0x0(a2)
    sw v0, 0x4(a2)
    addiu a3, a3, 0x8
    bgtz a0, L003E5138
    addiu a2, a2, 0x8
    andi v0, a1, 0xFF
    bnez v0, L003E52EC
    lw s0, 0x194(s4)
    addiu s3, s0, -0x1
    bgezl s3, L003E5178
    addiu v0, zero, 0x2
    addiu s3, zero, 0x2
    addiu v0, zero, 0x2
L003E5178:
    beql s0, v0, L003E520C
    lui a2, 0x7F
    addiu t0, zero, 0x1
    beql s0, t0, L003E51D4
    lui a2, 0x7F
    beql s0, zero, L003E519C
    lui a2, 0x7F
    b L003E5244
    addiu v0, zero, 0x2
L003E519C:
    lui a3, 0x7F
    addiu a0, sp, 0x118
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E30
    jal func_002194A0
    addiu a3, a3, 0x4E18
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    b L003E5240
    nop
L003E51D4:
    lui a3, 0x7F
    addiu a0, sp, 0x110
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E30
    jal func_002194A0
    addiu a3, a3, 0x4E38
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    b L003E5240
    nop
L003E520C:
    lui a3, 0x7F
    addiu a0, sp, 0x108
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E30
    addiu a3, a3, 0x4E48
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
L003E5240:
    addiu v0, zero, 0x2
L003E5244:
    beql s0, v0, L003E5288
    daddu a0, s4, zero
    addiu v0, zero, 0x1
    beql s0, v0, L003E5278
    daddu a0, s4, zero
    beql s0, zero, L003E5268
    daddu a0, s4, zero
    b L003E5294
    sll s1, s3, 3
L003E5268:
    jal func_003E5F90
    nop
    b L003E5290
    nop
L003E5278:
    jal func_003E62B0
    nop
    b L003E5290
    nop
L003E5288:
    jal func_003E61B0
    nop
L003E5290:
    sll s1, s3, 3
L003E5294:
    lui a1, 0x7F
    addu v0, s1, sp
    lui a2, 0x7F
    lw a3, 0xA0(v0)
    addiu a0, s4, 0x430
    addiu a1, a1, 0x4D80
    jal func_00218A70
    addiu a2, a2, 0x4E50
    addu v0, s1, sp
    lui a1, 0x7F
    lw a3, 0xA4(v0)
    lui a2, 0x7F
    addiu a0, s4, 0x430
    addiu a1, a1, 0x4D80
    jal func_00218A70
    addiu a2, a2, 0x4E60
    lui a1, 0x7F
    daddu a0, s4, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x4E70
    b L003E5470
    nop
L003E52EC:
    addiu s3, s0, 0x1
    sltiu v0, s3, 0x3
    bnel v0, zero, L003E5304
    addiu v0, zero, 0x2
    daddu s3, zero, zero
    addiu v0, zero, 0x2
L003E5304:
    beql s0, v0, L003E5398
    lui a2, 0x7F
    addiu t0, zero, 0x1
    beql s0, t0, L003E5360
    lui a2, 0x7F
    beql s0, zero, L003E5328
    lui a2, 0x7F
    b L003E53D0
    addiu v0, zero, 0x2
L003E5328:
    lui a3, 0x7F
    addiu a0, sp, 0x100
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E30
    jal func_002194A0
    addiu a3, a3, 0x4E80
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    b L003E53CC
    nop
L003E5360:
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E30
    jal func_002194A0
    addiu a3, a3, 0x4E90
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    b L003E53CC
    nop
L003E5398:
    lui a3, 0x7F
    addiu a0, sp, 0xF0
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E30
    addiu a3, a3, 0x4E20
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
L003E53CC:
    addiu v0, zero, 0x2
L003E53D0:
    beql s0, v0, L003E5414
    daddu a0, s4, zero
    addiu v0, zero, 0x1
    beql s0, v0, L003E5404
    daddu a0, s4, zero
    beql s0, zero, L003E53F4
    daddu a0, s4, zero
    b L003E5420
    sll s1, s0, 3
L003E53F4:
    jal func_003E6340
    nop
    b L003E541C
    nop
L003E5404:
    jal func_003E60B0
    nop
    b L003E541C
    nop
L003E5414:
    jal func_003E6020
    nop
L003E541C:
    sll s1, s0, 3
L003E5420:
    lui a1, 0x7F
    addu v0, s1, sp
    lui a2, 0x7F
    lw a3, 0xA0(v0)
    addiu a0, s4, 0x430
    addiu a1, a1, 0x4D80
    jal func_00218A70
    addiu a2, a2, 0x4E50
    addu v0, s1, sp
    lui a1, 0x7F
    lw a3, 0xA4(v0)
    lui a2, 0x7F
    addiu a0, s4, 0x430
    addiu a1, a1, 0x4D80
    jal func_00218A70
    addiu a2, a2, 0x4E60
    lui a1, 0x7F
    daddu a0, s4, zero
    jal Mainframe_PlayAnimation
    addiu a1, a1, 0x4BE8
L003E5470:
    beql s0, s3, L003E58C4
    ld ra, 0x70(sp)
    lui a1, 0x7F
    addiu a0, s4, 0x474
    addiu a1, a1, 0x4E30
    jal func_00217920
    sw zero, 0x8FC(s4)
    jal func_003AEBA0
    daddu a0, s4, zero
    lbu v1, -0x49E0(gp)
    beqz v1, L003E54B0
    nop
    lui a1, 0x7F
    addiu a0, s4, 0x3EC
    jal func_002178B0
    addiu a1, a1, 0x4D80
L003E54B0:
    bnel s3, zero, L003E54D4
    addiu a2, zero, 0x1
    lui v0, 0x5
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    addiu a2, zero, 0x1
L003E54D4:
    bnel s0, a2, L003E5500
    addiu v1, zero, 0x2
    addiu v1, zero, 0x2
    bne s3, v1, L003E54FC
    nop
    lui v0, 0x5
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    jal func_002C5C30
    daddu a3, zero, zero
L003E54FC:
    addiu v1, zero, 0x2
L003E5500:
    bne s0, v1, L003E5528
    nop
    addiu a2, zero, 0x1
    bne s3, a2, L003E5528
    nop
    lui v0, 0x5
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    jal func_002C5C30
    daddu a3, zero, zero
L003E5528:
    bnel s3, zero, L003E5614
    addiu v1, zero, 0x1
    lw a0, 0x588(s4)
    jal func_00343A90
    addiu a1, zero, 0x1
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x2
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD8
    addiu a1, s4, 0x430
    addiu a2, a2, 0x4D40
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD0
    addiu a1, s4, 0x430
    addiu a2, a2, 0x4D60
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    jal func_003E58F0
    daddu a0, s4, zero
    jal func_003E7DB0
    daddu a0, s4, zero
    addiu v1, zero, 0x1
L003E5614:
    bnel s3, v1, L003E563C
    addiu v1, zero, 0x2
    jal func_003E81B0
    daddu a0, s4, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0xA
    addiu v1, zero, 0x2
L003E563C:
    bnel s3, v1, L003E5750
    addiu v1, zero, 0x2
    daddu s2, zero, zero
L003E5648:
    lui a1, 0x7F
    addiu a2, s2, 0x1
    addiu a0, sp, 0x80
    jal func_00681230
    addiu a1, a1, 0x4DF0
    jal func_00364F90
    daddu s5, zero, zero
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s2, zero
    andi s6, v0, 0xFFFF
    b L003E56A4
    daddu s1, zero, zero
L003E567C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s2, zero
    jal func_00365570
    daddu a2, s1, zero
    beql v0, zero, L003E56A4
    addiu s1, s1, 0x1
    b L003E56B4
    daddiu v0, zero, 0x1
L003E56A4:
    sltu v0, s1, s6
    bnez v0, L003E567C
    nop
    daddu v0, zero, zero
L003E56B4:
    beql v0, zero, L003E56C4
    andi s1, s5, 0xFF
    daddiu s5, zero, 0x1
    andi s1, s5, 0xFF
L003E56C4:
    lui a2, 0x7F
    addiu a0, s4, 0x474
    addiu a1, sp, 0x80
    addiu a2, a2, 0x4E00
    jal func_00218A70
    daddu a3, s1, zero
    lui a2, 0x7F
    daddu a3, s1, zero
    addiu a0, s4, 0x474
    addiu a1, sp, 0x80
    jal func_00218A70
    addiu a2, a2, 0x4E08
    addiu s2, s2, 0x1
    sltiu v0, s2, 0x8
    bnez v0, L003E5648
    nop
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E98
    addiu a3, a3, 0x4980
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lui a1, 0x7F
    addiu a0, s4, 0x474
    jal func_00217920
    addiu a1, a1, 0x4E98
    addiu v1, zero, 0x2
L003E5750:
    bnel s0, v1, L003E5794
    addiu v1, zero, 0x2
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE0
    addiu a1, s4, 0x474
    addiu a2, a2, 0x4E98
    addiu a3, a3, 0x4BC0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    addiu v1, zero, 0x2
L003E5794:
    bne s3, v1, L003E57B8
    nop
    jal func_003E82C0
    daddu a0, s4, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0xB
L003E57B8:
    bnel s0, zero, L003E5888
    lbu v1, -0x6010(gp)
    jal func_003E59A0
    daddu a0, s4, zero
    lw a0, 0x588(s4)
    jal func_00343A90
    daddu a1, zero, zero
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D40
    lui a1, 0x7F
    addiu a0, s4, 0x430
    jal func_00217920
    addiu a1, a1, 0x4D60
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC8
    addiu a1, s4, 0x430
    addiu a2, a2, 0x4D40
    addiu a3, a3, 0x4BC0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x430
    addiu a2, a2, 0x4D60
    addiu a3, a3, 0x4BC0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lbu v1, -0x6010(gp)
L003E5888:
    beql v1, zero, L003E58AC
    addiu v1, zero, 0x1
    addiu v1, zero, 0x1
    bne s0, v1, L003E58C0
    sw s3, 0x194(s4)
    jal func_003E5CF0
    daddu a0, s4, zero
    b L003E58C0
    nop
L003E58AC:
    bnel s0, v1, L003E58C0
    sw s3, 0x194(s4)
    jal func_003E5CF0
    daddu a0, s4, zero
    sw s3, 0x194(s4)
L003E58C0:
    ld ra, 0x70(sp)
L003E58C4:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

