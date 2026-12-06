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
extern "C" void func_00444530(void);
extern "C" void func_00444960(void);
extern "C" void func_00444BD0(void);
extern "C" void func_00445500(void);
extern "C" void func_00445610(void);
extern "C" void func_004456E0(void);
extern "C" void func_00681230(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void CsdDisp_HandleEvent(void) {
    addiu sp, sp, -0x260
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    lui a1, 0x7F
    daddu s0, a2, zero
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x88
    bnez v0, L003A0850
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x90
    bnez v0, L003A0850
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, -0x110
    lw v0, 0x50(s2)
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
    lw a0, 0x50(s2)
    jal func_003B4AD0
    lw a0, 0x50(s2)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L003A084C
    lw v0, 0x50(s2)
    jal func_004456E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
L003A084C:
    sw zero, 0xB0C(v0)
L003A0850:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x98
    bnez v0, L003A0970
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x90
    bnez v0, L003A0970
    nop
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beqz v0, L003A08E0
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnez v0, L003A08C4
    nop
    lui a1, 0x7F
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, 0xA0
    b L003A08D8
    lw v0, 0x50(s2)
L003A08C4:
    lui a1, 0x7F
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, 0xB0
    lw v0, 0x50(s2)
L003A08D8:
    b L003A091C
    addiu s3, v0, 0x854
L003A08E0:
    lui a1, 0x7F
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, 0xC0
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003A0918
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    b L003A091C
    addiu s3, v0, 0xA98
    lw v0, 0x50(s2)
L003A0918:
    addiu s3, v0, 0xB24
L003A091C:
    daddu a0, s3, zero
    jal func_00217920
    addiu a1, sp, 0xA0
    lui a3, 0x7F
    daddu a1, s3, zero
    addiu a0, sp, 0x218
    addiu a2, sp, 0xA0
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x218
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x218(sp)
    lwc1 $f1, -0x6374(gp)
    lw v0, 0x50(s2)
    lwc1 $f0, -0x75C8(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xA70(v0)
L003A0970:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0xD0
    bnez v0, L003A09F4
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0xD8
    bnez v0, L003A09A8
    nop
    jal func_00444960
    lw a0, 0x50(s2)
L003A09A8:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0xE0
    bnez v0, L003A09C8
    nop
    jal func_00444530
    lw a0, 0x50(s2)
L003A09C8:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0xF0
    bnel v0, zero, L003A09EC
    lw a0, 0x50(s2)
    jal func_00444BD0
    lw a0, 0x50(s2)
    lw a0, 0x50(s2)
L003A09EC:
    jal func_00445500
    daddu a1, s0, zero
L003A09F4:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x100
    bnez v0, L003A0A14
    nop
    jal func_003AB960
    daddu a0, s2, zero
L003A0A14:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x110
    bnez v0, L003A0A58
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x120
    bnez v0, L003A0A58
    nop
    lw a0, -0x4B2C(gp)
    beqz a0, L003A0A58
    nop
    jal func_00331540
    nop
L003A0A58:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x128
    bnez v0, L003A0AC4
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0xD8
    bnez v0, L003A0AC4
    nop
    lbu v0, -0x6370(gp)
    beql v0, zero, L003A0AB4
    lw a0, 0x50(s2)
    lw a0, -0x4B2C(gp)
    beqz a0, L003A0AC4
    nop
    jal func_0033A1B0
    nop
    b L003A0AC4
    nop
    lw a0, 0x50(s2)
L003A0AB4:
    jal func_0039E110
    nop
    jal func_003AAA20
    lw a0, 0x50(s2)
L003A0AC4:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x130
    bnez v0, L003A0B1C
    nop
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x138
    bnez v0, L003A0AFC
    nop
    jal func_003A5BC0
    lw a0, 0x50(s2)
L003A0AFC:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x140
    bnez v0, L003A0B1C
    nop
    jal func_003A60A0
    lw a0, 0x50(s2)
L003A0B1C:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x148
    bnez v0, L003A0C70
    nop
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    bnel v1, zero, L003A1FD0
    ld ra, 0x50(sp)
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x150
    bnez v0, L003A0C60
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x160
    lw v0, 0x50(s2)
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
    beqz v0, L003A0C60
    nop
    lui v1, 0x85
    sw zero, 0x60(sp)
    addiu v1, v1, 0x6388
    daddu a0, v0, zero
    sw v1, 0x6C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0xA8(t9)
    jalr ra, t9
    addiu a1, sp, 0x60
    lw v1, 0x7C(sp)
    lw v0, 0x78(sp)
    subu v0, v1, v0
    addiu s3, v0, -0x1
    bgezl s3, L003A0BE8
    lw v0, 0x50(s2)
    daddu s3, zero, zero
    lw v0, 0x50(s2)
L003A0BE8:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, 0x180
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x210
    addiu a2, a2, 0x180
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x210(sp)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s3, zero
    addiu a1, a1, 0x180
    lw a0, 0x870(v0)
    jal func_00218A70
    addiu a2, a2, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x6C(sp)
L003A0C60:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1A0
L003A0C70:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x1B0
    bnez v0, L003A0CE4
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1B8
    bnez v0, L003A0CA8
    nop
    jal CockpitHud_PlayVitalMpDamage
    lw a0, 0x50(s2)
L003A0CA8:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1C0
    bnez v0, L003A0CE4
    nop
    jal func_003A64E0
    lw a0, 0x50(s2)
    lw v1, -0x5028(gp)
    lw v0, 0x50(s2)
    lw v1, 0x164(v1)
    addiu v1, v1, -0x1
    sw v1, 0xA54(v0)
    jal func_003A69E0
    lw a0, 0x50(s2)
L003A0CE4:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x1D0
    bnez v0, L003A0D20
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1D8
    bnez v0, L003A0D20
    nop
    lw v0, 0x50(s2)
    addiu v1, zero, 0x1
    sw v1, 0xBF0(v0)
L003A0D20:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x1E0
    bnez v0, L003A1144
    nop
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    bnez v1, L003A1FCC
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, -0x70
    beqz v0, L003A1FCC
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x180
    addiu a0, sp, 0x208
    addiu a1, sp, 0x25F
    jal Message_MsgGetActionLinkInfo_MakeSharedPtr
    addiu a2, sp, 0x258
    lw v1, 0x208(sp)
    lw v0, 0x20C(sp)
    sw v1, 0x200(sp)
    beqz v0, L003A0DA8
    sw v0, 0x204(sp)
    lw v1, 0x204(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003A0DA8:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7F
    daddu a3, v0, zero
    addiu a0, s2, 0x20
    addiu a1, a1, 0x1E8
    addiu a2, zero, 0x437
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x200
    lw s3, 0x204(sp)
    beql s3, zero, L003A0E24
    lw s3, 0x20C(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003A0E20
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003A0E20
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003A0E20:
    lw s3, 0x20C(sp)
L003A0E24:
    beql s3, zero, L003A0E70
    lw a0, 0x50(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003A0E6C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003A0E6C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003A0E6C:
    lw a0, 0x50(s2)
L003A0E70:
    jal func_00445610
    lw a1, 0x258(sp)
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1F8
    bnel v0, zero, L003A0F48
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1F8
    addiu a2, a2, 0x160
    addiu a3, a3, 0x200
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1F8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1F8(sp)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x160
    addiu v0, zero, 0x1
    lui a1, 0x7F
    sb v0, -0x4940(gp)
    sb v0, -0x491C(gp)
    lw v0, 0x50(s2)
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, 0x170
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1F0
    addiu a2, a2, 0x170
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1F0(sp)
    b L003A1144
    nop
    lw v0, 0x50(s2)
L003A0F48:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x170
    jal func_003B13A0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, 0x200
    bnel v0, zero, L003A0FAC
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, 0x208
    beql v0, zero, L003A1018
    lw v0, 0x258(sp)
    lw v0, 0x50(s2)
L003A0FAC:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_00217920
    addiu a1, a1, 0x160
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1E8
    addiu a2, a2, 0x160
    addiu a3, a3, -0x128
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1E8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E8(sp)
    lw a1, 0x258(sp)
    jal func_003B1580
    lw a0, 0x50(s2)
    addiu v0, zero, 0x1
    sb v0, -0x4940(gp)
    b L003A10C4
    sb v0, -0x491C(gp)
    lw v0, 0x258(sp)
L003A1018:
    lw a0, 0x50(s2)
    jal func_003B1580
    addiu a1, v0, -0x1
    lw v0, 0x258(sp)
    addiu s3, v0, -0x2
    bgezl s3, L003A103C
    slti at, s3, 0x6
    daddu s3, zero, zero
    slti at, s3, 0x6
L003A103C:
    bnez at, L003A1048
    nop
    addiu s3, zero, 0x5
L003A1048:
    lui a1, 0x7F
    addiu a0, sp, 0x248
    jal func_000DCC90
    addiu a1, a1, 0x210
    addiu v0, s3, 0x31
    addiu a0, sp, 0x248
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x248(sp)
    andi v0, v0, 0x1
    beqz v0, L003A1084
    lw v1, 0x50(s2)
    b L003A1088
    lw a3, 0x250(sp)
L003A1084:
    addiu a3, sp, 0x249
L003A1088:
    lw a1, 0x870(v1)
    lui a2, 0x7F
    addiu a0, sp, 0x1E0
    addiu a2, a2, 0x160
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E0(sp)
    addiu a0, sp, 0x248
    jal func_000D2760
    addiu a1, zero, -0x1
L003A10C4:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x220
    bnez v0, L003A10FC
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    addiu a2, a2, 0x228
    lw a0, 0x870(v0)
    jal func_00218A70
    daddu a3, zero, zero
L003A10FC:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1F8
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x238
    bnez v0, L003A1144
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    addiu a2, a2, 0x228
    lw a0, 0x870(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
L003A1144:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x240
    bnez v0, L003A19BC
    nop
    lw v1, -0x5028(gp)
    lw v1, 0x34(v1)
    bnez v1, L003A1FCC
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, -0x118
    bnel v0, zero, L003A1198
    lw s3, 0x50(s2)
    lw v1, 0x50(s2)
    addiu a0, zero, 0x1
    b L003A1FCC
    sb a0, 0xB88(v1)
    lw s3, 0x50(s2)
L003A1198:
    b L003A121C
    daddu s4, zero, zero
L003A11A0:
    lui a1, 0x7F
    addiu a0, sp, 0xD8
    jal func_000DCC90
    addiu a1, a1, -0xD0
    addiu v0, s4, 0x31
    addiu a0, sp, 0xD8
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0xD8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A11E0
    addiu a1, sp, 0xD9
    b L003A11E0
    lw a1, 0xE0(sp)
    addiu a1, sp, 0xD9
L003A11E0:
    lui a2, 0x7F
    addiu a0, s3, 0x7C4
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A1210
    addiu a0, sp, 0xD8
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003A122C
    daddiu s3, zero, 0x1
    addiu a0, sp, 0xD8
L003A1210:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s4, s4, 0x1
L003A121C:
    sltiu v0, s4, 0x8
    bnez v0, L003A11A0
    nop
    daddu s3, zero, zero
L003A122C:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x248
    bnez v0, L003A1318
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003A126C
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    addiu v1, zero, 0x1
    sb v1, 0xA46(v0)
    lw a0, 0x50(s2)
L003A126C:
    jal func_0039F2E0
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x250
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A12D8
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1D8
    addiu a2, a2, 0x250
    addiu a3, a3, -0x118
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1D8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D8(sp)
    b L003A1310
    nop
    lw v0, 0x50(s2)
L003A12D8:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1D0
    addiu a2, a2, 0x250
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D0(sp)
L003A1310:
    b L003A1FCC
    nop
L003A1318:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x268
    bnez v0, L003A13DC
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x270
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A139C
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1C8
    addiu a2, a2, 0x270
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
    b L003A13D4
    nop
    lw v0, 0x50(s2)
L003A139C:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1C0
    addiu a2, a2, 0x270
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
L003A13D4:
    b L003A1FCC
    nop
L003A13DC:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x288
    bnez v0, L003A14A0
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x2A0
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A1460
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1B8
    addiu a2, a2, 0x2A0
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
    b L003A1498
    nop
    lw v0, 0x50(s2)
L003A1460:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1B0
    addiu a2, a2, 0x2A0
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
L003A1498:
    b L003A1FCC
    nop
L003A14A0:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x2B8
    bnez v0, L003A1564
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x2C0
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A1524
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1A8
    addiu a2, a2, 0x2C0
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
    b L003A155C
    nop
    lw v0, 0x50(s2)
L003A1524:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x1A0
    addiu a2, a2, 0x2C0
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
L003A155C:
    b L003A1FCC
    nop
L003A1564:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x2D8
    bnez v0, L003A1628
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x2E0
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A15E8
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x198
    addiu a2, a2, 0x2E0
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
    b L003A1620
    nop
    lw v0, 0x50(s2)
L003A15E8:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x190
    addiu a2, a2, 0x2E0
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
L003A1620:
    b L003A1FCC
    nop
L003A1628:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x2F8
    bnez v0, L003A16EC
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x300
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A16AC
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x188
    addiu a2, a2, 0x300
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
    b L003A16E4
    nop
    lw v0, 0x50(s2)
L003A16AC:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x180
    addiu a2, a2, 0x300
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
L003A16E4:
    b L003A1FCC
    nop
L003A16EC:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x318
    bnez v0, L003A17B0
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x320
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A1770
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x178
    addiu a2, a2, 0x320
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
    b L003A17A8
    nop
    lw v0, 0x50(s2)
L003A1770:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x170
    addiu a2, a2, 0x320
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
L003A17A8:
    b L003A1FCC
    nop
L003A17B0:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x338
    bnez v0, L003A1874
    nop
    jal func_0039F2E0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x340
    jal func_00217920
    addiu a0, v0, 0x7C4
    beql s3, zero, L003A1834
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x168
    addiu a2, a2, 0x340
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
    b L003A186C
    nop
    lw v0, 0x50(s2)
L003A1834:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x160
    addiu a2, a2, 0x340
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
L003A186C:
    b L003A1FCC
    nop
L003A1874:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x358
    bnez v0, L003A19BC
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003A18B0
    daddu s0, zero, zero
    lw v0, 0x50(s2)
    sb zero, 0xA46(v0)
    daddu s0, zero, zero
L003A18B0:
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
    beqz v0, L003A18EC
    lw v1, 0x50(s2)
    b L003A18F0
    lw a1, 0x240(sp)
L003A18EC:
    addiu a1, sp, 0x239
L003A18F0:
    lui a2, 0x7F
    addiu a0, v1, 0x7C4
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A1958
    addiu a0, sp, 0x238
    lw v0, 0x238(sp)
    andi v0, v0, 0x1
    beqz v0, L003A1920
    lw v1, 0x50(s2)
    b L003A1924
    lw a2, 0x240(sp)
L003A1920:
    addiu a2, sp, 0x239
L003A1924:
    lui a3, 0x7F
    addiu a1, v1, 0x7C4
    addiu a0, sp, 0x158
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x158
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x158(sp)
    addiu a0, sp, 0x238
L003A1958:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
    sltiu v1, s0, 0x8
    bnez v1, L003A18B0
    nop
    beqz s3, L003A1FCC
    nop
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x150
    addiu a2, a2, -0xB0
    addiu a3, a3, -0x130
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x7C4
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x150(sp)
    b L003A1FCC
    nop
L003A19BC:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x360
    bnez v0, L003A1DC0
    nop
    lw s3, 0x50(s2)
    b L003A1A5C
    daddu s4, zero, zero
L003A19E0:
    lui a1, 0x7F
    addiu a0, sp, 0xC8
    jal func_000DCC90
    addiu a1, a1, -0x98
    addiu v0, s4, 0x31
    addiu a0, sp, 0xC8
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0xC8(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003A1A20
    addiu a1, sp, 0xC9
    b L003A1A20
    lw a1, 0xD0(sp)
    addiu a1, sp, 0xC9
L003A1A20:
    lw a0, 0x87C(s3)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A1A50
    addiu a0, sp, 0xC8
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003A1A6C
    daddiu s3, zero, 0x1
    addiu a0, sp, 0xC8
L003A1A50:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s4, s4, 0x1
L003A1A5C:
    sltiu v0, s4, 0x3
    bnez v0, L003A19E0
    nop
    daddu s3, zero, zero
L003A1A6C:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x368
    bnez v0, L003A1B28
    nop
    jal func_0039F4D0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x370
    beql s3, zero, L003A1AF0
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x148
    addiu a2, a2, 0x370
    addiu a3, a3, -0x118
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x148
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x148(sp)
    b L003A1B28
    nop
    lw v0, 0x50(s2)
L003A1AF0:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x140
    addiu a2, a2, 0x370
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x140(sp)
L003A1B28:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x380
    bnez v0, L003A1BE4
    nop
    jal func_0039F4D0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x388
    beql s3, zero, L003A1BAC
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x138
    addiu a2, a2, 0x388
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
    b L003A1BE4
    nop
    lw v0, 0x50(s2)
L003A1BAC:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x130
    addiu a2, a2, 0x388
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
L003A1BE4:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x398
    bnez v0, L003A1CA0
    nop
    jal func_0039F4D0
    lw a0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x3A0
    beql s3, zero, L003A1C68
    lw v0, 0x50(s2)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x128
    addiu a2, a2, 0x3A0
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
    b L003A1CA0
    nop
    lw v0, 0x50(s2)
L003A1C68:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x120
    addiu a2, a2, 0x3A0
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
L003A1CA0:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x358
    bnez v0, L003A1DC0
    nop
    daddu s4, zero, zero
L003A1CBC:
    lui a1, 0x7F
    addiu a0, sp, 0x228
    jal func_000DCC90
    addiu a1, a1, -0x98
    addiu v0, s4, 0x31
    addiu a0, sp, 0x228
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x228(sp)
    andi v0, v0, 0x1
    beqz v0, L003A1CF8
    lw v1, 0x50(s2)
    b L003A1CFC
    lw a1, 0x230(sp)
L003A1CF8:
    addiu a1, sp, 0x229
L003A1CFC:
    lw a0, 0x87C(v1)
    lui a2, 0x7F
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003A1D64
    addiu a0, sp, 0x228
    lw v0, 0x228(sp)
    andi v0, v0, 0x1
    beqz v0, L003A1D2C
    lw v1, 0x50(s2)
    b L003A1D30
    lw a2, 0x230(sp)
L003A1D2C:
    addiu a2, sp, 0x229
L003A1D30:
    lw a1, 0x87C(v1)
    lui a3, 0x7F
    addiu a0, sp, 0x118
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    addiu a0, sp, 0x228
L003A1D64:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s4, s4, 0x1
    sltiu v0, s4, 0x3
    bnez v0, L003A1CBC
    nop
    beqz s3, L003A1DC0
    nop
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x110
    addiu a2, a2, -0xB0
    addiu a3, a3, -0x130
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
L003A1DC0:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x3B0
    bnez v0, L003A1EF8
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, -0x128
    bnez v0, L003A1E48
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, -0x88
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x108
    addiu a2, a2, -0x88
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    b L003A1EF8
    nop
L003A1E48:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, -0x78
    bnez v0, L003A1EA4
    nop
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x100
    addiu a2, a2, -0x88
    addiu a3, a3, -0x78
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    b L003A1EF8
    nop
L003A1EA4:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, -0x130
    bnez v0, L003A1EF8
    nop
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a2, a2, -0x88
    addiu a3, a3, -0x130
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
L003A1EF8:
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_00681890
    addiu a1, a1, 0x3C0
    bnez v0, L003A1FCC
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x3C8
    bnez v0, L003A1F78
    nop
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lw a0, 0x87C(v0)
    jal func_00217920
    addiu a1, a1, 0x3D0
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF0
    addiu a2, a2, 0x3D0
    addiu a3, a3, -0x128
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
L003A1F78:
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_00681890
    addiu a1, a1, 0x1B8
    bnez v0, L003A1FCC
    nop
    lw v0, 0x50(s2)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a2, a2, 0x3D8
    addiu a3, a3, 0x3E0
    lw a1, 0x87C(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
L003A1FCC:
    ld ra, 0x50(sp)
L003A1FD0:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x260
}
#pragma schedule on
/* CsdDisp_HandleEvent was func_003A0770 (address 0x003A0770); evidence: analysis/naming/names.csv */
