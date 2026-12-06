/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00100740(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001F89E0(void);
extern "C" void func_001F8B90(void);
extern "C" void func_001FA230(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_001FA590(void);
extern "C" void func_00218440(void);
extern "C" void func_002C1B90(void);
extern "C" void func_002C1BC0(void);
extern "C" void func_002C23B0(void);
extern "C" void func_002C23E0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C51F0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_003249B0(void);
extern "C" void func_00341F00(void);
extern "C" void func_00343390(void);
extern "C" void func_00344200(void);
extern "C" void func_003444B0(void);
extern "C" void func_003462C0(void);
extern "C" void func_00346560(void);
extern "C" void CSoundSq_Construct(void);
extern "C" void CSoundSq_Destruct(void);
extern "C" void func_0035E4D0(void);
extern "C" void func_003F3590(void);
extern "C" void func_003F4620(void);
extern "C" void func_003F4660(void);
extern "C" void func_003F4DA0(void);
extern "C" void func_003F4E70(void);
extern "C" void func_003F50A0(void);
extern "C" void func_003F52B0(void);
extern "C" void func_003F5390(void);
extern "C" void func_003F5470(void);
extern "C" void TChipTalk_GetInfoWinPosition(void);
extern "C" void func_003F5640(void);
extern "C" void func_003F56A0(void);
extern "C" void func_003F5700(void);
extern "C" void TChipTalk_PlayKeyTalkScene(void);
extern "C" void func_003F5820(void);
extern "C" void func_003F5890(void);
extern "C" void func_003F58A0(void);
extern "C" void func_003F5960(void);
extern "C" void func_003F59A0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_004D55E0(void);
extern "C" void func_004D5650(void);
extern "C" void func_004D6500(void);
extern "C" void func_004D6540(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void TChipTalk_vfunc03(void) {
    addiu sp, sp, -0x2E0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    addiu a0, s1, 0x70
    jal func_00218440
    mov.s $f20, $f12
    lw a0, 0x88(s1)
    jal func_004D55E0
    mov.s $f12, $f20
    lw a1, 0x94(s1)
    addiu v1, zero, 0x1
    bnel a1, v1, L003F3CDC
    addiu v1, zero, 0x2
    lwc1 $f0, 0x98(s1)
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x98(s1)
    lbu v0, 0xF4(s1)
    bne v0, v1, L003F3AF0
    nop
    lwc1 $f1, 0x98(s1)
    lwc1 $f0, -0x5FB8(gp)
    cvt.s.w $f1, $f1
    c.lt.s $f0, $f1
    bc1f L003F3AF0
    nop
    lw a0, 0x88(s1)
    jal func_004D5650
    daddu a1, zero, zero
    sb zero, 0xF4(s1)
L003F3AF0:
    lui a1, 0x7F
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, 0x5818
    bnel v0, zero, L003F3C68
    daddu a0, s1, zero
    jal func_003F5960
    daddu a0, s1, zero
    beqz v0, L003F3C64
    nop
    lw a0, 0x88(s1)
    lui a1, 0x7F
    jal func_004D6500
    addiu a1, a1, 0x5820
    lw a1, 0x88(s1)
    daddu a2, v0, zero
    jal func_004D6540
    addiu a0, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    sw v0, 0x1BC(sp)
    addiu a2, sp, 0x1B0
    sw zero, 0x1B0(sp)
    sw zero, 0x1B4(sp)
    jal func_001FA590
    sw zero, 0x1B8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x4000
    jal func_001FA230
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x250
    jal func_001FA500
    addiu a2, sp, 0x130
    addiu a0, sp, 0x250
    jal func_001FA490
    addiu a1, sp, 0x170
    addiu a0, sp, 0x230
    jal func_001F8B90
    addiu a1, sp, 0x250
    lwc1 $f0, -0x5FB4(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x110
    sw v0, 0x12C(sp)
    addiu a1, sp, 0x120
    addiu a2, sp, 0x240
    sw zero, 0x124(sp)
    swc1 $f0, 0x120(sp)
    jal func_000ED300
    sw zero, 0x128(sp)
    lw a0, 0x88(s1)
    jal func_003F4660
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    sw v0, 0x11C(sp)
    jal func_0016FF70
    sw v0, 0x12C(sp)
    lw a0, 0x88(s1)
    jal func_003F4620
    addiu a1, sp, 0x100
    lui v0, 0x85
    lui a1, 0x7F
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    lwc1 $f0, 0x230(sp)
    sw v0, 0x10C(sp)
    addiu a1, a1, 0x5830
    swc1 $f0, 0xE0(s1)
    lwc1 $f0, 0x234(sp)
    swc1 $f0, 0xE4(s1)
    lwc1 $f0, 0x238(sp)
    swc1 $f0, 0xE8(s1)
    lwc1 $f0, 0x23C(sp)
    swc1 $f0, 0xEC(s1)
    sw zero, 0xF0(s1)
    lwc1 $f12, -0x5FC0(gp)
    jal func_003F58A0
    addiu a2, zero, 0x1
    lui a1, 0x7F
    addiu a0, s1, 0xF8
    jal BasicString_AssignCStr
    addiu a1, a1, 0x5840
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x24C(sp)
L003F3C64:
    daddu a0, s1, zero
L003F3C68:
    jal func_003F5470
    nop
    beql v0, zero, L003F44C8
    lw v1, 0x94(s1)
    jal func_003F5700
    daddu a0, s1, zero
    beqz v0, L003F44C4
    nop
    lui a1, 0x7F
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, 0x5840
    bnez v0, L003F44C4
    nop
    jal func_003F52B0
    daddu a0, s1, zero
    jal func_003F5640
    daddu a0, s1, zero
    lbu a0, 0xF4(s1)
    addiu v1, zero, 0x1
    bnel a0, v1, L003F3CD4
    addiu v1, zero, 0x2
    lw a0, 0x88(s1)
    jal func_004D5650
    daddu a1, zero, zero
    sb zero, 0xF4(s1)
    addiu v1, zero, 0x2
L003F3CD4:
    b L003F44C4
    sw v1, 0x94(s1)
L003F3CDC:
    bnel a1, v1, L003F3DD8
    addiu a0, zero, 0x3
    lw a1, 0xB0(s1)
    addiu a0, sp, 0x2D0
    lw v0, 0xAC(s1)
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 6
    jal func_000DCC90
    addu a1, v0, v1
    lw a1, 0xB0(s1)
    addiu a0, sp, 0x2C0
    lw v0, 0xAC(s1)
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 6
    addu v0, v0, v1
    jal func_000DCC90
    addiu a1, v0, 0x20
    addiu a0, sp, 0x2B0
    daddu a1, s1, zero
    addiu a2, sp, 0x2D0
    jal func_003F59A0
    addiu a3, sp, 0x2C0
    jal func_003F3590
    addiu a0, sp, 0x2B0
    addiu a0, sp, 0x2B0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2C0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003F3DC0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003F3DB0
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
    addiu a2, a2, 0x1570
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003F3DB0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L003F3DC0:
    jal func_002C23B0
    lw a0, 0x8(v0)
    sw zero, 0x98(s1)
    addiu v1, zero, 0x3
    b L003F44C4
    sw v1, 0x94(s1)
L003F3DD8:
    bnel a1, a0, L003F4070
    addiu v1, zero, 0x4
    lwc1 $f1, 0x98(s1)
    lui v1, 0x4120
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f1
    add.s $f1, $f1, $f20
    cvt.w.s $f1, $f1
    mfc1 v1, $f1
    nop
    sw v1, 0x98(s1)
    lwc1 $f1, 0x98(s1)
    cvt.s.w $f1, $f1
    c.lt.s $f0, $f1
    bc1f L003F44C4
    nop
    addiu a0, sp, 0x220
    jal TChipTalk_GetInfoWinPosition
    daddu a1, s1, zero
    lw a1, 0xB0(s1)
    addiu a0, sp, 0x2A0
    lw v0, 0xAC(s1)
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 6
    jal func_000DCC90
    addu a1, v0, v1
    lw a1, 0xB0(s1)
    addiu a0, sp, 0x290
    lw v0, 0xAC(s1)
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 6
    addu v0, v0, v1
    jal func_000DCC90
    addiu a1, v0, 0x20
    lw a0, 0x6C(s1)
    lwc1 $f12, 0x220(sp)
    mtc1 zero, $f14
    addiu a1, sp, 0x2A0
    lwc1 $f13, 0x224(sp)
    addiu a2, sp, 0x290
    mov.s $f15, $f14
    addiu a3, zero, -0x1
    daddu t0, zero, zero
    jal func_00341F00
    daddu t1, zero, zero
    sw v0, 0xB8(s1)
    addiu a0, sp, 0x290
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, 0xB8(s1)
    jal func_00346560
    lw a0, 0x6C(s1)
    sw v0, 0xBC(s1)
    jal func_003F4DA0
    daddu a0, s1, zero
    swc1 $f0, 0xC4(s1)
    addiu v0, zero, 0x1
    sw v0, 0xC0(s1)
    mtc1 zero, $f0
    lwc1 $f1, 0xC4(s1)
    c.lt.s $f1, $f0
    bc1fl L003F3EF8
    sw zero, 0xC8(s1)
    lw v0, 0xBC(s1)
    sw v0, 0xC0(s1)
    sw zero, 0xC8(s1)
L003F3EF8:
    daddu a2, zero, zero
    lw a0, 0x6C(s1)
    lw a1, 0xB8(s1)
    jal func_003462C0
    addiu a3, zero, -0x1
    lw a0, 0x6C(s1)
    lw a1, 0xB8(s1)
    lw a3, 0xC0(s1)
    jal func_003462C0
    addiu a2, zero, 0x1
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L003F3F68
    lw a1, 0xB8(s1)
    lwc1 $f12, -0x5FD0(gp)
    lw a0, 0x6C(s1)
    jal func_003444B0
    lw a1, 0xB8(s1)
    lwc1 $f12, -0x5FCC(gp)
    lw a0, 0x6C(s1)
    jal func_00344200
    lw a1, 0xB8(s1)
    b L003F3F84
    nop
L003F3F68:
    lw a0, 0x6C(s1)
    jal func_003444B0
    lwc1 $f12, -0x5FC8(gp)
    lwc1 $f12, -0x5FC4(gp)
    lw a0, 0x6C(s1)
    jal func_00344200
    lw a1, 0xB8(s1)
L003F3F84:
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    jal func_003F4E70
    sw v0, 0x22C(sp)
    lwc1 $f12, -0x5FBC(gp)
    daddu a1, v0, zero
    daddu a0, s1, zero
    jal func_003F58A0
    addiu a2, zero, 0x1
    jal CSoundSq_Construct
    addiu a0, sp, 0x2DC
    jal func_003F50A0
    daddu a0, s1, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x2DC
    jal func_0035E4D0
    daddu a2, zero, zero
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003F4024
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003F4014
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
    addiu a2, a2, 0x1570
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003F4014:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L003F4024:
    jal func_002C23E0
    lw a0, 0x8(v0)
    sw zero, 0x98(s1)
    lw v0, 0xA0(s1)
    bnel v0, zero, L003F4058
    addiu v0, zero, 0x4
    lw v1, 0xC0(s1)
    lw v0, 0xBC(s1)
    bne v1, v0, L003F4054
    nop
    jal TChipTalk_PlayKeyTalkScene
    daddu a0, s1, zero
L003F4054:
    addiu v0, zero, 0x4
L003F4058:
    addiu a0, sp, 0x2DC
    sw v0, 0x94(s1)
    jal CSoundSq_Destruct
    addiu a1, zero, -0x1
    b L003F44C4
    nop
L003F4070:
    bnel a1, v1, L003F4414
    addiu v1, zero, 0x5
    lw a0, 0xC0(s1)
    lw v1, 0xBC(s1)
    slt at, a0, v1
    beql at, zero, L003F410C
    lw v1, 0xA0(s1)
    lwc1 $f0, 0xC8(s1)
    add.s $f0, $f0, $f20
    swc1 $f0, 0xC8(s1)
    lwc1 $f1, 0xC4(s1)
    lwc1 $f0, 0xC8(s1)
    c.lt.s $f1, $f0
    bc1f L003F4108
    nop
    lw v0, 0xC0(s1)
    daddu a2, zero, zero
    addiu v0, v0, 0x1
    sw v0, 0xC0(s1)
    sw zero, 0xC8(s1)
    lw a0, 0x6C(s1)
    lw a1, 0xB8(s1)
    jal func_003462C0
    addiu a3, zero, -0x1
    lw a0, 0x6C(s1)
    lw a1, 0xB8(s1)
    lw a3, 0xC0(s1)
    jal func_003462C0
    addiu a2, zero, 0x1
    lw v1, 0xA0(s1)
    bnez v1, L003F4108
    nop
    lw a0, 0xC0(s1)
    lw v1, 0xBC(s1)
    bne a0, v1, L003F4108
    nop
    jal TChipTalk_PlayKeyTalkScene
    daddu a0, s1, zero
L003F4108:
    lw v1, 0xA0(s1)
L003F410C:
    bnez v1, L003F423C
    daddu s0, zero, zero
    lwc1 $f0, 0x98(s1)
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sw v1, 0x98(s1)
    lwc1 $f1, 0x98(s1)
    lwc1 $f0, -0x5FB0(gp)
    cvt.s.w $f1, $f1
    c.lt.s $f0, $f1
    bc1fl L003F42FC
    andi v1, s0, 0xFF
    lw v0, -0x52B0(gp)
    bnel v0, zero, L003F41A0
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L003F4190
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
    addiu a2, a2, 0x1590
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L003F4190:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L003F41A0:
    jal func_000E19A0
    nop
    lw v1, 0x8(v0)
    andi v1, v1, 0x1
    beqz v1, L003F42F8
    nop
    lw a0, 0xBC(s1)
    lw v1, 0xC0(s1)
    slt at, v1, a0
    beql at, zero, L003F4208
    lwc1 $f1, 0xF0(s1)
    sw a0, 0xC0(s1)
    daddu a2, zero, zero
    lw a0, 0x6C(s1)
    lw a1, 0xB8(s1)
    jal func_003462C0
    addiu a3, zero, -0x1
    lw a0, 0x6C(s1)
    lw a1, 0xB8(s1)
    lw a3, 0xC0(s1)
    jal func_003462C0
    addiu a2, zero, 0x1
    jal TChipTalk_PlayKeyTalkScene
    daddu a0, s1, zero
    b L003F42F8
    sw zero, 0x98(s1)
L003F4208:
    lwc1 $f0, -0x5FBC(gp)
    c.lt.s $f0, $f1
    bc1f L003F42F8
    nop
    lui v0, 0x24
    addiu a2, zero, 0x1
    addiu a1, zero, 0x10
    ori a0, v0, 0x3A9
    daddu a3, zero, zero
    jal func_002C5C30
    daddiu s0, zero, 0x1
    b L003F42F8
    nop
L003F423C:
    lw a0, 0xC0(s1)
    lw v1, 0xBC(s1)
    slt v1, a0, v1
    bnez v1, L003F42F8
    nop
    lwc1 $f0, 0x98(s1)
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sw v1, 0x98(s1)
    lwc1 $f1, 0x98(s1)
    lwc1 $f0, -0x5FD4(gp)
    cvt.s.w $f1, $f1
    c.lt.s $f0, $f1
    bc1f L003F42F8
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003F42DC
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003F42CC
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
    addiu a2, a2, 0x1570
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003F42CC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L003F42DC:
    jal func_002C1BC0
    lw a0, 0x8(v0)
    xori v1, v0, 0x1
    sltu v1, zero, v1
    beqz v1, L003F42F8
    nop
    daddiu s0, zero, 0x1
L003F42F8:
    andi v1, s0, 0xFF
L003F42FC:
    addiu a0, zero, 0x1
    beql v1, a0, L003F432C
    lw v0, -0x4D0C(gp)
    lwc1 $f1, 0xF0(s1)
    lwc1 $f0, -0x5FBC(gp)
    c.lt.s $f0, $f1
    bc1f L003F44C4
    nop
    lbu v1, 0x9C(s1)
    bne v1, a0, L003F44C4
    nop
    lw v0, -0x4D0C(gp)
L003F432C:
    bnel v0, zero, L003F4380
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003F4370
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
    addiu a2, a2, 0x1570
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003F4370:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L003F4380:
    jal func_002C1B90
    lw a0, 0x8(v0)
    lw a1, 0xB8(s1)
    jal func_00343390
    lw a0, 0x6C(s1)
    addiu v0, zero, -0x1
    daddu a0, s1, zero
    jal func_003F5820
    sw v0, 0xB8(s1)
    lw v1, 0xB0(s1)
    addiu a0, v1, 0x1
    sw a0, 0xB0(s1)
    lw v1, 0xB4(s1)
    slt v1, v1, a0
    bnel v1, zero, L003F43D4
    daddu a0, s1, zero
    lbu a0, 0x9C(s1)
    addiu v1, zero, 0x1
    bnel a0, v1, L003F440C
    addiu v1, zero, 0x2
    daddu a0, s1, zero
L003F43D4:
    jal func_003F5390
    nop
    jal func_003F56A0
    daddu a0, s1, zero
    lwc1 $f12, -0x5FC0(gp)
    lui a1, 0x7F
    daddu a0, s1, zero
    addiu a1, a1, 0x5848
    jal func_003F58A0
    daddu a2, zero, zero
    sw zero, 0x98(s1)
    addiu v1, zero, 0x5
    b L003F44C4
    sw v1, 0x94(s1)
L003F440C:
    b L003F44C4
    sw v1, 0x94(s1)
L003F4414:
    bnel a1, v1, L003F4480
    addiu v1, zero, 0x6
    lwc1 $f1, 0x98(s1)
    lui v1, 0x4120
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f1
    add.s $f1, $f1, $f20
    cvt.w.s $f1, $f1
    mfc1 v1, $f1
    nop
    sw v1, 0x98(s1)
    lwc1 $f1, 0x98(s1)
    cvt.s.w $f1, $f1
    c.lt.s $f0, $f1
    bc1f L003F44C4
    nop
    lw v1, 0xA4(s1)
    bnel v1, zero, L003F4478
    addiu v1, zero, 0x6
    jal func_003249B0
    nop
    jal func_002C51F0
    lw a0, -0x4D00(gp)
    addiu v1, zero, 0x6
L003F4478:
    b L003F44C4
    sw v1, 0x94(s1)
L003F4480:
    bne a1, v1, L003F44C4
    nop
    jal func_003F5470
    daddu a0, s1, zero
    beqz v0, L003F44C4
    nop
    jal func_003F5700
    daddu a0, s1, zero
    beqz v0, L003F44C4
    nop
    jal func_003F5960
    daddu a0, s1, zero
    beqz v0, L003F44C4
    nop
    jal func_003F5890
    daddu a0, s1, zero
    sw zero, 0x94(s1)
L003F44C4:
    lw v1, 0x94(s1)
L003F44C8:
    addiu v1, v1, -0x1
    sltiu at, v1, 0x4
    beql at, zero, L003F4600
    ld ra, 0x30(sp)
    lui a1, 0x7F
    addiu a0, s1, 0xF8
    jal func_00100740
    addiu a1, a1, 0x5840
    bnez v0, L003F45FC
    nop
    lw a0, 0x88(s1)
    lui a1, 0x7F
    jal func_004D6500
    addiu a1, a1, 0x5820
    lw a1, 0x88(s1)
    daddu a2, v0, zero
    jal func_004D6540
    addiu a0, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    sw v0, 0xFC(sp)
    addiu a2, sp, 0xF0
    sw zero, 0xF0(sp)
    sw zero, 0xF4(sp)
    jal func_001FA590
    sw zero, 0xF8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x4000
    jal func_001FA230
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x1E0
    jal func_001FA500
    addiu a2, sp, 0x70
    addiu a0, sp, 0x1E0
    jal func_001FA490
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x1C0
    jal func_001F8B90
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x60
    jal func_0016FF70
    addiu a1, sp, 0x1D0
    lw a0, 0x88(s1)
    jal func_003F4620
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    sw v0, 0x6C(sp)
    jal func_001F89E0
    addiu a2, s1, 0xE0
    lui a1, 0x7C
    addiu a0, sp, 0x50
    addiu a1, a1, 0x2DC0
    jal func_001F89E0
    addiu a2, sp, 0x40
    lw a0, 0x88(s1)
    lwc1 $f0, 0x50(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f0, 0x4F0(a0)
    lwc1 $f0, 0x54(sp)
    swc1 $f0, 0x4F4(a0)
    lwc1 $f0, 0x58(sp)
    swc1 $f0, 0x4F8(a0)
    lwc1 $f0, 0x5C(sp)
    swc1 $f0, 0x4FC(a0)
    lwc1 $f0, 0xF0(s1)
    add.s $f0, $f0, $f20
    swc1 $f0, 0xF0(s1)
    sw v1, 0x1DC(sp)
L003F45FC:
    ld ra, 0x30(sp)
L003F4600:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x2E0
}
#pragma schedule on
/* TChipTalk_vfunc03 was func_003F3A60 (address 0x003F3A60); evidence: analysis/naming/names.csv */
