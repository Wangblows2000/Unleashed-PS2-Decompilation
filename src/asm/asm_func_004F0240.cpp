/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void FadeAdaptor_Construct(void);
extern "C" void HeapStack_Push(void);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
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
extern "C" void func_002B99D0(void);
extern "C" void func_002B99E0(void);
extern "C" void func_002B9A10(void);
extern "C" void func_002C5C30(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2AA0(void);
extern "C" void func_002E4C90(void);
extern "C" void func_002E4EB0(void);
extern "C" void func_003400B0(void);
extern "C" void func_00340820(void);
extern "C" void func_00344200(void);
extern "C" void func_003444B0(void);
extern "C" void func_003457F0(void);
extern "C" void func_00345A40(void);
extern "C" void func_00364F90(void);
extern "C" void func_00368620(void);
extern "C" void func_0036F790(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E590(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004F0240(void) {
    addiu sp, sp, -0x1F0
    addiu v1, zero, 0x3E9
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0x67C(a0)
    beq a0, v1, L004F10E0
    nop
    addiu v1, zero, 0x3E8
    beql a0, v1, L004F10B8
    lw a0, 0x794(s0)
    addiu a1, zero, 0x3E7
    beql a0, a1, L004F1014
    lw v0, 0x794(s0)
    addiu v1, zero, 0x20
    beql a0, v1, L004F0FC4
    lw a0, 0x494(s0)
    addiu v1, zero, 0x1F
    beql a0, v1, L004F0F64
    addiu s1, s0, 0x6C8
    addiu v1, zero, 0x1E
    beql a0, v1, L004F0E20
    addiu s1, s0, 0x6C8
    addiu v1, zero, 0x16
    beql a0, v1, L004F0DBC
    lui v0, 0x77
    addiu v1, zero, 0x15
    beql a0, v1, L004F0AA0
    lw v0, -0x52B0(gp)
    addiu v1, zero, 0x14
    beql a0, v1, L004F08E8
    addiu v0, zero, -0x1
    addiu v1, zero, 0xB
    beql a0, v1, L004F07A4
    addiu s1, s0, 0x6C8
    addiu v1, zero, 0xA
    beql a0, v1, L004F062C
    addiu s1, s0, 0x6C8
    addiu v1, zero, 0x6F
    beq a0, v1, L004F0504
    nop
    addiu v1, zero, 0x6E
    beql a0, v1, L004F04A4
    lui a1, 0x81
    addiu v1, zero, 0x65
    beq a0, v1, L004F03A4
    nop
    addiu v1, zero, 0x64
    beq a0, v1, L004F0340
    nop
    beql a0, zero, L004F0328
    lw a0, 0x52C(s0)
    b L004F1160
    ld ra, 0x50(sp)
L004F0328:
    lui a1, 0x81
    addiu a1, a1, 0x4458
    jal func_002B9A10
    addiu a2, zero, 0x3
    addiu v0, zero, 0x64
    sw v0, 0x67C(s0)
L004F0340:
    lui a1, 0x81
    addiu a0, sp, 0x178
    jal func_000DCC90
    addiu a1, a1, 0x4970
    addiu a0, sp, 0x1EC
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x178
    addiu a0, sp, 0x178
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x1EC
    daddu a0, v0, zero
    addiu a1, zero, 0x749
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, sp, 0x1EC
    jal func_002E1CD0
    addiu a1, zero, -0x1
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
L004F03A4:
    lui a1, 0x81
    addiu a0, sp, 0x168
    jal func_000DCC90
    addiu a1, a1, 0x4970
    addiu a0, sp, 0x1E8
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x168
    addiu a0, sp, 0x168
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x1E8
    daddu s2, v0, zero
    jal func_000FD610
    daddu a0, s2, zero
    sltu v0, zero, v0
    beqz v0, L004F03FC
    nop
    jal func_000FD720
    daddu a0, s2, zero
    sltu v0, zero, v0
L004F03FC:
    beql v0, zero, L004F0494
    addiu a0, sp, 0x1E8
    lw s1, 0x694(s0)
    jal HeapStack_Push
    addiu a0, zero, 0x6
    daddu a1, s2, zero
    jal LoadNcpFilesFromArchive
    daddu a0, s1, zero
    jal HeapStack_Pop
    nop
    lui a1, 0x81
    daddu a0, s1, zero
    jal func_00222FE0
    addiu a1, a1, 0x49A0
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x6C8
    jal func_00216F00
    addiu a0, s0, 0x6C8
    jal func_00217140
    addiu a0, s0, 0x6C8
    jal func_00217220
    addiu a0, s0, 0x6C8
    jal func_00218430
    addiu a0, s0, 0x6C8
    lui a1, 0x81
    addiu a0, sp, 0x158
    jal func_000DCC90
    addiu a1, a1, 0x4970
    addiu a0, s0, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0x158
    addiu a0, sp, 0x158
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x6E
    sw v0, 0x67C(s0)
    addiu a0, sp, 0x1E8
L004F0494:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004F115C
    nop
L004F04A4:
    addiu a0, sp, 0x148
    jal func_000DCC90
    addiu a1, a1, 0x49B0
    addiu a0, sp, 0x1E4
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x148
    addiu a0, sp, 0x148
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x1E4
    daddu a0, v0, zero
    addiu a1, zero, 0x19
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, sp, 0x1E4
    jal func_002E1CD0
    addiu a1, zero, -0x1
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
L004F0504:
    lui a1, 0x81
    addiu a0, sp, 0x138
    jal func_000DCC90
    addiu a1, a1, 0x49B0
    addiu a0, sp, 0x1E0
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x138
    addiu a0, sp, 0x138
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x1E0
    daddu s2, v0, zero
    jal func_000FD610
    daddu a0, s2, zero
    sltu v0, zero, v0
    beqz v0, L004F055C
    nop
    jal func_000FD720
    daddu a0, s2, zero
    sltu v0, zero, v0
L004F055C:
    beql v0, zero, L004F061C
    addiu a0, sp, 0x1E0
    lw v0, 0x7AC(s0)
    bnel v0, zero, L004F0614
    addiu v0, zero, 0xA
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004F05F0
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004F05D8
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004F05C8
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x76C0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004F05C8:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004F05D8:
    jal func_000E5540
    addiu a1, zero, 0xC
    daddu a0, s1, zero
    jal func_003457F0
    daddu a1, v0, zero
    daddu s1, v0, zero
L004F05F0:
    sw s1, 0x7AC(s0)
    addiu v1, zero, 0x1
    addiu v0, zero, 0x3EA
    sb v1, 0x94(s1)
    sw v0, 0xA4(s1)
    lw a0, 0x7AC(s0)
    jal func_00345A40
    daddu a1, s2, zero
    addiu v0, zero, 0xA
L004F0614:
    sw v0, 0x67C(s0)
    addiu a0, sp, 0x1E0
L004F061C:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004F115C
    nop
L004F062C:
    lui a1, 0x81
    addiu a1, a1, 0x49D0
    jal func_00217920
    daddu a0, s1, zero
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x130
    daddu a1, s1, zero
    addiu a2, a2, 0x49D0
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x130(sp)
    lui a1, 0x81
    daddu a0, s1, zero
    jal func_00217920
    addiu a1, a1, 0x49E0
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x128
    daddu a1, s1, zero
    addiu a2, a2, 0x49E0
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
    lui a1, 0x81
    daddu a0, s1, zero
    jal func_00217920
    addiu a1, a1, 0x49F0
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x120
    daddu a1, s1, zero
    addiu a2, a2, 0x49F0
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
    lui a1, 0x81
    daddu a0, s1, zero
    jal func_00217920
    addiu a1, a1, 0x4950
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x118
    daddu a1, s1, zero
    addiu a2, a2, 0x4950
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    lui a1, 0x81
    daddu a0, s1, zero
    jal func_00217920
    addiu a1, a1, 0x4960
    lui a2, 0x81
    lui a3, 0x81
    daddu a1, s1, zero
    addiu a0, sp, 0x110
    addiu a2, a2, 0x4960
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    lw v1, 0x67C(s0)
    addiu v1, v1, 0x1
    b L004F115C
    sw v1, 0x67C(s0)
L004F07A4:
    lui a1, 0x81
    lui a2, 0x81
    addiu a1, a1, 0x49F0
    daddu a0, s1, zero
    jal func_00217530
    addiu a2, a2, 0x4920
    beqz v0, L004F115C
    nop
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x108
    daddu a1, s1, zero
    addiu a2, a2, 0x49D0
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x100
    daddu a1, s1, zero
    addiu a2, a2, 0x49E0
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0xF8
    daddu a1, s1, zero
    addiu a2, a2, 0x49F0
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0xF0
    daddu a1, s1, zero
    addiu a2, a2, 0x4950
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lui a2, 0x81
    lui a3, 0x81
    daddu a1, s1, zero
    addiu a0, sp, 0xE8
    addiu a2, a2, 0x4960
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    addiu v1, zero, 0x14
    b L004F115C
    sw v1, 0x67C(s0)
L004F08E8:
    lui a2, 0x81
    sw v0, 0x494(s0)
    addiu a0, sp, 0xD8
    addiu a1, s0, 0x6C8
    sw v0, 0x498(s0)
    jal func_00218A10
    addiu a2, a2, 0x49F0
    jal func_002864C0
    addiu a0, sp, 0xD8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0xD0
    jal func_00287870
    addiu a2, a2, 0x4A00
    jal func_002864C0
    addiu a0, sp, 0xD0
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xE0
    lwc1 $f1, 0xE0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xE4(sp)
    addiu v0, v0, 0x380
    sw v0, 0xD0(sp)
    addiu a0, sp, 0xD0
    swc1 $f1, 0x1D0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x1D4(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    lui a2, 0x81
    addiu a0, sp, 0xC0
    addiu a1, s0, 0x6C8
    jal func_00218A10
    addiu a2, a2, 0x49F0
    jal func_002864C0
    addiu a0, sp, 0xC0
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0xB8
    jal func_00287870
    addiu a2, a2, 0x4A08
    jal func_002864C0
    addiu a0, sp, 0xB8
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xC8
    lwc1 $f1, 0xC8(sp)
    lui v0, 0x85
    lwc1 $f0, 0xCC(sp)
    addiu v0, v0, 0x380
    sw v0, 0xB8(sp)
    addiu a0, sp, 0xB8
    swc1 $f1, 0x1C8(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x1CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lwc1 $f13, 0x1D4(sp)
    addiu a2, zero, 0x1
    lwc1 $f0, 0x1CC(sp)
    lw a0, 0x7AC(s0)
    lwc1 $f1, 0x1C8(sp)
    daddu a1, zero, zero
    lwc1 $f12, 0x1D0(sp)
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
    bnel v0, zero, L004F0A74
    lw a0, 0x7AC(s0)
    lw a0, 0x7AC(s0)
    lwc1 $f12, -0x5784(gp)
    jal func_003444B0
    daddu a1, zero, zero
    lw a0, 0x7AC(s0)
    lwc1 $f12, -0x5780(gp)
    jal func_00344200
    daddu a1, zero, zero
    b L004F0A94
    lw v0, 0x67C(s0)
L004F0A74:
    lwc1 $f12, -0x577C(gp)
    jal func_003444B0
    daddu a1, zero, zero
    lw a0, 0x7AC(s0)
    lwc1 $f12, -0x5778(gp)
    jal func_00344200
    daddu a1, zero, zero
    lw v0, 0x67C(s0)
L004F0A94:
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw v0, -0x52B0(gp)
L004F0AA0:
    bnel v0, zero, L004F0AF4
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004F0AE4
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x76E0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004F0AE4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004F0AF4:
    jal func_000E19A0
    nop
    lw v1, 0x4(s0)
    daddu s1, v0, zero
    addiu v0, zero, 0x2
    bnel v1, v0, L004F0B88
    lw s4, 0x494(s0)
    lui v0, 0x77
    addiu a2, sp, 0x1B8
    lwc1 $f2, -0x7C60(v0)
    addiu a1, s0, 0x6C8
    lui v0, 0x77
    lwc1 $f1, -0x7C5C(v0)
    swc1 $f2, 0x1B8(sp)
    lui v0, 0x77
    lwc1 $f0, -0x7C58(v0)
    swc1 $f1, 0x1BC(sp)
    swc1 $f0, 0x1C0(sp)
    daddu v0, zero, zero
    lw a0, 0x52C(s0)
    dsll32 a3, v0, 24
    lw s3, 0x494(s0)
    jal func_002B99E0
    dsra32 a3, a3, 24
    lw v1, 0x498(s0)
    daddu s4, v0, zero
    beql v1, s4, L004F0B98
    lw s4, 0x494(s0)
    lw v0, 0x494(s0)
    bnel v1, v0, L004F0B78
    addiu v0, zero, -0x1
    sw s4, 0x494(s0)
    addiu v0, zero, -0x1
L004F0B78:
    bne s4, v0, L004F0B98
    sw s4, 0x498(s0)
    b L004F0B98
    lw s4, 0x494(s0)
L004F0B88:
    addiu v0, zero, -0x1
    bne s4, v0, L004F0B98
    daddu s3, s4, zero
    addiu s4, zero, 0x1
L004F0B98:
    lw v1, 0x8(s1)
    andi v0, v1, 0x40
    beql v0, zero, L004F0BCC
    andi v0, v1, 0x80
    addiu v0, zero, -0x1
    bnel s4, v0, L004F0BBC
    addiu v0, zero, 0x1
    b L004F0BF4
    addiu s4, zero, 0x1
L004F0BBC:
    bnel s4, v0, L004F0BF8
    sw s4, 0x494(s0)
    b L004F0BF4
    daddu s4, zero, zero
L004F0BCC:
    beqz v0, L004F0BF4
    nop
    addiu v0, zero, -0x1
    bne s4, v0, L004F0BE8
    nop
    b L004F0BF4
    addiu s4, zero, 0x1
L004F0BE8:
    bnez s4, L004F0BF4
    nop
    addiu s4, zero, 0x1
L004F0BF4:
    sw s4, 0x494(s0)
L004F0BF8:
    beql s4, s3, L004F0D10
    lw v0, 0x8(s1)
    lui v0, 0x77
    lui v1, 0x77
    lwc1 $f2, -0x7C50(v0)
    addiu s2, s0, 0x6C8
    lwc1 $f1, -0x7C4C(v1)
    lui v0, 0x77
    lwc1 $f0, -0x7C48(v0)
    swc1 $f2, 0x1A8(sp)
    swc1 $f1, 0x1AC(sp)
    bltz s4, L004F0CD0
    swc1 $f0, 0x1B0(sp)
    addiu v0, zero, -0x1
    beql s3, v0, L004F0C78
    sll v0, s4, 2
    sll v0, s3, 2
    lui a3, 0x81
    addu v0, v0, sp
    addiu a0, sp, 0xB0
    lw a2, 0x1A8(v0)
    daddu a1, s2, zero
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    sll v0, s4, 2
L004F0C78:
    lui a3, 0x81
    addu v0, v0, sp
    daddu a1, s2, zero
    lw a2, 0x1A8(v0)
    addiu a0, sp, 0xA8
    addiu a3, a3, 0x4460
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4494(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L004F0D0C
    nop
L004F0CD0:
    sll v0, s3, 2
    lui a3, 0x81
    addu v0, v0, sp
    daddu a1, s2, zero
    lw a2, 0x1A8(v0)
    addiu a0, sp, 0xA0
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L004F0D0C:
    lw v0, 0x8(s1)
L004F0D10:
    andi v0, v0, 0x1
    beql v0, zero, L004F0DAC
    lw a0, 0x7AC(s0)
    bltz s4, L004F0DA8
    nop
    lui v0, 0x77
    sll v1, s4, 2
    lwc1 $f0, -0x7C40(v0)
    addu a2, v1, sp
    lui v1, 0x77
    lui a3, 0x81
    lwc1 $f1, -0x7C3C(v1)
    addiu a0, sp, 0x98
    swc1 $f0, 0x198(sp)
    lui v0, 0x77
    lwc1 $f0, -0x7C38(v0)
    addiu a1, s0, 0x6C8
    swc1 $f1, 0x19C(sp)
    addiu a3, a3, 0x4448
    swc1 $f0, 0x1A0(sp)
    lw a2, 0x198(a2)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4484(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
L004F0DA8:
    lw a0, 0x7AC(s0)
L004F0DAC:
    jal func_003400B0
    nop
    b L004F115C
    nop
L004F0DBC:
    lui v1, 0x77
    lwc1 $f2, -0x7C30(v0)
    lui a2, 0x81
    lwc1 $f1, -0x7C2C(v1)
    addiu a0, s0, 0x6C8
    lui v0, 0x77
    lw v1, 0x494(s0)
    lwc1 $f0, -0x7C28(v0)
    swc1 $f2, 0x188(sp)
    swc1 $f1, 0x18C(sp)
    sll v0, v1, 2
    swc1 $f0, 0x190(sp)
    addu v0, v0, sp
    lw a1, 0x188(v0)
    jal func_00217530
    addiu a2, a2, 0x4448
    beql v0, zero, L004F0E10
    lw a0, 0x7AC(s0)
    addiu v0, zero, 0x1E
    sw v0, 0x67C(s0)
    lw a0, 0x7AC(s0)
L004F0E10:
    jal func_003400B0
    nop
    b L004F115C
    nop
L004F0E20:
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x90
    daddu a1, s1, zero
    addiu a2, a2, 0x49D0
    addiu a3, a3, 0x4450
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x88
    daddu a1, s1, zero
    addiu a2, a2, 0x49E0
    addiu a3, a3, 0x4450
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x80
    daddu a1, s1, zero
    addiu a2, a2, 0x49F0
    addiu a3, a3, 0x4450
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lui a2, 0x81
    lui a3, 0x81
    addiu a0, sp, 0x78
    daddu a1, s1, zero
    addiu a2, a2, 0x4950
    addiu a3, a3, 0x4450
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lui a2, 0x81
    lui a3, 0x81
    daddu a1, s1, zero
    addiu a0, sp, 0x70
    addiu a2, a2, 0x4960
    addiu a3, a3, 0x4450
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    lw a0, 0x7AC(s0)
    beql a0, zero, L004F0F58
    lw v1, 0x67C(s0)
    lhu v1, 0x4(a0)
    ori v1, v1, 0x1
    sh v1, 0x4(a0)
    sw zero, 0x7AC(s0)
    lw v1, 0x67C(s0)
L004F0F58:
    addiu v1, v1, 0x1
    b L004F115C
    sw v1, 0x67C(s0)
L004F0F64:
    lui a1, 0x81
    lui a2, 0x81
    addiu a1, a1, 0x49E0
    daddu a0, s1, zero
    jal func_00217530
    addiu a2, a2, 0x4450
    beqz v0, L004F115C
    nop
    jal func_00216E70
    daddu a0, s1, zero
    lui a1, 0x81
    addiu a0, sp, 0x60
    jal func_000DCC90
    addiu a1, a1, 0x49B0
    addiu a0, s0, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0x60
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v1, 0x67C(s0)
    addiu v1, v1, 0x1
    b L004F115C
    sw v1, 0x67C(s0)
L004F0FC4:
    addiu v1, zero, 0x1
    beql a0, v1, L004F0FDC
    lw a0, 0x52C(s0)
    beql a0, zero, L004F115C
    sw a1, 0x67C(s0)
    lw a0, 0x52C(s0)
L004F0FDC:
    lui a1, 0x81
    addiu a1, a1, 0x4458
    jal func_002B9A10
    addiu a2, zero, 0x3
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f2, -0x7C20(v1)
    lwc1 $f1, -0x7C1C(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7C18(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004F115C
    swc1 $f0, 0x7C0(s0)
L004F1014:
    bnel v0, zero, L004F1048
    lw v1, 0x794(s0)
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L004F1040
    daddu s1, v0, zero
    jal FadeAdaptor_Construct
    daddu a0, s1, zero
    lui v0, 0x86
    addiu v0, v0, -0x2DE0
    sw v0, 0x10(s1)
L004F1040:
    sw s1, 0x794(s0)
    lw v1, 0x794(s0)
L004F1048:
    lw v0, 0x7A8(s0)
    sw v1, 0x54(v0)
    lwc1 $f0, -0x5758(gp)
    swc1 $f0, 0x1DC(sp)
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    addiu a1, sp, 0x1DC
    lw a0, 0x794(s0)
    lui v0, 0x3F00
    mtc1 v0, $f12
    lw t9, 0x10(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    lw a0, 0x52C(s0)
    jal func_002B99D0
    addiu a1, zero, 0x1
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw a0, 0x794(s0)
L004F10B8:
    lw t9, 0x10(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    nop
    beqz v0, L004F115C
    nop
    lw v1, 0x67C(s0)
    addiu v1, v1, 0x1
    b L004F115C
    sw v1, 0x67C(s0)
L004F10E0:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036F790
    addiu a1, zero, 0x1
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
    lui v1, 0x77
    sw zero, -0x45C8(gp)
    lwc1 $f2, -0x7C10(v1)
    sw zero, -0x45C4(gp)
    sw zero, -0x45C0(gp)
    sw zero, -0x45BC(gp)
    lui v1, 0x77
    lwc1 $f1, -0x7C0C(v1)
    lui v1, 0x77
    lwc1 $f0, -0x7C08(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    swc1 $f0, 0x7C0(s0)
L004F115C:
    ld ra, 0x50(sp)
L004F1160:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

