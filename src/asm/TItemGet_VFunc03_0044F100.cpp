/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00100740(void);
extern "C" void func_001F9760(void);
extern "C" void func_002173B0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218440(void);
extern "C" void func_002194A0(void);
extern "C" void func_00219E90(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C4FC0(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317830(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343AC0(void);
extern "C" void func_003489A0(void);
extern "C" void func_00348CD0(void);
extern "C" void func_00348F60(void);
extern "C" void func_0044ED90(void);
extern "C" void func_00450770(void);
extern "C" void clItemGetItemDisp_Construct(void);
extern "C" void func_004D70E0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void TItemGet_VFunc03(void) {
    addiu sp, sp, -0x240
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, 0x88(a0)
    sltiu at, v0, 0x7
    beqz at, L00450428
    mov.s $f20, $f12
    lui v1, 0x80
    sll v0, v0, 2
    addiu v1, v1, -0x4820
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lbu v1, 0xA0(s1)
    addiu v0, zero, 0x1
    bne v1, v0, L0044F298
    nop
    jal func_00450770
    nop
    bnel v0, zero, L0044F1FC
    lui a1, 0x80
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_00217920
    addiu a1, a1, -0x4AF0
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_00217920
    addiu a1, a1, -0x4AE0
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1F8
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AF0
    addiu a3, a3, -0x4B20
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1F8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1F8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1F0
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AE0
    addiu a3, a3, -0x4AD0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1F0(sp)
    b L0044F288
    nop
L0044F1FC:
    addiu a0, s1, 0xA4
    jal func_00217920
    addiu a1, a1, -0x4AF0
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_00217920
    addiu a1, a1, -0x4AC0
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1E8
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AF0
    addiu a3, a3, -0x4B08
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1E8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1E0
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AC0
    addiu a3, a3, -0x4AD0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E0(sp)
L0044F288:
    lui a1, 0x80
    addiu a0, s1, 0xC8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4AD0
L0044F298:
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_00217920
    addiu a1, a1, -0x4B48
    jal func_00450770
    daddu a0, s1, zero
    bnel v0, zero, L0044F2F8
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1D8
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    addiu a3, a3, -0x4B20
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1D8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D8(sp)
    b L0044F32C
    nop
L0044F2F8:
    lui a3, 0x80
    addiu a0, sp, 0x1D0
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    addiu a3, a3, -0x4B08
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D0(sp)
L0044F32C:
    lui a1, 0x80
    addiu a0, s1, 0xEC
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4B20
    addiu v0, zero, 0x1
    b L00450428
    sw v0, 0x88(s1)
    lbu v0, 0xA0(s1)
    addiu v1, zero, 0x1
    bne v0, v1, L0044F48C
    daddiu s0, zero, 0x1
    lui a1, 0x80
    addiu a0, s1, 0xC8
    jal func_00100740
    addiu a1, a1, -0x4AD0
    bnez v0, L0044F48C
    nop
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_002173B0
    addiu a1, a1, -0x4AF0
    beql v0, zero, L0044F48C
    daddu s0, zero, zero
    jal func_00450770
    daddu a0, s1, zero
    bnel v0, zero, L0044F410
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1C8
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AF0
    addiu a3, a3, -0x4B30
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1C8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1C0
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AE0
    addiu a3, a3, -0x4B38
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C0(sp)
    b L0044F47C
    nop
L0044F410:
    lui a3, 0x80
    addiu a0, sp, 0x1B8
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AF0
    addiu a3, a3, -0x4B28
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1B8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1B0
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AC0
    addiu a3, a3, -0x4B38
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B0(sp)
L0044F47C:
    lui a1, 0x80
    addiu a0, s1, 0xC8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4B38
L0044F48C:
    lui a1, 0x80
    addiu a0, s1, 0xEC
    jal func_00100740
    addiu a1, a1, -0x4B20
    bnel v0, zero, L0044F554
    andi v1, s0, 0xFF
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002173B0
    addiu a1, a1, -0x4B48
    beql v0, zero, L0044F550
    daddu s0, zero, zero
    jal func_00450770
    daddu a0, s1, zero
    bnel v0, zero, L0044F50C
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1A8
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    addiu a3, a3, -0x4B30
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1A8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A8(sp)
    b L0044F540
    nop
L0044F50C:
    lui a3, 0x80
    addiu a0, sp, 0x1A0
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    addiu a3, a3, -0x4B28
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A0(sp)
L0044F540:
    lui a1, 0x80
    addiu a0, s1, 0xEC
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4B30
L0044F550:
    andi v1, s0, 0xFF
L0044F554:
    addiu v0, zero, 0x1
    bnel v1, v0, L0045042C
    lbu v1, 0xA0(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_00217920
    addiu a1, a1, -0x4838
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x198
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4838
    addiu a3, a3, -0x4AD0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x198
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x198(sp)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4AD0
    lw a0, 0x104(s1)
    beql a0, zero, L0044F898
    lw v1, 0x10C(s1)
    jal func_003432D0
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x238
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    jal func_00219E90
    addiu a3, a3, -0x4AA8
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x230
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    jal func_00219E90
    addiu a3, a3, -0x4AA0
    jal func_00317830
    addiu a0, sp, 0x238
    daddu a1, v0, zero
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x7C(sp)
    jal func_00317830
    addiu a0, sp, 0x230
    daddu a1, v0, zero
    addiu a0, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x6C(sp)
    lw v0, 0x9C(s1)
    lw v1, 0x98(s1)
    sll v0, v0, 4
    addu v0, v0, v1
    lw a1, 0x8(v0)
    jal func_0044ED90
    addiu a0, sp, 0x220
    lw v0, 0x220(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0044F674
    addiu a1, sp, 0x221
    lw a1, 0x228(sp)
L0044F674:
    jal func_000DCC90
    addiu a0, sp, 0x188
    lui a1, 0x80
    addiu a0, sp, 0x178
    jal func_000DCC90
    addiu a1, a1, -0x4A98
    lwc1 $f13, 0x74(sp)
    lw a0, 0x104(s1)
    lwc1 $f0, 0x64(sp)
    addiu a1, sp, 0x188
    lwc1 $f12, 0x70(sp)
    addiu a2, sp, 0x178
    lwc1 $f1, 0x60(sp)
    addiu a3, zero, 0x1
    sub.s $f15, $f0, $f13
    jal func_003489A0
    sub.s $f14, $f1, $f12
    addiu a0, sp, 0x178
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x188
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x220(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0044F6E4
    addiu a1, sp, 0x221
    lw a1, 0x228(sp)
L0044F6E4:
    jal func_000DCC90
    addiu a0, sp, 0x168
    lui a1, 0x80
    addiu a0, sp, 0x158
    jal func_000DCC90
    addiu a1, a1, -0x4A98
    lw a0, 0x104(s1)
    lui v0, 0xC0A0
    mtc1 v0, $f12
    addiu a1, sp, 0x168
    jal func_00348CD0
    addiu a2, sp, 0x158
    addiu a0, sp, 0x158
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x168
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x220(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0044F740
    addiu a1, sp, 0x221
    lw a1, 0x228(sp)
L0044F740:
    jal func_000DCC90
    addiu a0, sp, 0x148
    lui a1, 0x80
    addiu a0, sp, 0x138
    jal func_000DCC90
    addiu a1, a1, -0x4A98
    lw a0, 0x104(s1)
    lui v0, 0x41F0
    mtc1 v0, $f12
    addiu a1, sp, 0x148
    jal func_00348F60
    addiu a2, sp, 0x138
    addiu a0, sp, 0x138
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x148
    jal func_000D2760
    addiu a1, zero, -0x1
    sw zero, 0x108(s1)
    lwc1 $f12, 0x108(s1)
    jal func_00343AC0
    lw a0, 0x104(s1)
    lw a0, 0x9C(s1)
    lui v0, 0x76
    lw v1, 0x98(s1)
    addiu v0, v0, 0x5568
    sll a0, a0, 4
    addu v1, v1, a0
    lw a0, 0x0(v1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lw s0, 0x0(v0)
    beql s0, zero, L0044F864
    addiu a0, sp, 0x220
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0044F828
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0044F818
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7C50
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0044F818:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0044F828:
    beqz v1, L0044F860
    nop
    lbu v0, 0x0(v1)
    beqz v0, L0044F860
    nop
    lw a0, 0x4(v1)
    beqz a0, L0044F860
    nop
    daddu a1, s0, zero
    addiu a2, zero, 0x64
    daddu a3, zero, zero
    addiu t0, zero, 0x1
    jal func_002C4FC0
    daddu t1, zero, zero
L0044F860:
    addiu a0, sp, 0x220
L0044F864:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    sw v0, 0x6C(sp)
    jal CVectorSq_Destruct
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x238
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x10C(s1)
L0044F898:
    beql v1, zero, L0044F8B0
    sw zero, 0x10C(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x10C(s1)
L0044F8B0:
    addiu v0, zero, 0xB
    lw a0, 0x9C(s1)
    lw v1, 0x98(s1)
    sll a0, a0, 4
    addu v1, v1, a0
    lw v1, 0x0(v1)
    beql v1, v0, L0044F910
    addiu v0, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x2C0
    beql v0, zero, L0044F8F0
    sw v0, 0x10C(s1)
    daddu a0, v0, zero
    jal clItemGetItemDisp_Construct
    daddu a1, s1, zero
    sw v0, 0x10C(s1)
L0044F8F0:
    daddu a0, v0, zero
    lw v0, 0x9C(s1)
    lw v1, 0x98(s1)
    sll v0, v0, 4
    addu v0, v0, v1
    jal func_004D70E0
    lw a1, 0xC(v0)
    addiu v0, zero, 0x2
L0044F910:
    b L00450428
    sw v0, 0x88(s1)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, -0x4AD0
    bnel v0, zero, L0044F994
    lw v0, 0x104(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002173B0
    addiu a1, a1, -0x4838
    beqz v0, L0044F990
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x130
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4838
    addiu a3, a3, -0x4B38
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x130(sp)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4B30
L0044F990:
    lw v0, 0x104(s1)
L0044F994:
    beql v0, zero, L0044F9E0
    lw v0, -0x52B0(gp)
    lwc1 $f2, 0x108(s1)
    lui v0, 0x3F80
    lwc1 $f3, -0x7EF8(gp)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f1, $f3, $f20
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1f L0044F9D0
    swc1 $f1, 0x108(s1)
    swc1 $f0, 0x108(s1)
L0044F9D0:
    lwc1 $f12, 0x108(s1)
    jal func_00343AC0
    lw a0, 0x104(s1)
    lw v0, -0x52B0(gp)
L0044F9E0:
    bnel v0, zero, L0044FA34
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0044FA24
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
    addiu a2, a2, 0x7C40
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0044FA24:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0044FA34:
    jal func_000E19A0
    nop
    lw v0, 0x8(v0)
    andi v0, v0, 0x1
    beqz v0, L00450428
    nop
    lw v0, 0x9C(s1)
    addiu v0, v0, 0x1
    sw v0, 0x9C(s1)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0044FAB0
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0044FAA0
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7C50
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0044FAA0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0044FAB0:
    beql v1, zero, L0044FAF0
    lw v1, 0x9C(s1)
    lbu v0, 0x0(v1)
    beqz v0, L0044FAEC
    nop
    lw a0, 0x4(v1)
    beqz a0, L0044FAEC
    nop
    lui v0, 0x3
    addiu a2, zero, 0x64
    ori a1, v0, 0x2A9
    daddu a3, zero, zero
    addiu t0, zero, 0x1
    jal func_002C4FC0
    daddu t1, zero, zero
L0044FAEC:
    lw v1, 0x9C(s1)
L0044FAF0:
    lw v0, 0x94(s1)
    slt at, v1, v0
    beql at, zero, L0044FB7C
    lbu v1, 0xA0(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_00217920
    addiu a1, a1, -0x4838
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x128
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4838
    addiu a3, a3, -0x4AB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4AB0
    lw v1, 0x10C(s1)
    beql v1, zero, L0044FB70
    sw zero, 0x90(s1)
    addiu v0, zero, 0x1
    sb v0, 0x4D(v1)
    sw zero, 0x90(s1)
L0044FB70:
    addiu v0, zero, 0x3
    b L00450428
    sw v0, 0x88(s1)
L0044FB7C:
    addiu v0, zero, 0x1
    bnel v1, v0, L0044FC90
    daddu a0, s1, zero
    jal func_00450770
    daddu a0, s1, zero
    bnel v0, zero, L0044FC10
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x120
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AF0
    addiu a3, a3, -0x4B18
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x118
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AE0
    addiu a3, a3, -0x4AB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    b L0044FC7C
    nop
L0044FC10:
    lui a3, 0x80
    addiu a0, sp, 0x110
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AF0
    addiu a3, a3, -0x4B00
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x108
    addiu a1, s1, 0xA4
    addiu a2, a2, -0x4AC0
    addiu a3, a3, -0x4AB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
L0044FC7C:
    lui a1, 0x80
    addiu a0, s1, 0xC8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4AB0
    daddu a0, s1, zero
L0044FC90:
    jal func_00450770
    nop
    bnel v0, zero, L0044FCE0
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x100
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    addiu a3, a3, -0x4B18
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    b L0044FD14
    nop
L0044FCE0:
    lui a3, 0x80
    addiu a0, sp, 0xF8
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    addiu a3, a3, -0x4B00
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
L0044FD14:
    lui a1, 0x80
    addiu a0, s1, 0xEC
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4B18
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_00217920
    addiu a1, a1, -0x4838
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xF0
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4838
    addiu a3, a3, -0x4AB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4AB0
    lw v1, 0x10C(s1)
    beql v1, zero, L0044FD94
    addiu v0, zero, 0x5
    addiu v0, zero, 0x1
    sb v0, 0x4D(v1)
    addiu v0, zero, 0x5
L0044FD94:
    b L00450428
    sw v0, 0x88(s1)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, -0x4AB0
    bnel v0, zero, L0044FDF0
    lw v0, 0x104(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002173B0
    addiu a1, a1, -0x4838
    beqz v0, L0044FDEC
    nop
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002178B0
    addiu a1, a1, -0x4838
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4840
L0044FDEC:
    lw v0, 0x104(s1)
L0044FDF0:
    beql v0, zero, L0044FE30
    lwc1 $f1, 0x90(s1)
    lwc1 $f1, 0x108(s1)
    lwc1 $f2, -0x7EF8(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f1, $f2, $f20
    c.lt.s $f1, $f0
    bc1f L0044FE20
    swc1 $f1, 0x108(s1)
    swc1 $f0, 0x108(s1)
L0044FE20:
    lwc1 $f12, 0x108(s1)
    jal func_00343AC0
    lw a0, 0x104(s1)
    lwc1 $f1, 0x90(s1)
L0044FE30:
    lui v0, 0x41A0
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1f L00450428
    swc1 $f1, 0x90(s1)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, -0x4840
    beql v0, zero, L0044FE88
    lw a0, 0x104(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002178B0
    addiu a1, a1, -0x4838
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4840
    lw a0, 0x104(s1)
L0044FE88:
    beql a0, zero, L0044FE9C
    lw v1, 0x10C(s1)
    jal func_003432D0
    nop
    lw v1, 0x10C(s1)
L0044FE9C:
    beql v1, zero, L0044FEB4
    sw zero, 0x10C(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x10C(s1)
L0044FEB4:
    addiu v0, zero, 0x4
    sw zero, 0x90(s1)
    b L00450428
    sw v0, 0x88(s1)
    lwc1 $f1, 0x90(s1)
    lui v0, 0x4120
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1f L00450428
    swc1 $f1, 0x90(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_00217920
    addiu a1, a1, -0x4838
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xE8
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4838
    addiu a3, a3, -0x4AD0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4AD0
    lw v0, 0x104(s1)
    beql v0, zero, L00450214
    lw a0, 0x9C(s1)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x218
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    jal func_00219E90
    addiu a3, a3, -0x4AA8
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x210
    addiu a1, s1, 0xD4
    addiu a2, a2, -0x4B48
    jal func_00219E90
    addiu a3, a3, -0x4AA0
    jal func_00317830
    addiu a0, sp, 0x218
    daddu a1, v0, zero
    addiu a0, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x5C(sp)
    jal func_00317830
    addiu a0, sp, 0x210
    daddu a1, v0, zero
    addiu a0, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x4C(sp)
    lw v0, 0x9C(s1)
    lw v1, 0x98(s1)
    sll v0, v0, 4
    addu v0, v0, v1
    lw a1, 0x8(v0)
    jal func_0044ED90
    addiu a0, sp, 0x200
    lw v0, 0x200(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0044FFF0
    addiu a1, sp, 0x201
    lw a1, 0x208(sp)
L0044FFF0:
    jal func_000DCC90
    addiu a0, sp, 0xD8
    lui a1, 0x80
    addiu a0, sp, 0xC8
    jal func_000DCC90
    addiu a1, a1, -0x4A98
    lwc1 $f13, 0x54(sp)
    lw a0, 0x104(s1)
    lwc1 $f0, 0x44(sp)
    addiu a1, sp, 0xD8
    lwc1 $f12, 0x50(sp)
    addiu a2, sp, 0xC8
    lwc1 $f1, 0x40(sp)
    addiu a3, zero, 0x1
    sub.s $f15, $f0, $f13
    jal func_003489A0
    sub.s $f14, $f1, $f12
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x200(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00450060
    addiu a1, sp, 0x201
    lw a1, 0x208(sp)
L00450060:
    jal func_000DCC90
    addiu a0, sp, 0xB8
    lui a1, 0x80
    addiu a0, sp, 0xA8
    jal func_000DCC90
    addiu a1, a1, -0x4A98
    lw a0, 0x104(s1)
    lui v0, 0xC0A0
    mtc1 v0, $f12
    addiu a1, sp, 0xB8
    jal func_00348CD0
    addiu a2, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x200(sp)
    andi v0, v0, 0x1
    beql v0, zero, L004500BC
    addiu a1, sp, 0x201
    lw a1, 0x208(sp)
L004500BC:
    jal func_000DCC90
    addiu a0, sp, 0x98
    lui a1, 0x80
    addiu a0, sp, 0x88
    jal func_000DCC90
    addiu a1, a1, -0x4A98
    lw a0, 0x104(s1)
    lui v0, 0x41F0
    mtc1 v0, $f12
    addiu a1, sp, 0x98
    jal func_00348F60
    addiu a2, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    sw zero, 0x108(s1)
    lwc1 $f12, 0x108(s1)
    jal func_00343AC0
    lw a0, 0x104(s1)
    lw a0, 0x9C(s1)
    lui v0, 0x76
    lw v1, 0x98(s1)
    addiu v0, v0, 0x5568
    sll a0, a0, 4
    addu v1, v1, a0
    lw a0, 0x0(v1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lw s0, 0x0(v0)
    beql s0, zero, L004501E0
    addiu a0, sp, 0x200
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004501A4
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00450194
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7C50
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00450194:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004501A4:
    beqz v1, L004501DC
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004501DC
    nop
    lw a0, 0x4(v1)
    beqz a0, L004501DC
    nop
    daddu a1, s0, zero
    addiu a2, zero, 0x64
    daddu a3, zero, zero
    addiu t0, zero, 0x1
    jal func_002C4FC0
    daddu t1, zero, zero
L004501DC:
    addiu a0, sp, 0x200
L004501E0:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    sw v0, 0x4C(sp)
    jal CVectorSq_Destruct
    sw v0, 0x5C(sp)
    addiu a0, sp, 0x218
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lw a0, 0x9C(s1)
L00450214:
    addiu v0, zero, 0xB
    lw v1, 0x98(s1)
    sll a0, a0, 4
    addu v1, v1, a0
    lw v1, 0x0(v1)
    beql v1, v0, L00450270
    addiu v0, zero, 0x2
    jal func_000D6BD0
    addiu a0, zero, 0x2C0
    beql v0, zero, L00450250
    sw v0, 0x10C(s1)
    daddu a0, v0, zero
    jal clItemGetItemDisp_Construct
    daddu a1, s1, zero
    sw v0, 0x10C(s1)
L00450250:
    daddu a0, v0, zero
    lw v0, 0x9C(s1)
    lw v1, 0x98(s1)
    sll v0, v0, 4
    addu v0, v0, v1
    jal func_004D70E0
    lw a1, 0xC(v0)
    addiu v0, zero, 0x2
L00450270:
    b L00450428
    sw v0, 0x88(s1)
    lbu v0, 0xA0(s1)
    addiu v1, zero, 0x1
    bne v0, v1, L004502F8
    daddiu s0, zero, 0x1
    lui a1, 0x80
    addiu a0, s1, 0xC8
    jal func_00100740
    addiu a1, a1, -0x4AB0
    bnez v0, L004502F8
    nop
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_002173B0
    addiu a1, a1, -0x4AF0
    beql v0, zero, L004502F8
    daddu s0, zero, zero
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_002178B0
    addiu a1, a1, -0x4AF0
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_002178B0
    addiu a1, a1, -0x4AE0
    lui a1, 0x80
    addiu a0, s1, 0xA4
    jal func_002178B0
    addiu a1, a1, -0x4AC0
    lui a1, 0x80
    addiu a0, s1, 0xC8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4840
L004502F8:
    lui a1, 0x80
    addiu a0, s1, 0xEC
    jal func_00100740
    addiu a1, a1, -0x4B18
    bnez v0, L00450348
    nop
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002173B0
    addiu a1, a1, -0x4B48
    beql v0, zero, L00450348
    daddu s0, zero, zero
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002178B0
    addiu a1, a1, -0x4B48
    lui a1, 0x80
    addiu a0, s1, 0xEC
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4840
L00450348:
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, -0x4AB0
    bnel v0, zero, L0045039C
    lw v0, 0x104(s1)
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002173B0
    addiu a1, a1, -0x4838
    beql v0, zero, L00450398
    daddu s0, zero, zero
    lui a1, 0x80
    addiu a0, s1, 0xD4
    jal func_002178B0
    addiu a1, a1, -0x4838
    lui a1, 0x80
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, -0x4840
L00450398:
    lw v0, 0x104(s1)
L0045039C:
    beql v0, zero, L004503DC
    andi v1, s0, 0xFF
    lwc1 $f1, 0x108(s1)
    lwc1 $f2, -0x7EF8(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f1, $f2, $f20
    c.lt.s $f1, $f0
    bc1f L004503CC
    swc1 $f1, 0x108(s1)
    swc1 $f0, 0x108(s1)
L004503CC:
    lwc1 $f12, 0x108(s1)
    jal func_00343AC0
    lw a0, 0x104(s1)
    andi v1, s0, 0xFF
L004503DC:
    addiu v0, zero, 0x1
    bne v1, v0, L00450428
    nop
    lw a0, 0x104(s1)
    beql a0, zero, L00450400
    lw v1, 0x10C(s1)
    jal func_003432D0
    nop
    lw v1, 0x10C(s1)
L00450400:
    beql v1, zero, L00450418
    sw zero, 0x10C(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x10C(s1)
L00450418:
    addiu v0, zero, 0x6
    sw v0, 0x88(s1)
    addiu v0, zero, 0x1
    sb v0, 0x8C(s1)
L00450428:
    lbu v1, 0xA0(s1)
L0045042C:
    addiu v0, zero, 0x1
    bnel v1, v0, L00450448
    addiu a0, s1, 0xD4
    addiu a0, s1, 0xA4
    jal func_00218440
    mov.s $f12, $f20
    addiu a0, s1, 0xD4
L00450448:
    jal func_00218440
    mov.s $f12, $f20
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x240
}
#pragma schedule on
/* TItemGet_VFunc03 was func_0044F100 (address 0x0044F100); evidence: analysis/naming/names.csv */
