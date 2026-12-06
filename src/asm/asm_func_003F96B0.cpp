/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9510(void);
extern "C" void func_001F97A0(void);
extern "C" void CTextureSwap_Construct(void);
extern "C" void func_00509500(void);
extern "C" void func_005096A0(void);
extern "C" void func_00517E30(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525EF0(void);
extern "C" void func_00526050(void);
extern "C" void func_005265A0(void);
extern "C" void func_005267A0(void);
extern "C" void func_00527EB0(void);
extern "C" void func_00528130(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003F96B0(void) {
    addiu sp, sp, -0x1E10
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x18(a0)
    beqz v1, L003FA614
    daddu s4, a0, zero
    lw v1, -0x5F84(gp)
    lw a0, 0x4(s4)
    sll v1, v1, 3
    slt v1, a0, v1
    bnel v1, zero, L003FA618
    ld ra, 0xA0(sp)
    lw v1, 0x0(s4)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x520
    daddu s3, zero, zero
    sw v0, 0x52C(sp)
    jal func_001F94C0
    andi s7, v1, 0x3F
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x51C(sp)
    lw v1, 0x20(s4)
    mtc1 zero, $f21
    beql v1, zero, L003F9760
    lwc1 $f0, 0x1098(s4)
    addiu v0, zero, 0x2
    bnel v1, v0, L003F9780
    lwc1 $f0, 0x1094(s4)
    lwc1 $f0, 0x1098(s4)
L003F9760:
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    div.s $f22, $f0, $f1
    nop
    nop
    b L003F9790
    nop
L003F9780:
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    div.s $f22, $f0, $f1
L003F9790:
    b L003FA46C
    daddu s2, zero, zero
L003F9798:
    lw v0, 0x1C(s4)
    lwc1 $f0, -0x5F88(gp)
    add.s $f21, $f21, $f1
    beqz v0, L003F97B4
    add.s $f22, $f22, $f0
    lwc1 $f0, 0x1090(s4)
    add.s $f21, $f21, $f0
L003F97B4:
    sll v0, s7, 6
    addiu a0, sp, 0x4F0
    addu s0, s4, v0
    addiu a1, sp, 0x520
    jal func_000DB420
    addiu a2, s0, 0x70
    lui v0, 0x85
    addiu a0, sp, 0x520
    addiu v0, v0, -0x5D40
    sw v0, 0x4FC(sp)
    jal func_001F94D0
    mov.s $f12, $f21
    bnel s2, zero, L003F9880
    addiu v0, zero, 0x1
    addiu s1, s0, 0x50
    addiu a0, sp, 0x4E0
    addiu a1, s4, 0x1040
    jal func_000DB420
    daddu a2, s1, zero
    lui v0, 0x85
    daddu a2, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x4D0
    sw v0, 0x4EC(sp)
    jal func_000DB420
    addiu a1, s4, 0x1050
    lui v0, 0x85
    addiu a0, sp, 0x4C0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1070
    sw v0, 0x4DC(sp)
    jal func_000DB420
    addiu a2, s0, 0x40
    lui v0, 0x85
    addiu a0, s4, 0x1070
    addiu v0, v0, -0x5D40
    sw v0, 0x4CC(sp)
    jal func_001F94D0
    mov.s $f12, $f22
    addiu a2, s0, 0x60
    addiu a0, sp, 0x4B0
    jal func_000DB420
    addiu a1, s4, 0x1080
    lui v0, 0x85
    addiu a0, s4, 0x1080
    addiu v0, v0, -0x5D40
    sw v0, 0x4BC(sp)
    jal func_001F94D0
    mov.s $f12, $f22
    b L003F9B1C
    nop
L003F9880:
    bnel s2, v0, L003F99C4
    addiu v0, s7, 0x1
    addiu s1, s0, 0x50
    addiu a0, sp, 0x4A0
    daddu a1, s1, zero
    jal func_000ED2F0
    addiu a2, s4, 0x1050
    addiu a0, sp, 0x490
    addiu a1, s4, 0x1060
    jal func_000DB420
    addiu a2, sp, 0x4A0
    lui v0, 0x85
    daddu a2, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x480
    sw v0, 0x49C(sp)
    addiu a1, s4, 0x1050
    jal func_000DB420
    sw v0, 0x4AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x470
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1040
    sw v0, 0x48C(sp)
    jal func_000ED300
    addiu a2, s4, 0x1060
    addiu a0, sp, 0x460
    addiu a1, s4, 0x1040
    jal func_000DB420
    addiu a2, sp, 0x470
    lui v0, 0x85
    addiu a0, sp, 0x450
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x510
    sw v0, 0x46C(sp)
    addiu a2, s0, 0x40
    jal func_000DB420
    sw v0, 0x47C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    sw v0, 0x45C(sp)
    jal func_001F94D0
    mov.s $f12, $f22
    lwc1 $f12, -0x5F80(gp)
    addiu a0, sp, 0x440
    addiu a1, s4, 0x1070
    jal func_001F9510
    addiu a2, sp, 0x510
    addiu a0, sp, 0x430
    addiu a1, s4, 0x1070
    jal func_000DB420
    addiu a2, sp, 0x440
    lui v0, 0x85
    addiu a2, s0, 0x60
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x420
    sw v0, 0x43C(sp)
    addiu a1, sp, 0x510
    jal func_000DB420
    sw v0, 0x44C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    sw v0, 0x42C(sp)
    jal func_001F94D0
    mov.s $f12, $f22
    lwc1 $f12, -0x5F80(gp)
    addiu a0, sp, 0x410
    addiu a1, s4, 0x1080
    jal func_001F9510
    addiu a2, sp, 0x510
    addiu a0, sp, 0x400
    addiu a1, s4, 0x1080
    jal func_000DB420
    addiu a2, sp, 0x410
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x40C(sp)
    b L003F9B1C
    sw v0, 0x41C(sp)
L003F99C4:
    addiu s1, s0, 0x50
    sll v0, v0, 6
    addiu a0, sp, 0x500
    addu v0, s4, v0
    daddu a1, s1, zero
    jal func_000ED2F0
    addiu a2, v0, 0x50
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x3F0
    addiu a1, sp, 0x500
    jal func_001F9510
    addiu a2, s4, 0x1060
    addiu a0, sp, 0x3E0
    addiu a1, s4, 0x1060
    jal func_000DB420
    addiu a2, sp, 0x3F0
    lui v0, 0x85
    daddu a2, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x3D0
    sw v0, 0x3EC(sp)
    addiu a1, s4, 0x1050
    jal func_000DB420
    sw v0, 0x3FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3C0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1040
    sw v0, 0x3DC(sp)
    jal func_000ED300
    addiu a2, s4, 0x1060
    addiu a0, sp, 0x3B0
    addiu a1, s4, 0x1040
    jal func_000DB420
    addiu a2, sp, 0x3C0
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x510
    sw v0, 0x3BC(sp)
    addiu a2, s0, 0x40
    jal func_000DB420
    sw v0, 0x3CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    sw v0, 0x3AC(sp)
    jal func_001F94D0
    mov.s $f12, $f22
    lwc1 $f12, -0x5F80(gp)
    addiu a0, sp, 0x390
    addiu a1, s4, 0x1070
    jal func_001F9510
    addiu a2, sp, 0x510
    addiu a0, sp, 0x380
    addiu a1, s4, 0x1070
    jal func_000DB420
    addiu a2, sp, 0x390
    lui v0, 0x85
    addiu a2, s0, 0x60
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x370
    sw v0, 0x38C(sp)
    addiu a1, sp, 0x510
    jal func_000DB420
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    sw v0, 0x37C(sp)
    jal func_001F94D0
    mov.s $f12, $f22
    lwc1 $f12, -0x5F80(gp)
    addiu a0, sp, 0x360
    addiu a1, s4, 0x1080
    jal func_001F9510
    addiu a2, sp, 0x510
    addiu a0, sp, 0x350
    addiu a1, s4, 0x1080
    jal func_000DB420
    addiu a2, sp, 0x360
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x50C(sp)
L003F9B1C:
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1040
    jal func_00517E30
    sw v0, 0x34C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1070
    jal func_00517E30
    sw v0, 0x33C(sp)
    addiu a0, sp, 0x320
    addiu a1, sp, 0x340
    jal func_000ED300
    addiu a2, sp, 0x330
    addiu a0, sp, 0x1E00
    jal func_001F97A0
    addiu a1, sp, 0x320
    sll v0, s3, 1
    lui a0, 0x85
    addu v0, v0, s3
    addiu a0, a0, -0x5D40
    sll v0, v0, 3
    sw a0, 0x32C(sp)
    addu v0, v0, sp
    sw a0, 0x33C(sp)
    addiu s1, v0, 0x530
    sw a0, 0x34C(sp)
    lwc1 $f2, 0x1E00(sp)
    addiu v0, zero, -0x100
    lwc1 $f1, 0x1E04(sp)
    addiu s0, s1, 0x4
    lwc1 $f0, 0x1E08(sp)
    addiu s5, s1, 0x8
    swc1 $f2, 0x0(s1)
    addiu s6, s1, 0xC
    swc1 $f1, 0x4(s1)
    swc1 $f0, 0x8(s1)
    lw v1, 0x10(s4)
    or v0, v1, v0
    bnez s2, L003F9C50
    sw v0, 0xC(s1)
    lw v0, 0x1C(s4)
    beql v0, zero, L003F9C48
    sw zero, 0x10(s1)
    sw a0, 0x31C(sp)
    daddu a1, s1, zero
    jal func_00517E30
    addiu a0, sp, 0x310
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x30C(sp)
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0x310
    jal func_000ED300
    addiu a2, sp, 0x300
    addiu a0, sp, 0x1DF0
    jal func_001F97A0
    addiu a1, sp, 0x2F0
    lwc1 $f0, 0x1DF0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1DF4(sp)
    sw v0, 0x2FC(sp)
    swc1 $f0, 0x0(s1)
    sw v0, 0x30C(sp)
    lwc1 $f0, 0x1DF8(sp)
    sw v0, 0x31C(sp)
    swc1 $f1, 0x0(s0)
    swc1 $f0, 0x0(s5)
    sw zero, 0x10(s1)
L003F9C48:
    b L003F9D74
    sw zero, 0x14(s1)
L003F9C50:
    lw v0, 0x4(s4)
    addiu v0, v0, -0x1
    bnel s2, v0, L003F9CE8
    sw a0, 0x2BC(sp)
    sw a0, 0x2EC(sp)
    daddu a1, s1, zero
    jal func_00517E30
    addiu a0, sp, 0x2E0
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x2E0
    jal func_000ED300
    addiu a2, sp, 0x2D0
    addiu a0, sp, 0x1DE0
    jal func_001F97A0
    addiu a1, sp, 0x2C0
    lwc1 $f0, 0x1DE0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    lwc1 $f1, 0x1DE4(sp)
    sw v1, 0x2CC(sp)
    swc1 $f0, 0x0(s1)
    sw v1, 0x2DC(sp)
    lwc1 $f0, 0x1DE8(sp)
    sw v1, 0x2EC(sp)
    swc1 $f1, 0x0(s0)
    swc1 $f0, 0x0(s5)
    lw v1, 0x10(s4)
    sw v1, 0x0(s6)
    sw v0, 0x10(s1)
    b L003F9D74
    sw zero, 0x14(s1)
L003F9CE8:
    daddu a1, s1, zero
    jal func_00517E30
    addiu a0, sp, 0x2B0
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x2AC(sp)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2B0
    jal func_000ED300
    addiu a2, sp, 0x2A0
    addiu a0, sp, 0x1DD0
    jal func_001F97A0
    addiu a1, sp, 0x290
    lwc1 $f3, 0x1DD0(sp)
    lui v0, 0x85
    lwc1 $f2, 0x1DD4(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1DD8(sp)
    sw v0, 0x29C(sp)
    swc1 $f3, 0x0(s1)
    sw v0, 0x2AC(sp)
    swc1 $f2, 0x0(s0)
    sw v0, 0x2BC(sp)
    swc1 $f1, 0x0(s5)
    lwc1 $f1, 0x4(s4)
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.s.w $f1, $f1
    div.s $f0, $f0, $f1
    swc1 $f0, 0x10(s1)
    sw zero, 0x14(s1)
L003F9D74:
    lwc1 $f0, 0x1040(s4)
    addiu v0, zero, -0x100
    addiu s0, s1, 0xC04
    addiu s5, s1, 0xC08
    addiu fp, s1, 0xC0C
    swc1 $f0, 0xC00(s1)
    lwc1 $f0, 0x1044(s4)
    swc1 $f0, 0xC04(s1)
    lwc1 $f0, 0x1048(s4)
    swc1 $f0, 0xC08(s1)
    lw v1, 0x10(s4)
    or v0, v1, v0
    bnez s2, L003F9E48
    sw v0, 0xC0C(s1)
    lw v0, 0x1C(s4)
    beql v0, zero, L003F9E38
    lui v0, 0x3F00
    lui v0, 0x85
    addiu s6, s1, 0xC00
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x280
    sw v0, 0x28C(sp)
    jal func_00517E30
    daddu a1, s6, zero
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x27C(sp)
    addiu a0, sp, 0x260
    addiu a1, sp, 0x280
    jal func_000ED300
    addiu a2, sp, 0x270
    addiu a0, sp, 0x1DC0
    jal func_001F97A0
    addiu a1, sp, 0x260
    lwc1 $f0, 0x1DC0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1DC4(sp)
    sw v0, 0x26C(sp)
    swc1 $f0, 0x0(s6)
    sw v0, 0x27C(sp)
    lwc1 $f0, 0x1DC8(sp)
    sw v0, 0x28C(sp)
    swc1 $f1, 0x0(s0)
    swc1 $f0, 0x0(s5)
    lui v0, 0x3F00
L003F9E38:
    sw zero, 0xC10(s1)
    mtc1 v0, $f20
    b L003F9F94
    sw v0, 0xC14(s1)
L003F9E48:
    lw v0, 0x4(s4)
    addiu v0, v0, -0x1
    bnel s2, v0, L003F9EF4
    lui v0, 0x85
    lui v0, 0x85
    addiu s6, s1, 0xC00
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x250
    sw v0, 0x25C(sp)
    jal func_00517E30
    daddu a1, s6, zero
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x230
    addiu a1, sp, 0x250
    jal func_000ED300
    addiu a2, sp, 0x240
    addiu a0, sp, 0x1DB0
    jal func_001F97A0
    addiu a1, sp, 0x230
    lwc1 $f0, 0x1DB0(sp)
    lui a0, 0x85
    addiu a0, a0, -0x5D40
    lui v0, 0x3F00
    lwc1 $f1, 0x1DB4(sp)
    sw a0, 0x23C(sp)
    swc1 $f0, 0x0(s6)
    sw a0, 0x24C(sp)
    lwc1 $f0, 0x1DB8(sp)
    sw a0, 0x25C(sp)
    swc1 $f1, 0x0(s0)
    lui v1, 0x3F80
    mtc1 v0, $f20
    swc1 $f0, 0x0(s5)
    lw a0, 0x10(s4)
    sw a0, 0x0(fp)
    sw v1, 0xC10(s1)
    b L003F9F94
    sw v0, 0xC14(s1)
L003F9EF4:
    addiu s6, s1, 0xC00
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x220
    sw v0, 0x22C(sp)
    jal func_00517E30
    daddu a1, s6, zero
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x220
    jal func_000ED300
    addiu a2, sp, 0x210
    addiu a0, sp, 0x1DA0
    jal func_001F97A0
    addiu a1, sp, 0x200
    lwc1 $f3, 0x1DA0(sp)
    lui v0, 0x85
    lwc1 $f2, 0x1DA4(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1DA8(sp)
    sw v0, 0x20C(sp)
    swc1 $f3, 0x0(s6)
    sw v0, 0x21C(sp)
    swc1 $f2, 0x0(s0)
    sw v0, 0x22C(sp)
    swc1 $f1, 0x0(s5)
    lui v0, 0x3F00
    lwc1 $f1, 0x4(s4)
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.s.w $f1, $f1
    div.s $f0, $f0, $f1
    swc1 $f0, 0xC10(s1)
    mtc1 v0, $f20
    sw v0, 0xC14(s1)
L003F9F94:
    lwc1 $f0, 0x1040(s4)
    addiu v0, zero, -0x100
    addiu s0, s1, 0x18
    addiu s5, s1, 0x1C
    addiu s6, s1, 0x20
    addiu fp, s1, 0x24
    swc1 $f0, 0x18(s1)
    lwc1 $f0, 0x1044(s4)
    swc1 $f0, 0x1C(s1)
    lwc1 $f0, 0x1048(s4)
    swc1 $f0, 0x20(s1)
    lw v1, 0x10(s4)
    or v0, v1, v0
    bnez s2, L003FA074
    sw v0, 0x24(s1)
    lw v0, 0x1C(s4)
    beql v0, zero, L003FA06C
    sw zero, 0x28(s1)
    lui v0, 0x85
    addiu v1, s3, 0x1
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1F0
    sw v0, 0x1FC(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_00517E30
    addiu a1, v0, 0x530
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x1E0
    addiu a0, sp, 0x1D90
    jal func_001F97A0
    addiu a1, sp, 0x1D0
    lwc1 $f0, 0x1D90(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1D94(sp)
    sw v0, 0x1DC(sp)
    swc1 $f0, 0x0(s0)
    sw v0, 0x1EC(sp)
    lwc1 $f0, 0x1D98(sp)
    sw v0, 0x1FC(sp)
    swc1 $f1, 0x0(s5)
    swc1 $f0, 0x0(s6)
    sw zero, 0x28(s1)
L003FA06C:
    b L003FA1D0
    swc1 $f20, 0x2C(s1)
L003FA074:
    lw v0, 0x4(s4)
    addiu v0, v0, -0x1
    bnel s2, v0, L003FA128
    lui v0, 0x85
    lui v0, 0x85
    addiu v1, s3, 0x1
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1C0
    sw v0, 0x1CC(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_00517E30
    addiu a1, v0, 0x530
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1C0
    jal func_000ED300
    addiu a2, sp, 0x1B0
    addiu a0, sp, 0x1D80
    jal func_001F97A0
    addiu a1, sp, 0x1A0
    lwc1 $f0, 0x1D80(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    lwc1 $f1, 0x1D84(sp)
    sw v1, 0x1AC(sp)
    swc1 $f0, 0x0(s0)
    sw v1, 0x1BC(sp)
    lwc1 $f0, 0x1D88(sp)
    sw v1, 0x1CC(sp)
    swc1 $f1, 0x0(s5)
    swc1 $f0, 0x0(s6)
    lw v1, 0x10(s4)
    sw v1, 0x0(fp)
    sw v0, 0x28(s1)
    b L003FA1D0
    swc1 $f20, 0x2C(s1)
L003FA128:
    addiu v1, s3, 0x1
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x190
    sw v0, 0x19C(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_00517E30
    addiu a1, v0, 0x530
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x190
    jal func_000ED300
    addiu a2, sp, 0x180
    addiu a0, sp, 0x1D70
    jal func_001F97A0
    addiu a1, sp, 0x170
    lwc1 $f3, 0x1D70(sp)
    lui v0, 0x85
    lwc1 $f2, 0x1D74(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1D78(sp)
    sw v0, 0x17C(sp)
    swc1 $f3, 0x0(s0)
    sw v0, 0x18C(sp)
    swc1 $f2, 0x0(s5)
    sw v0, 0x19C(sp)
    swc1 $f1, 0x0(s6)
    lwc1 $f1, 0x4(s4)
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.s.w $f1, $f1
    div.s $f0, $f0, $f1
    swc1 $f0, 0x28(s1)
    swc1 $f20, 0x2C(s1)
L003FA1D0:
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1040
    jal func_00517E30
    sw v0, 0x16C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x1080
    jal func_00517E30
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x160
    jal func_000ED300
    addiu a2, sp, 0x150
    addiu a0, sp, 0x1D60
    jal func_001F97A0
    addiu a1, sp, 0x140
    lwc1 $f2, 0x1D60(sp)
    lui a0, 0x85
    lwc1 $f1, 0x1D64(sp)
    addiu a0, a0, -0x5D40
    lwc1 $f0, 0x1D68(sp)
    sw a0, 0x14C(sp)
    swc1 $f2, 0xC18(s1)
    sw a0, 0x15C(sp)
    swc1 $f1, 0xC1C(s1)
    sw a0, 0x16C(sp)
    swc1 $f0, 0xC20(s1)
    addiu v0, zero, -0x100
    lw v1, 0x10(s4)
    addiu s0, s1, 0xC18
    addiu s5, s1, 0xC1C
    addiu s6, s1, 0xC20
    addiu fp, s1, 0xC24
    or v0, v1, v0
    bnez s2, L003FA30C
    sw v0, 0xC24(s1)
    lw v0, 0x1C(s4)
    beql v0, zero, L003FA300
    sw zero, 0xC28(s1)
    addiu v1, s3, 0x1
    sw a0, 0x13C(sp)
    sll v0, v1, 1
    addiu a0, sp, 0x130
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_00517E30
    addiu a1, v0, 0x1130
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x130
    jal func_000ED300
    addiu a2, sp, 0x120
    addiu a0, sp, 0x1D50
    jal func_001F97A0
    addiu a1, sp, 0x110
    lwc1 $f0, 0x1D50(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1D54(sp)
    sw v0, 0x11C(sp)
    swc1 $f0, 0x0(s0)
    sw v0, 0x12C(sp)
    lwc1 $f0, 0x1D58(sp)
    sw v0, 0x13C(sp)
    swc1 $f1, 0x0(s5)
    swc1 $f0, 0x0(s6)
    sw zero, 0xC28(s1)
L003FA300:
    lui v0, 0x3F80
    b L003FA45C
    sw v0, 0xC2C(s1)
L003FA30C:
    lw v0, 0x4(s4)
    addiu v0, v0, -0x1
    bnel s2, v0, L003FA3B8
    addiu v1, s3, 0x1
    addiu v1, s3, 0x1
    sw a0, 0x10C(sp)
    sll v0, v1, 1
    addiu a0, sp, 0x100
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_00517E30
    addiu a1, v0, 0x1130
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x100
    jal func_000ED300
    addiu a2, sp, 0xF0
    addiu a0, sp, 0x1D40
    jal func_001F97A0
    addiu a1, sp, 0xE0
    lwc1 $f0, 0x1D40(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    lwc1 $f1, 0x1D44(sp)
    sw v1, 0xEC(sp)
    swc1 $f0, 0x0(s0)
    sw v1, 0xFC(sp)
    lwc1 $f0, 0x1D48(sp)
    sw v1, 0x10C(sp)
    swc1 $f1, 0x0(s5)
    swc1 $f0, 0x0(s6)
    lw v1, 0x10(s4)
    sw v1, 0x0(fp)
    sw v0, 0xC28(s1)
    b L003FA45C
    sw v0, 0xC2C(s1)
L003FA3B8:
    sw a0, 0xDC(sp)
    sll v0, v1, 1
    addiu a0, sp, 0xD0
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_00517E30
    addiu a1, v0, 0x1130
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x520
    jal func_00517E30
    sw v0, 0xCC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xD0
    jal func_000ED300
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x1D30
    jal func_001F97A0
    addiu a1, sp, 0xB0
    lwc1 $f3, 0x1D30(sp)
    lui v0, 0x85
    lwc1 $f2, 0x1D34(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x1D38(sp)
    sw v0, 0xBC(sp)
    swc1 $f3, 0x0(s0)
    sw v0, 0xCC(sp)
    swc1 $f2, 0x0(s5)
    sw v0, 0xDC(sp)
    swc1 $f1, 0x0(s6)
    lui v0, 0x3F80
    lwc1 $f1, 0x4(s4)
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    cvt.s.w $f1, $f1
    div.s $f0, $f0, $f1
    swc1 $f0, 0xC28(s1)
    sw v0, 0xC2C(s1)
L003FA45C:
    addiu v0, s7, -0x1
    addiu s3, s3, 0x2
    andi s7, v0, 0x3F
    addiu s2, s2, 0x1
L003FA46C:
    lw v0, 0x4(s4)
    slt v0, s2, v0
    bnel v0, zero, L003F9798
    lwc1 $f1, -0x5F8C(gp)
    lw a0, -0x52C4(gp)
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    jal func_00525EF0
    daddu a0, v0, zero
    lw v0, -0x4368(gp)
    bnel v0, zero, L003FA4F0
    lw a0, -0x4368(gp)
    lb v0, -0x5310(gp)
    bnez v0, L003FA4E0
    nop
    lui a0, 0x87
    jal CTextureSwap_Construct
    addiu a0, a0, 0x7240
    lui a0, 0x87
    lui a1, 0x51
    lui a2, 0x89
    addiu a0, a0, 0x7240
    addiu a1, a1, -0x6E40
    jal func_00539F80
    addiu a2, a2, 0x15E8
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L003FA4E0:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, -0x4368(gp)
    lw a0, -0x4368(gp)
L003FA4F0:
    addiu a1, s4, 0x30
    jal func_00509500
    daddu a2, zero, zero
    lw v0, -0x4368(gp)
    bnel v0, zero, L003FA554
    lw a0, -0x4368(gp)
    lb v0, -0x5310(gp)
    bnez v0, L003FA544
    nop
    lui a0, 0x87
    jal CTextureSwap_Construct
    addiu a0, a0, 0x7240
    lui a0, 0x87
    lui a1, 0x51
    lui a2, 0x89
    addiu a0, a0, 0x7240
    addiu a1, a1, -0x6E40
    jal func_00539F80
    addiu a2, a2, 0x15E8
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L003FA544:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, -0x4368(gp)
    lw a0, -0x4368(gp)
L003FA554:
    jal func_005096A0
    addiu a1, s4, 0x30
    lw a0, 0x109C(s4)
    bnel a0, zero, L003FA57C
    addiu v1, zero, 0x1
    lw a1, 0x20(s4)
    jal func_005256E0
    daddu a0, v0, zero
    b L003FA5B0
    addiu a0, zero, 0x2
L003FA57C:
    bnel a0, v1, L003FA598
    addiu v1, zero, 0x2
    daddu a0, v0, zero
    jal func_005256E0
    daddu a1, zero, zero
    b L003FA5AC
    nop
L003FA598:
    bne a0, v1, L003FA5AC
    nop
    daddu a0, v0, zero
    jal func_005256E0
    daddu a1, zero, zero
L003FA5AC:
    addiu a0, zero, 0x2
L003FA5B0:
    jal func_00528130
    nop
    jal func_00527EB0
    daddu a0, zero, zero
    jal func_00525660
    daddu a0, zero, zero
    addiu a0, zero, 0x4
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    jal func_00526050
    daddu a3, zero, zero
    addiu a0, zero, 0x1
    addiu a1, sp, 0x530
    jal func_005265A0
    daddu a2, s3, zero
    daddu a2, s3, zero
    addiu a0, zero, 0x1
    jal func_005265A0
    addiu a1, sp, 0x1130
    jal func_005267A0
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x51C(sp)
    sw v1, 0x52C(sp)
L003FA614:
    ld ra, 0xA0(sp)
L003FA618:
    lwc1 $f22, 0x8(sp)
    lq fp, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1E10
}
#pragma schedule on

