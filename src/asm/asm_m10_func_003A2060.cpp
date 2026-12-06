/* ASM FALLBACK: C attempt did not reproduce the original (register/stack allocation) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010D330(void);
extern "C" void func_001ED750(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_00331540(void);
extern "C" void func_0033A1B0(void);
extern "C" void func_0039E110(void);
extern "C" void func_0039F2E0(void);
extern "C" void func_0039F4D0(void);
extern "C" void CockpitHud_PlayVitalMpDamage(void);
extern "C" void func_003A5BC0(void);
extern "C" void func_003A60A0(void);
extern "C" void func_003A64E0(void);
extern "C" void func_003A69E0(void);
extern "C" void func_003A75D0(void);
extern "C" void func_003AAA20(void);
extern "C" void func_003AB960(void);
extern "C" void func_003B13A0(void);
extern "C" void func_003B1580(void);
extern "C" void func_003B4AD0(void);
extern "C" void Message_MsgGetActionLinkInfo_MakeSharedPtr(void);
extern "C" void func_003B7700(void);
extern "C" void func_00444530(void);
extern "C" void func_00444960(void);
extern "C" void func_00444BD0(void);
extern "C" void func_00445500(void);
extern "C" void func_00445610(void);
extern "C" void func_004456E0(void);
extern "C" void func_00681230(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_003A2060(void) {
    addiu sp, sp, -0x260
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a0, 0x10(a1)
    daddu s0, a1, zero
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x88
    bnel v0, zero, L003A2234
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x90
    bnez v0, L003A2230
    nop
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, -0x110
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x220
    addiu a2, a2, -0x110
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x220(sp)
    jal func_003A75D0
    lw a0, 0x50(s1)
    jal func_003B4AD0
    lw a0, 0x50(s1)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L003A2134
    lw v0, 0x50(s1)
    jal func_004456E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
L003A2134:
    addiu a0, sp, 0x218
    addiu a1, s0, 0x10
    addiu a2, s0, 0x14
    jal func_003B7700
    sw zero, 0xB0C(v0)
    lw v1, 0x218(sp)
    lw v0, 0x21C(sp)
    sw v1, 0x210(sp)
    beqz v0, L003A216C
    sw v0, 0x214(sp)
    lw v1, 0x214(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003A216C:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7F
    daddu a3, v0, zero
    addiu a0, s1, 0x20
    addiu a1, a1, 0x1E8
    addiu a2, zero, 0x526
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x210
    lw s2, 0x214(sp)
    beql s2, zero, L003A21E8
    lw s2, 0x21C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A21E4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A21E4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L003A21E4:
    lw s2, 0x21C(sp)
L003A21E8:
    beqz s2, L003A2230
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A2230
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A2230
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L003A2230:
    lw a0, 0x10(s0)
L003A2234:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x98
    bnel v0, zero, L003A2354
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x90
    bnez v0, L003A2350
    nop
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beqz v0, L003A22C0
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnez v0, L003A22A4
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, 0xA0
    b L003A22B8
    lw v0, 0x50(s1)
L003A22A4:
    lui a1, 0x7F
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, 0xB0
    lw v0, 0x50(s1)
L003A22B8:
    b L003A22FC
    addiu s2, v0, 0x854
L003A22C0:
    lui a1, 0x7F
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, 0xC0
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003A22F8
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    b L003A22FC
    addiu s2, v0, 0xA98
    lw v0, 0x50(s1)
L003A22F8:
    addiu s2, v0, 0xB24
L003A22FC:
    daddu a0, s2, zero
    jal func_00217920
    addiu a1, sp, 0x90
    lui a3, 0x7F
    daddu a1, s2, zero
    addiu a0, sp, 0x208
    addiu a2, sp, 0x90
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x208
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x208(sp)
    lwc1 $f1, -0x636C(gp)
    lw v0, 0x50(s1)
    lwc1 $f0, -0x75C8(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xA70(v0)
L003A2350:
    lw a0, 0x10(s0)
L003A2354:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0xD0
    bnel v0, zero, L003A23D8
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0xD8
    bnel v0, zero, L003A238C
    lw a0, 0x14(s0)
    jal func_00444960
    lw a0, 0x50(s1)
    lw a0, 0x14(s0)
L003A238C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0xE0
    bnel v0, zero, L003A23AC
    lw a0, 0x14(s0)
    jal func_00444530
    lw a0, 0x50(s1)
    lw a0, 0x14(s0)
L003A23AC:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0xF0
    bnel v0, zero, L003A23CC
    lw a0, 0x50(s1)
    jal func_00444BD0
    lw a0, 0x50(s1)
    lw a0, 0x50(s1)
L003A23CC:
    jal func_00445500
    lw a1, 0x14(s0)
    lw a0, 0x10(s0)
L003A23D8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x100
    bnel v0, zero, L003A23F8
    lw a0, 0x10(s0)
    jal func_003AB960
    daddu a0, s1, zero
    lw a0, 0x10(s0)
L003A23F8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x110
    bnel v0, zero, L003A243C
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x120
    bnez v0, L003A2438
    nop
    lw a0, -0x4B2C(gp)
    beqz a0, L003A2438
    nop
    jal func_00331540
    nop
L003A2438:
    lw a0, 0x10(s0)
L003A243C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x128
    bnel v0, zero, L003A24A8
    lw a0, 0x14(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0xD8
    bnez v0, L003A24A4
    nop
    lbu v0, -0x6368(gp)
    beql v0, zero, L003A2494
    lw a0, 0x50(s1)
    lw a0, -0x4B2C(gp)
    beqz a0, L003A24A4
    nop
    jal func_0033A1B0
    nop
    b L003A24A4
    nop
    lw a0, 0x50(s1)
L003A2494:
    jal func_0039E110
    nop
    jal func_003AAA20
    lw a0, 0x50(s1)
L003A24A4:
    lw a0, 0x14(s0)
L003A24A8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x130
    bnel v0, zero, L003A2500
    lw a0, 0x10(s0)
    lw a0, 0x10(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x138
    bnel v0, zero, L003A24E0
    lw a0, 0x10(s0)
    jal func_003A5BC0
    lw a0, 0x50(s1)
    lw a0, 0x10(s0)
L003A24E0:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x140
    bnez v0, L003A24FC
    nop
    jal func_003A60A0
    lw a0, 0x50(s1)
L003A24FC:
    lw a0, 0x10(s0)
L003A2500:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x148
    bnel v0, zero, L003A2654
    lw a0, 0x10(s0)
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    bnel v1, zero, L003A39BC
    ld ra, 0x40(sp)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x150
    bnel v0, zero, L003A2644
    lw a0, 0x14(s0)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x160
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x170
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    daddu a2, zero, zero
    sb zero, -0x4940(gp)
    jal func_001ED790
    sb zero, -0x491C(gp)
    beqz v0, L003A2640
    nop
    lui v1, 0x85
    sw zero, 0x50(sp)
    addiu v1, v1, 0x6388
    daddu a0, v0, zero
    sw v1, 0x5C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0xA8(t9)
    jalr ra, t9
    addiu a1, sp, 0x50
    lw v1, 0x6C(sp)
    lw v0, 0x68(sp)
    subu v0, v1, v0
    addiu s2, v0, -0x1
    bgezl s2, L003A25C8
    lw v0, 0x50(s1)
    daddu s2, zero, zero
    lw v0, 0x50(s1)
L003A25C8:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, 0x180
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x200
    addiu a2, a2, 0x180
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x200(sp)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s2, zero
    addiu a1, a1, 0x180
    lw a0, 0x870(v0)
    jal func_00218A70
    addiu a2, a2, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x5C(sp)
L003A2640:
    lw a0, 0x14(s0)
L003A2644:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1A0
    lw a0, 0x10(s0)
L003A2654:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1B0
    bnel v0, zero, L003A26C8
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1B8
    bnel v0, zero, L003A268C
    lw a0, 0x14(s0)
    jal CockpitHud_PlayVitalMpDamage
    lw a0, 0x50(s1)
    lw a0, 0x14(s0)
L003A268C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1C0
    bnez v0, L003A26C4
    nop
    jal func_003A64E0
    lw a0, 0x50(s1)
    lw v1, -0x5028(gp)
    lw v0, 0x50(s1)
    lw v1, 0x164(v1)
    addiu v1, v1, -0x1
    sw v1, 0xA54(v0)
    jal func_003A69E0
    lw a0, 0x50(s1)
L003A26C4:
    lw a0, 0x10(s0)
L003A26C8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1D0
    bnel v0, zero, L003A2704
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1D8
    bnez v0, L003A2700
    nop
    lw v0, 0x50(s1)
    addiu v1, zero, 0x1
    sw v1, 0xBF0(v0)
L003A2700:
    lw a0, 0x10(s0)
L003A2704:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1E0
    bnel v0, zero, L003A2B30
    lw a0, 0x10(s0)
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    bnez v1, L003A39B8
    nop
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x70
    bnel v0, zero, L003A274C
    lw v0, 0x50(s1)
    b L003A39B8
    addiu v0, zero, 0x1
    lw v0, 0x50(s1)
L003A274C:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x180
    addiu a0, sp, 0x1F8
    addiu a1, sp, 0x25F
    jal Message_MsgGetActionLinkInfo_MakeSharedPtr
    addiu a2, sp, 0x258
    lw v1, 0x1F8(sp)
    lw v0, 0x1FC(sp)
    sw v1, 0x1F0(sp)
    beqz v0, L003A2790
    sw v0, 0x1F4(sp)
    lw v1, 0x1F4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003A2790:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7F
    daddu a3, v0, zero
    addiu a0, s1, 0x20
    addiu a1, a1, 0x1E8
    addiu a2, zero, 0x5AF
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1F0
    lw s2, 0x1F4(sp)
    beql s2, zero, L003A280C
    lw s2, 0x1FC(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A2808
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A2808
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L003A2808:
    lw s2, 0x1FC(sp)
L003A280C:
    beql s2, zero, L003A2858
    lw a0, 0x50(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A2854
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L003A2854
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L003A2854:
    lw a0, 0x50(s1)
L003A2858:
    jal func_00445610
    lw a1, 0x258(sp)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1F8
    bnel v0, zero, L003A2930
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1E8
    addiu a2, a2, 0x160
    addiu a3, a3, 0x200
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1E8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E8(sp)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x160
    addiu v0, zero, 0x1
    lui a1, 0x7F
    sb v0, -0x4940(gp)
    sb v0, -0x491C(gp)
    lw v0, 0x50(s1)
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, 0x170
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1E0
    addiu a2, a2, 0x170
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E0(sp)
    b L003A2B2C
    nop
    lw v0, 0x50(s1)
L003A2930:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x170
    jal func_003B13A0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, 0x200
    bnel v0, zero, L003A2994
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, 0x208
    beql v0, zero, L003A2A00
    lw v0, 0x258(sp)
    lw v0, 0x50(s1)
L003A2994:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, 0x160
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1D8
    addiu a2, a2, 0x160
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1D8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D8(sp)
    lw a1, 0x258(sp)
    jal func_003B1580
    lw a0, 0x50(s1)
    addiu v0, zero, 0x1
    sb v0, -0x4940(gp)
    b L003A2AAC
    sb v0, -0x491C(gp)
    lw v0, 0x258(sp)
L003A2A00:
    lw a0, 0x50(s1)
    jal func_003B1580
    addiu a1, v0, -0x1
    lw v0, 0x258(sp)
    addiu s2, v0, -0x2
    bgezl s2, L003A2A24
    slti at, s2, 0x6
    daddu s2, zero, zero
    slti at, s2, 0x6
L003A2A24:
    bnez at, L003A2A30
    nop
    addiu s2, zero, 0x5
L003A2A30:
    lui a1, 0x7F
    addiu a0, sp, 0x248
    jal func_000DCC90
    addiu a1, a1, 0x210
    addiu v0, s2, 0x31
    addiu a0, sp, 0x248
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x248(sp)
    andi v0, v0, 0x1
    beqz v0, L003A2A6C
    lw v1, 0x50(s1)
    b L003A2A70
    lw a3, 0x250(sp)
L003A2A6C:
    addiu a3, sp, 0x249
L003A2A70:
    lw a1, 0x870(v1)
    lui a2, 0x7F
    addiu a0, sp, 0x1D0
    addiu a2, a2, 0x160
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D0(sp)
    addiu a0, sp, 0x248
    jal func_000D2760
    addiu a1, zero, -0x1
L003A2AAC:
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x220
    bnel v0, zero, L003A2AE8
    lw a0, 0x14(s0)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    addiu a2, a2, 0x228
    lw a0, 0x870(v0)
    jal func_00218A70
    daddu a3, zero, zero
    lw a0, 0x14(s0)
L003A2AE8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1F8
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x238
    bnez v0, L003A2B2C
    nop
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    addiu a2, a2, 0x228
    lw a0, 0x870(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
L003A2B2C:
    lw a0, 0x10(s0)
L003A2B30:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x240
    bnel v0, zero, L003A33A8
    lw a0, 0x10(s0)
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    bnez v1, L003A39B8
    nop
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x118
    bnel v0, zero, L003A2B80
    lw s2, 0x50(s1)
    lw v1, 0x50(s1)
    addiu a0, zero, 0x1
    b L003A39B8
    sb a0, 0xB88(v1)
    lw s2, 0x50(s1)
L003A2B80:
    b L003A2C04
    daddu s3, zero, zero
L003A2B88:
    lui a1, 0x7F
    addiu a0, sp, 0xC8
    jal func_000DCC90
    addiu a1, a1, -0xD0
    addiu v0, s3, 0x31
    addiu a0, sp, 0xC8
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0xC8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A2BC8
    addiu a1, sp, 0xC9
    b L003A2BC8
    lw a1, 0xD0(sp)
    addiu a1, sp, 0xC9
L003A2BC8:
    lui a2, 0x7F
    addiu a0, s2, 0x7C4
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A2BF8
    addiu a0, sp, 0xC8
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003A2C14
    daddiu s2, zero, 0x1
    addiu a0, sp, 0xC8
L003A2BF8:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L003A2C04:
    sltiu v0, s3, 0x8
    bnez v0, L003A2B88
    nop
    daddu s2, zero, zero
L003A2C14:
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x248
    bnel v0, zero, L003A2D04
    lw a0, 0x14(s0)
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003A2C54
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    addiu v1, zero, 0x1
    sb v1, 0xA46(v0)
    lw a0, 0x50(s1)
L003A2C54:
    jal func_0039F2E0
    nop
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x250
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A2CC0
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1C8
    addiu a2, a2, 0x250
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1C8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C8(sp)
    b L003A2CF8
    nop
    lw v0, 0x50(s1)
L003A2CC0:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1C0
    addiu a2, a2, 0x250
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C0(sp)
L003A2CF8:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A2D04:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x268
    bnel v0, zero, L003A2DC8
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x270
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A2D84
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1B8
    addiu a2, a2, 0x270
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1B8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B8(sp)
    b L003A2DBC
    nop
    lw v0, 0x50(s1)
L003A2D84:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1B0
    addiu a2, a2, 0x270
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B0(sp)
L003A2DBC:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A2DC8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x288
    bnel v0, zero, L003A2E8C
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x2A0
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A2E48
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1A8
    addiu a2, a2, 0x2A0
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1A8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A8(sp)
    b L003A2E80
    nop
    lw v0, 0x50(s1)
L003A2E48:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1A0
    addiu a2, a2, 0x2A0
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A0(sp)
L003A2E80:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A2E8C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x2B8
    bnel v0, zero, L003A2F50
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x2C0
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A2F0C
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x198
    addiu a2, a2, 0x2C0
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x198
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x198(sp)
    b L003A2F44
    nop
    lw v0, 0x50(s1)
L003A2F0C:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x190
    addiu a2, a2, 0x2C0
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x190(sp)
L003A2F44:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A2F50:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x2D8
    bnel v0, zero, L003A3014
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x2E0
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A2FD0
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x188
    addiu a2, a2, 0x2E0
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x188
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x188(sp)
    b L003A3008
    nop
    lw v0, 0x50(s1)
L003A2FD0:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x180
    addiu a2, a2, 0x2E0
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x180(sp)
L003A3008:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A3014:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x2F8
    bnel v0, zero, L003A30D8
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x300
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A3094
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x178
    addiu a2, a2, 0x300
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x178
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x178(sp)
    b L003A30CC
    nop
    lw v0, 0x50(s1)
L003A3094:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x170
    addiu a2, a2, 0x300
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x170(sp)
L003A30CC:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A30D8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x318
    bnel v0, zero, L003A319C
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x320
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A3158
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x168
    addiu a2, a2, 0x320
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x168
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x168(sp)
    b L003A3190
    nop
    lw v0, 0x50(s1)
L003A3158:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x160
    addiu a2, a2, 0x320
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x160(sp)
L003A3190:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A319C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x338
    bnel v0, zero, L003A3260
    lw a0, 0x14(s0)
    jal func_0039F2E0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    addiu a1, a1, 0x340
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s2, zero, L003A321C
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x158
    addiu a2, a2, 0x340
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x158
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x158(sp)
    b L003A3254
    nop
    lw v0, 0x50(s1)
L003A321C:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x150
    addiu a2, a2, 0x340
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x150(sp)
L003A3254:
    b L003A39B8
    nop
    lw a0, 0x14(s0)
L003A3260:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x358
    bnez v0, L003A33A4
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003A3298
    daddu s0, zero, zero
    lw v0, 0x50(s1)
    sb zero, 0xA46(v0)
    daddu s0, zero, zero
L003A3298:
    lui a1, 0x7F
    addiu a0, sp, 0x238
    jal func_000DCC90
    addiu a1, a1, -0xD0
    addiu v0, s0, 0x31
    addiu a0, sp, 0x238
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x238(sp)
    andi v0, v0, 0x1
    beqz v0, L003A32D4
    lw v1, 0x50(s1)
    b L003A32D8
    lw a1, 0x240(sp)
L003A32D4:
    addiu a1, sp, 0x239
L003A32D8:
    lui a2, 0x7F
    addiu a0, v1, 0x7C4
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A3340
    addiu a0, sp, 0x238
    lw v0, 0x238(sp)
    andi v0, v0, 0x1
    beqz v0, L003A3308
    lw v1, 0x50(s1)
    b L003A330C
    lw a2, 0x240(sp)
L003A3308:
    addiu a2, sp, 0x239
L003A330C:
    lui a3, 0x7F
    addiu a1, v1, 0x7C4
    addiu a0, sp, 0x148
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x148
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x148(sp)
    addiu a0, sp, 0x238
L003A3340:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
    sltiu v1, s0, 0x8
    bnez v1, L003A3298
    nop
    beqz s2, L003A39B8
    nop
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x140
    addiu a2, a2, -0xB0
    addiu a3, a3, -0x130
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x140(sp)
    b L003A39B8
    nop
L003A33A4:
    lw a0, 0x10(s0)
L003A33A8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x360
    bnel v0, zero, L003A37AC
    lw a0, 0x10(s0)
    lw s2, 0x50(s1)
    b L003A3444
    daddu s3, zero, zero
L003A33C8:
    lui a1, 0x7F
    addiu a0, sp, 0xB8
    jal func_000DCC90
    addiu a1, a1, -0x98
    addiu v0, s3, 0x31
    addiu a0, sp, 0xB8
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0xB8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A3408
    addiu a1, sp, 0xB9
    b L003A3408
    lw a1, 0xC0(sp)
    addiu a1, sp, 0xB9
L003A3408:
    lw a0, 0x87C(s2)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A3438
    addiu a0, sp, 0xB8
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003A3454
    daddiu s2, zero, 0x1
    addiu a0, sp, 0xB8
L003A3438:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L003A3444:
    sltiu v0, s3, 0x3
    bnez v0, L003A33C8
    nop
    daddu s2, zero, zero
L003A3454:
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x368
    bnel v0, zero, L003A3514
    lw a0, 0x14(s0)
    jal func_0039F4D0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x370
    beql s2, zero, L003A34D8
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x138
    addiu a2, a2, 0x370
    addiu a3, a3, -0x118
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x138
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x138(sp)
    b L003A3510
    nop
    lw v0, 0x50(s1)
L003A34D8:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x130
    addiu a2, a2, 0x370
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x130(sp)
L003A3510:
    lw a0, 0x14(s0)
L003A3514:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x380
    bnel v0, zero, L003A35D0
    lw a0, 0x14(s0)
    jal func_0039F4D0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x388
    beql s2, zero, L003A3594
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x128
    addiu a2, a2, 0x388
    addiu a3, a3, -0x118
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
    b L003A35CC
    nop
    lw v0, 0x50(s1)
L003A3594:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x120
    addiu a2, a2, 0x388
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
L003A35CC:
    lw a0, 0x14(s0)
L003A35D0:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x398
    bnel v0, zero, L003A368C
    lw a0, 0x14(s0)
    jal func_0039F4D0
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x3A0
    beql s2, zero, L003A3650
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x118
    addiu a2, a2, 0x3A0
    addiu a3, a3, -0x118
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    b L003A3688
    nop
    lw v0, 0x50(s1)
L003A3650:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x110
    addiu a2, a2, 0x3A0
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
L003A3688:
    lw a0, 0x14(s0)
L003A368C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x358
    bnez v0, L003A37A8
    nop
    daddu s3, zero, zero
L003A36A4:
    lui a1, 0x7F
    addiu a0, sp, 0x228
    jal func_000DCC90
    addiu a1, a1, -0x98
    addiu v0, s3, 0x31
    addiu a0, sp, 0x228
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x228(sp)
    andi v0, v0, 0x1
    beqz v0, L003A36E0
    lw v1, 0x50(s1)
    b L003A36E4
    lw a1, 0x230(sp)
L003A36E0:
    addiu a1, sp, 0x229
L003A36E4:
    lw a0, 0x87C(v1)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A374C
    addiu a0, sp, 0x228
    lw v0, 0x228(sp)
    andi v0, v0, 0x1
    beqz v0, L003A3714
    lw v1, 0x50(s1)
    b L003A3718
    lw a2, 0x230(sp)
L003A3714:
    addiu a2, sp, 0x229
L003A3718:
    lw a1, 0x87C(v1)
    lui a3, 0x7F
    addiu a0, sp, 0x108
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    addiu a0, sp, 0x228
L003A374C:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
    sltiu v0, s3, 0x3
    bnez v0, L003A36A4
    nop
    beqz s2, L003A37A8
    nop
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x100
    addiu a2, a2, -0xB0
    addiu a3, a3, -0x130
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
L003A37A8:
    lw a0, 0x10(s0)
L003A37AC:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x3B0
    bnel v0, zero, L003A38E4
    lw a0, 0x10(s0)
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x128
    bnel v0, zero, L003A3834
    lw a0, 0x14(s0)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, -0x88
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a2, a2, -0x88
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    b L003A38E0
    nop
    lw a0, 0x14(s0)
L003A3834:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x78
    bnel v0, zero, L003A3890
    lw a0, 0x14(s0)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF0
    addiu a2, a2, -0x88
    addiu a3, a3, -0x78
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    b L003A38E0
    nop
    lw a0, 0x14(s0)
L003A3890:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x130
    bnez v0, L003A38E0
    nop
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a2, a2, -0x88
    addiu a3, a3, -0x130
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
L003A38E0:
    lw a0, 0x10(s0)
L003A38E4:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x3C0
    bnel v0, zero, L003A39B8
    addiu v0, zero, 0x1
    lw a0, 0x14(s0)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x3C8
    bnel v0, zero, L003A3964
    lw a0, 0x14(s0)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x3D0
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE0
    addiu a2, a2, 0x3D0
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    lw a0, 0x14(s0)
L003A3964:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1B8
    bnez v0, L003A39B4
    nop
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD8
    addiu a2, a2, 0x3D8
    addiu a3, a3, 0x3E0
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
L003A39B4:
    addiu v0, zero, 0x1
L003A39B8:
    ld ra, 0x40(sp)
L003A39BC:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x260
}
#pragma schedule on

