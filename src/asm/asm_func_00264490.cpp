/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_00170EC0(void);
extern "C" void func_001711F0(void);
extern "C" void func_00171DE0(void);
extern "C" void func_00171E90(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E60(void);
extern "C" void func_00182E80(void);
extern "C" void func_001832D0(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_001835F0(void);
extern "C" void func_00183630(void);
extern "C" void func_00183780(void);
extern "C" void func_001837D0(void);
extern "C" void func_00183860(void);
extern "C" void func_00183CF0(void);
extern "C" void func_00184920(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00188860(void);
extern "C" void func_00188910(void);
extern "C" void func_0018AE20(void);
extern "C" void func_0018BB90(void);
extern "C" void func_0018CBD0(void);
extern "C" void func_0018D640(void);
extern "C" void func_0018D6F0(void);
extern "C" void func_0018EAC0(void);
extern "C" void func_0018F380(void);
extern "C" void func_0018FD90(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FE690(void);
extern "C" void func_001FE9D0(void);
extern "C" void func_001FEE70(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_002119A0(void);
extern "C" void func_00211A00(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00212E90(void);
#pragma schedule off
extern "C" asm void func_00264490(void) {
    addiu sp, sp, -0x4B0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    mov.s $f21, $f12
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    jal func_0016E550
    daddu a0, s2, zero
    daddu s1, v0, zero
    jal func_00182E60
    daddu a0, s2, zero
    jal func_00182E50
    daddu a0, s2, zero
    andi s0, v0, 0xFF
    jal func_00184920
    daddu a0, s2, zero
    beqz v0, L00264748
    nop
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    beqz v0, L00264748
    nop
    lui v0, 0x85
    addiu a0, sp, 0x480
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x48C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x490
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x49C(sp)
    addiu a0, sp, 0x470
    jal func_001835D0
    daddu a1, s2, zero
    addiu a0, sp, 0x460
    jal func_0016FF70
    addiu a1, sp, 0x470
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x320
    jal func_0016F6D0
    addiu a1, sp, 0x470
    addiu a0, sp, 0x450
    addiu a1, s3, 0x20
    jal func_000ED300
    addiu a2, sp, 0x320
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x32C(sp)
    lui v0, 0x4080
    addiu a0, sp, 0x310
    mtc1 v0, $f1
    addiu a1, sp, 0x460
    add.s $f1, $f1, $f0
    lwc1 $f0, -0x7EFC(gp)
    jal func_0016F6D0
    add.s $f12, $f0, $f1
    addiu a0, sp, 0x440
    addiu a1, sp, 0x450
    jal func_000ED300
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    jal func_001FE690
    sw v0, 0x31C(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x2F0
    addiu a1, zero, 0x15
    jal func_001FE9D0
    addiu a2, zero, 0x17
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x480
    addiu a2, sp, 0x450
    addiu a3, sp, 0x440
    jal func_00182E80
    daddu t0, v0, zero
    beqz v0, L00264724
    nop
    lui v0, 0x3F80
    lui v1, 0x85
    sw v0, 0x414(sp)
    addiu v1, v1, -0x5D40
    addiu v0, zero, 0x1
    sw v1, 0x41C(sp)
    sw v1, 0x42C(sp)
    addiu a0, sp, 0x2E0
    sb v0, 0x400(sp)
    addiu a1, sp, 0x410
    addiu a2, sp, 0x480
    sw zero, 0x410(sp)
    sw zero, 0x418(sp)
    sw zero, 0x420(sp)
    sw zero, 0x424(sp)
    jal func_000DB420
    sw zero, 0x428(sp)
    lui v0, 0x85
    lui a2, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2D0
    sw v0, 0x2EC(sp)
    addiu a1, sp, 0x420
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x20
    sw v0, 0x2DC(sp)
    jal func_000ED2F0
    addiu a2, sp, 0x490
    jal func_001F93A0
    addiu a0, sp, 0x2C0
    lwc1 $f1, -0x7EE4(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x3F0
    sw v0, 0x2CC(sp)
    addiu a1, sp, 0x480
    jal func_001F93C0
    sub.s $f20, $f0, $f1
    addiu a0, sp, 0x2B0
    jal func_0016FF70
    addiu a1, sp, 0x3F0
    mov.s $f12, $f20
    addiu a0, sp, 0x2A0
    jal func_0016F6D0
    addiu a1, sp, 0x2B0
    addiu a0, sp, 0x290
    addiu a1, sp, 0x3F0
    jal func_000DB420
    addiu a2, sp, 0x2A0
    lui v0, 0x85
    addiu a0, s3, 0x20
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3F0
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    jal func_001F92E0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x400
    jal func_001837D0
    sw v0, 0x3FC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x42C(sp)
    sw v0, 0x41C(sp)
L00264724:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x44C(sp)
    sw v0, 0x45C(sp)
    sw v0, 0x46C(sp)
    sw v0, 0x47C(sp)
    sw v0, 0x49C(sp)
    b L00264D64
    sw v0, 0x48C(sp)
L00264748:
    beql s0, zero, L002649E0
    daddu a0, s4, zero
    addiu a0, sp, 0x280
    jal func_001835B0
    daddu a1, s2, zero
    daddu a0, s2, zero
    addiu a1, s3, 0x20
    addiu a2, sp, 0x280
    jal func_00183860
    mov.s $f12, $f21
    andi s5, v0, 0xFF
    daddu a0, s2, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_0018FD90
    sw v0, 0x28C(sp)
    beql v0, zero, L00264798
    daddu a0, s2, zero
    b L002647BC
    daddiu s0, zero, 0x1
L00264798:
    jal func_0018AE20
    nop
    lui v0, 0xBF00
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L002647BC
    daddiu s0, zero, 0x1
    daddu s0, zero, zero
L002647BC:
    lui v0, 0x85
    addiu a0, sp, 0x3E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3DC(sp)
    daddu a0, s4, zero
    addiu a1, s3, 0x20
    addiu a2, sp, 0x3E0
    jal func_00171DE0
    addiu a3, sp, 0x3D0
    beql s5, zero, L002648D8
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_00182E60
    daddu s5, zero, zero
    beqz v0, L00264860
    nop
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x27C(sp)
    lui v0, 0x3F80
    sw zero, 0x270(sp)
    sw v0, 0x274(sp)
    jal func_001835B0
    sw zero, 0x278(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x270
    jal func_0018D640
    addiu a2, sp, 0x260
    lui v0, 0x85
    daddiu s5, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x26C(sp)
    sw v0, 0x27C(sp)
L00264860:
    bnez s5, L002649CC
    nop
    beql s0, zero, L002648C8
    daddu a0, s2, zero
    addiu a0, sp, 0x250
    addiu a1, s3, 0x20
    jal func_000DB420
    addiu a2, s3, 0x50
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x25C(sp)
    jal func_000DB420
    addiu a2, s3, 0x30
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x20
    sw v0, 0x24C(sp)
    daddu a2, s3, zero
    addiu a3, s3, 0x10
    jal func_0018D6F0
    mov.s $f12, $f21
    b L002649CC
    nop
L002648C8:
    jal func_00183630
    nop
    b L002649CC
    nop
L002648D8:
    jal func_0018FD90
    nop
    bnel v0, zero, L0026497C
    lui v0, 0x85
    beql s0, zero, L0026496C
    daddu a0, s2, zero
    addiu a0, sp, 0x230
    addiu a1, s3, 0x20
    jal func_000DB420
    addiu a2, s3, 0x50
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x23C(sp)
    jal func_000DB420
    addiu a2, s3, 0x30
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x20
    sw v0, 0x22C(sp)
    daddu a2, s3, zero
    addiu a3, s3, 0x10
    jal func_0018D6F0
    mov.s $f12, $f21
    jal func_00182E60
    daddu a0, s2, zero
    beqz v0, L002649CC
    nop
    daddu a0, s2, zero
    addiu a1, s3, 0x20
    addiu a2, s3, 0x10
    jal func_0018CBD0
    mov.s $f12, $f21
    b L002649CC
    nop
L0026496C:
    jal func_00183630
    nop
    b L002649CC
    nop
L0026497C:
    addiu a0, sp, 0x3C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3BC(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x3C0
    jal func_0018BB90
    addiu a2, sp, 0x3B0
    daddu a0, s2, zero
    jal func_00183780
    addiu a1, sp, 0x3B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3BC(sp)
    sw v0, 0x3CC(sp)
L002649CC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3DC(sp)
    b L00264D64
    sw v0, 0x3EC(sp)
L002649E0:
    addiu a1, s3, 0x20
    jal func_00171E90
    addiu a2, s3, 0x50
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x384(sp)
    sw v1, 0x38C(sp)
    daddu a0, s2, zero
    sw v1, 0x39C(sp)
    addiu a1, zero, 0xF
    sb zero, 0x370(sp)
    daddu s0, zero, zero
    sw zero, 0x380(sp)
    sw zero, 0x388(sp)
    sw zero, 0x390(sp)
    sw zero, 0x394(sp)
    jal func_001856C0
    sw zero, 0x398(sp)
    beql v0, zero, L00264B34
    addiu a0, sp, 0x1A0
    addiu a0, sp, 0x210
    jal func_001F93C0
    addiu a1, s3, 0x30
    daddu a0, s1, zero
    addiu a1, sp, 0x370
    mov.s $f12, $f21
    addiu a2, sp, 0x210
    jal func_00211A00
    addiu a3, zero, 0x1
    lbu v0, 0x370(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L00264B60
    sw v1, 0x21C(sp)
    daddu a0, s2, zero
    jal func_00188860
    addiu a1, sp, 0x380
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    addiu a0, sp, 0x200
    jal func_00212E90
    daddu a1, s1, zero
    lwc1 $f12, -0x7EE4(gp)
    addiu a0, sp, 0x1F0
    jal func_0016F6D0
    addiu a1, sp, 0x380
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x200
    jal func_000ED300
    addiu a2, sp, 0x1F0
    addiu a0, sp, 0x1D0
    addiu a1, s3, 0x20
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x10
    sw v0, 0x1DC(sp)
    addiu a2, sp, 0x380
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    jal func_000DB420
    sw v0, 0x20C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x30
    sw v0, 0x1CC(sp)
    daddiu s0, zero, 0x1
    jal func_001F9760
    sw v0, 0x1BC(sp)
    daddu a0, s2, zero
    jal func_0018F380
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x29
    jal func_001856D0
    sw v0, 0x1BC(sp)
    b L00264B64
    lbu v0, 0x370(sp)
L00264B34:
    jal func_0016FF70
    addiu a1, s3, 0x10
    daddu a0, s1, zero
    addiu a1, sp, 0x370
    mov.s $f12, $f21
    addiu a2, sp, 0x1A0
    jal func_00211A00
    addiu a3, zero, 0x1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
L00264B60:
    lbu v0, 0x370(sp)
L00264B64:
    bnel v0, zero, L00264BE8
    lbu v0, 0x370(sp)
    lwc1 $f1, 0x14(s3)
    lwc1 $f0, -0x7DA4(gp)
    c.lt.s $f1, $f0
    bc1f L00264BE4
    nop
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0x19C(sp)
    mov.s $f12, $f21
    lui v0, 0xBF80
    addiu a2, sp, 0x190
    sw v0, 0x194(sp)
    addiu a3, zero, 0x1
    sw zero, 0x190(sp)
    jal func_00211A00
    sw zero, 0x198(sp)
    lbu v0, 0x370(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L00264BE4
    sw v1, 0x19C(sp)
    addiu a0, sp, 0x180
    addiu a1, s3, 0x10
    jal func_000DB420
    addiu a2, sp, 0x380
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
L00264BE4:
    lbu v0, 0x370(sp)
L00264BE8:
    beqz v0, L00264D54
    nop
    addiu a0, sp, 0x380
    jal func_001F9300
    daddu a1, s3, zero
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L00264D54
    nop
    beql s0, zero, L00264C30
    addiu a0, sp, 0x170
    daddu a0, s2, zero
    jal func_001837D0
    addiu a1, sp, 0x370
    b L00264D54
    nop
L00264C30:
    jal func_00212E90
    daddu a1, s1, zero
    lwc1 $f12, -0x7EE4(gp)
    addiu a0, sp, 0x160
    jal func_0016F6D0
    addiu a1, sp, 0x380
    addiu a0, sp, 0x360
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0x160
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x360
    sw v0, 0x16C(sp)
    addiu a2, sp, 0x380
    sw v0, 0x17C(sp)
    jal func_0018CBD0
    mov.s $f12, $f21
    jal func_00182E60
    daddu a0, s2, zero
    beqz v0, L00264D48
    nop
    addiu a0, sp, 0x150
    jal func_001835B0
    daddu a1, s2, zero
    addiu a0, sp, 0x150
    jal func_001F9300
    daddu a1, s3, zero
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1f L00264CC0
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00264CC0:
    lui v0, 0x85
    andi v1, v1, 0xFF
    addiu v0, v0, -0x5D40
    beqz v1, L00264CDC
    sw v0, 0x15C(sp)
    jal func_00183630
    daddu a0, s2, zero
L00264CDC:
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x14C(sp)
    lui v0, 0x3F80
    sw zero, 0x140(sp)
    sw v0, 0x144(sp)
    jal func_001835B0
    sw zero, 0x148(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x140
    jal func_0018D640
    addiu a2, sp, 0x130
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    beqz v1, L00264D40
    sw v0, 0x14C(sp)
    daddu a0, s2, zero
    jal func_001837D0
    addiu a1, sp, 0x370
    b L00264D48
    nop
L00264D40:
    jal func_00183630
    daddu a0, s2, zero
L00264D48:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x36C(sp)
L00264D54:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x39C(sp)
    sw v0, 0x38C(sp)
L00264D64:
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0xA
    beql v0, zero, L00264D84
    daddu a0, s2, zero
    jal func_00183630
    daddu a0, s2, zero
    daddu a0, s2, zero
L00264D84:
    jal func_00182E60
    nop
    beql v0, zero, L00264E24
    addiu a0, sp, 0xD0
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x2F
    beql v0, zero, L00264DE8
    addiu a0, sp, 0xF0
    addiu a0, sp, 0x120
    jal func_001835B0
    daddu a1, s2, zero
    addiu a0, sp, 0x110
    jal func_0016FF70
    addiu a1, sp, 0x120
    addiu a0, sp, 0x100
    addiu a1, s3, 0x10
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    b L00264E10
    sw v0, 0x12C(sp)
L00264DE8:
    jal func_001835B0
    daddu a1, s2, zero
    addiu a0, sp, 0xE0
    addiu a1, s3, 0x10
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
L00264E10:
    daddu a0, s2, zero
    jal func_00183CF0
    mov.s $f12, $f21
    b L00264E50
    daddu a0, s2, zero
L00264E24:
    jal func_001835D0
    daddu a1, s2, zero
    addiu a0, sp, 0xC0
    addiu a1, s3, 0x10
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    daddu a0, s2, zero
L00264E50:
    jal func_00182E60
    nop
    beql v0, zero, L00264F70
    daddu a0, s2, zero
    addiu a0, sp, 0x350
    jal func_00188910
    daddu a1, s2, zero
    addiu a0, s3, 0x10
    jal func_001F9300
    addiu a1, sp, 0x350
    mov.s $f12, $f0
    addiu a0, sp, 0x340
    jal func_0016F6E0
    addiu a1, s3, 0x10
    addiu a0, sp, 0x330
    addiu a1, sp, 0x350
    jal func_000ED2F0
    addiu a2, sp, 0x340
    jal func_001F93B0
    addiu a0, sp, 0x330
    lwc1 $f1, -0x7EE4(gp)
    c.le.s $f0, $f1
    bc1tl L00264F1C
    addiu a0, s3, 0x10
    daddu a0, s1, zero
    jal func_00212E30
    addiu a1, s3, 0x10
    daddu a0, s1, zero
    jal func_00212DD0
    addiu a1, s3, 0x20
    daddu a0, s1, zero
    jal func_00211690
    addiu a1, s3, 0x70
    daddu a0, s1, zero
    jal func_002119A0
    addiu a1, sp, 0x330
    daddu a0, s1, zero
    jal func_0020F470
    mov.s $f12, $f21
    daddu a1, s1, zero
    jal func_00212E20
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xA0
    addiu a1, s3, 0x20
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    addiu a0, s3, 0x10
L00264F1C:
    jal func_001F9300
    addiu a1, sp, 0x340
    mov.s $f12, $f0
    addiu a0, sp, 0x90
    jal func_0016F6E0
    addiu a1, s3, 0x10
    addiu a0, sp, 0x80
    addiu a1, sp, 0x90
    jal func_0016F6D0
    mov.s $f12, $f21
    addiu a0, s3, 0x20
    jal func_001F92E0
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    sw v0, 0x35C(sp)
    daddu a0, s2, zero
L00264F70:
    jal func_001856C0
    addiu a1, zero, 0xF
    bnel v0, zero, L00264FD0
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x2B
    bnez v0, L00264FCC
    nop
    daddu a0, s4, zero
    addiu a1, s3, 0x20
    daddu a2, s3, zero
    addiu a3, s3, 0x30
    jal func_00170EC0
    addiu t0, s3, 0x10
    andi v0, v0, 0xFF
    bnez v0, L00264FCC
    nop
    daddu a0, s4, zero
    addiu a1, s3, 0x10
    mov.s $f12, $f21
    jal func_001711F0
    addiu a2, s3, 0x30
L00264FCC:
    daddu a0, s2, zero
L00264FD0:
    jal func_001832D0
    daddu a1, s3, zero
    daddu a0, s2, zero
    jal func_0016DE50
    addiu a1, s3, 0x20
    daddu a0, s2, zero
    jal func_001835F0
    addiu a1, s3, 0x10
    daddu a0, s2, zero
    jal func_0018EAC0
    daddu a1, s3, zero
    ld ra, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x4B0
}
#pragma schedule on

