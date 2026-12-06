/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_000F6BC0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9510(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9F00(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA490(void);
extern "C" void func_00201E80(void);
extern "C" void func_00201EA0(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00212E80(void);
extern "C" void func_002A9BE0(void);
extern "C" void Message_MsgGetForwardPathRunningInfo_MakeSharedPtr(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void CPlayer3DForwardCamera_vfunc05(void) {
    addiu sp, sp, -0x830
    sd ra, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    daddu s1, a0, zero
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_001640A0
    daddu a0, s1, zero
    mov.s $f25, $f0
    jal func_000F6AF0
    daddu a0, s1, zero
    mov.s $f21, $f0
    jal func_000F6AF0
    daddu a0, s1, zero
    lw v0, 0x60(s1)
    daddu a1, zero, zero
    swc1 $f0, 0x14(v0)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s3, v0, zero
    lw s2, 0x344(s0)
    lui v0, 0x85
    addiu a0, sp, 0x800
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x80C(sp)
    lui v0, 0x85
    sw zero, 0x7E0(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x7EC(sp)
    addiu v0, sp, 0x800
    beqz s3, L002D7AD0
    sw v0, 0x7F0(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x7E0
L002D7AD0:
    lw a2, 0x7F0(sp)
    addiu a0, sp, 0x4A0
    jal func_000DB420
    addiu a1, sp, 0x800
    lui v0, 0x85
    addiu a0, sp, 0x7D0
    addiu v0, v0, -0x5D40
    sw v0, 0x4AC(sp)
    jal func_001F94C0
    sw v0, 0x7DC(sp)
    lui v0, 0x85
    sw zero, 0x7B0(sp)
    addiu v0, v0, 0x998
    sw v0, 0x7BC(sp)
    addiu v0, sp, 0x7D0
    beqz s3, L002D7B28
    sw v0, 0x7C0(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x7B0
L002D7B28:
    lw a2, 0x7C0(sp)
    addiu a0, sp, 0x490
    jal func_000DB420
    addiu a1, sp, 0x7D0
    lui v0, 0x85
    addiu a0, sp, 0x7A0
    addiu v0, v0, -0x5D40
    sw v0, 0x49C(sp)
    jal func_001F94C0
    sw v0, 0x7AC(sp)
    lui v0, 0x85
    sw zero, 0x780(sp)
    addiu v0, v0, 0x28F8
    sw v0, 0x78C(sp)
    addiu v0, sp, 0x7A0
    beqz s3, L002D7B80
    sw v0, 0x790(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a1, sp, 0x780
L002D7B80:
    lw a2, 0x790(sp)
    addiu a0, sp, 0x480
    jal func_000DB420
    addiu a1, sp, 0x7A0
    lui v0, 0x85
    addiu a0, sp, 0x770
    addiu v0, v0, -0x5D40
    sw v0, 0x48C(sp)
    jal func_001F94C0
    sw v0, 0x77C(sp)
    lui v0, 0x85
    sw zero, 0x750(sp)
    addiu v0, v0, 0x2908
    sw v0, 0x75C(sp)
    addiu v0, sp, 0x770
    beqz s3, L002D7BD8
    sw v0, 0x760(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xC4(t9)
    jalr ra, t9
    addiu a1, sp, 0x750
L002D7BD8:
    lw a2, 0x760(sp)
    addiu a0, sp, 0x470
    jal func_000DB420
    addiu a1, sp, 0x770
    lui v0, 0x85
    sw zero, 0x730(sp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x730
    sw v0, 0x47C(sp)
    lui v0, 0x85
    sb zero, 0x740(sp)
    addiu v0, v0, -0x5090
    beqz s3, L002D7C20
    sw v0, 0x73C(sp)
    lw t9, 0x1C(s3)
    lw t9, 0xB0(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002D7C20:
    lui v0, 0x85
    addiu a0, sp, 0x710
    addiu v0, v0, 0x2A18
    sw zero, 0x6F0(sp)
    sw v0, 0x6FC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x71C(sp)
    beqz s3, L002D7C60
    nop
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xD4(t9)
    jalr ra, t9
    addiu a1, sp, 0x6F0
L002D7C60:
    lui v0, 0x85
    sw zero, 0x6D0(sp)
    addiu v0, v0, 0x30E8
    sb zero, 0x6E0(sp)
    sw v0, 0x6DC(sp)
    beqz s3, L002D7C90
    sb zero, 0x6E1(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0x214(t9)
    jalr ra, t9
    addiu a1, sp, 0x6D0
L002D7C90:
    lui v0, 0x85
    sw zero, 0x6B0(sp)
    addiu v0, v0, 0x29E8
    sb zero, 0x6C0(sp)
    beqz s3, L002D7CBC
    sw v0, 0x6BC(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xE0(t9)
    jalr ra, t9
    addiu a1, sp, 0x6B0
L002D7CBC:
    jal func_000F6BC0
    daddu a0, s1, zero
    andi v0, v0, 0xFF
    bnel v0, zero, L002D7EB0
    lbu v0, 0x740(sp)
    addiu a0, sp, 0x820
    addiu a1, sp, 0x82C
    addiu a2, s1, 0x90
    addiu a3, s1, 0xB0
    addiu t0, s1, 0xA0
    jal Message_MsgGetForwardPathRunningInfo_MakeSharedPtr
    addiu t1, s1, 0xC0
    lw v1, 0x820(sp)
    lw v0, 0x824(sp)
    sw v1, 0x818(sp)
    beqz v0, L002D7D10
    sw v0, 0x81C(sp)
    lw v1, 0x81C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002D7D10:
    lui a1, 0x7D
    daddu a3, s2, zero
    addiu a0, s0, 0x20
    addiu a1, a1, -0xDE0
    addiu a2, zero, 0x171
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x818
    lw s3, 0x81C(sp)
    beqz s3, L002D7D78
    andi s2, v0, 0xFF
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002D7D78
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002D7D78
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002D7D78:
    lw s3, 0x824(sp)
    beqz s3, L002D7DC4
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002D7DC4
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002D7DC4
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002D7DC4:
    bnel s2, zero, L002D7E18
    addiu a0, sp, 0x440
    addiu a0, s1, 0xA0
    jal func_001F9300
    addiu a1, sp, 0x7D0
    mov.s $f12, $f0
    addiu a0, sp, 0x460
    jal func_0016F6E0
    addiu a1, s1, 0xA0
    addiu a0, sp, 0x450
    addiu a1, sp, 0x460
    jal func_0016F6D0
    mov.s $f12, $f25
    addiu a0, s1, 0x90
    jal func_001F92E0
    addiu a1, sp, 0x450
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x45C(sp)
    sw v0, 0x46C(sp)
    addiu a0, sp, 0x440
L002D7E18:
    addiu a1, s1, 0xA0
    jal func_000ED2F0
    addiu a2, s1, 0xD0
    lui v1, 0x4000
    lui v0, 0x3F80
    mtc1 v1, $f0
    nop
    div.s $f2, $f25, $f0
    lwc1 $f1, -0x6828(gp)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.lt.s $f0, $f1
    bc1fl L002D7E54
    mov.s $f0, $f1
L002D7E54:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002D7E68
    mov.s $f12, $f0
L002D7E68:
    addiu a0, sp, 0x430
    jal func_0016F6D0
    addiu a1, sp, 0x440
    addiu a0, s1, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x430
    lui v0, 0x85
    addiu a0, sp, 0x420
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xA0
    sw v0, 0x43C(sp)
    addiu a2, s1, 0xD0
    jal func_000DB420
    sw v0, 0x44C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x42C(sp)
    lbu v0, 0x740(sp)
L002D7EB0:
    beql v0, zero, L002D7EC4
    addiu a0, sp, 0x7D0
    jal func_002A9BE0
    lw a0, 0x60(s1)
    addiu a0, sp, 0x7D0
L002D7EC4:
    jal func_001F9300
    addiu a1, sp, 0x7A0
    mov.s $f12, $f0
    addiu a0, sp, 0x6A0
    jal func_0016F6E0
    addiu a1, sp, 0x7A0
    addiu a0, sp, 0x690
    addiu a1, sp, 0x7D0
    jal func_000ED2F0
    addiu a2, sp, 0x6A0
    jal func_001F93B0
    addiu a0, sp, 0x690
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L002D7F3C
    addiu a0, sp, 0x770
    addiu a0, sp, 0x410
    jal func_001F93C0
    addiu a1, sp, 0x690
    addiu a0, sp, 0x400
    addiu a1, sp, 0x770
    jal func_000DB420
    addiu a2, sp, 0x410
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x40C(sp)
    sw v0, 0x41C(sp)
    addiu a0, sp, 0x770
L002D7F3C:
    jal func_001F9300
    addiu a1, s1, 0xA0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L002D7F68
    nop
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, s1, 0xA0
L002D7F68:
    lui v0, 0x85
    addiu a0, sp, 0x680
    addiu v0, v0, -0x5D40
    sw v0, 0x69C(sp)
    sw v0, 0x6AC(sp)
    jal func_001F94C0
    sw v0, 0x68C(sp)
    addiu a0, sp, 0x3F0
    addiu a1, s1, 0xA0
    jal func_001F9310
    addiu a2, s1, 0xB0
    addiu a0, sp, 0x3E0
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0x3F0
    lui v0, 0x85
    addiu a0, sp, 0x670
    addiu v0, v0, -0x5D40
    sw v0, 0x3EC(sp)
    sw v0, 0x3FC(sp)
    jal func_001F94C0
    sw v0, 0x67C(sp)
    lui v0, 0x85
    addiu a0, s1, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3D0
    sw v0, 0x3DC(sp)
    lui v0, 0x3F80
    sw zero, 0x3D0(sp)
    sw v0, 0x3D4(sp)
    jal func_001F9300
    sw zero, 0x3D8(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    sub.s $f0, $f1, $f0
    c.lt.s $f1, $f0
    bc1fl L002D8004
    mov.s $f1, $f0
L002D8004:
    mtc1 zero, $f4
    nop
    c.le.s $f4, $f1
    bc1tl L002D8018
    mov.s $f4, $f1
L002D8018:
    lwc1 $f2, -0x6840(gp)
    lui v0, 0x85
    lwc1 $f3, -0x4CF0(gp)
    addiu v0, v0, -0x5D40
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    lwc1 $f0, -0x6838(gp)
    madd.s $f1, $f3, $f4
    lwc1 $f5, -0x683C(gp)
    c.lt.s $f0, $f1
    bc1f L002D8054
    sw v0, 0x3DC(sp)
    b L002D8058
    nop
L002D8054:
    mov.s $f0, $f1
L002D8058:
    c.le.s $f5, $f0
    bc1tl L002D8064
    mov.s $f5, $f0
L002D8064:
    lwc1 $f2, -0x6834(gp)
    lwc1 $f4, 0xC0(s1)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    lwc1 $f3, -0x4CEC(gp)
    lwc1 $f0, -0x682C(gp)
    madd.s $f1, $f4, $f3
    c.lt.s $f0, $f1
    bc1f L002D8098
    lwc1 $f2, -0x6830(gp)
    b L002D809C
    nop
L002D8098:
    mov.s $f0, $f1
L002D809C:
    c.le.s $f2, $f0
    bc1tl L002D80A8
    mov.s $f2, $f0
L002D80A8:
    mul.s $f20, $f5, $f2
    addiu a0, sp, 0x660
    addiu a1, sp, 0x800
    jal func_000ED2F0
    addiu a2, s1, 0x90
    addiu a0, sp, 0x3C0
    addiu a1, sp, 0x800
    jal func_000ED2F0
    addiu a2, s1, 0x90
    addiu a0, sp, 0x3C0
    jal func_001F9300
    addiu a1, s1, 0xB0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L002D80F0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002D80F0:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L002D8194
    sw v0, 0x3CC(sp)
    addiu a0, sp, 0x660
    jal func_001F9300
    addiu a1, sp, 0x7A0
    mov.s $f12, $f0
    addiu a0, sp, 0x650
    jal func_0016F6E0
    addiu a1, sp, 0x7A0
    addiu a0, sp, 0x640
    addiu a1, sp, 0x660
    jal func_000ED2F0
    addiu a2, sp, 0x650
    mov.s $f12, $f20
    addiu a0, sp, 0x3B0
    jal func_0016F6D0
    addiu a1, sp, 0x640
    addiu a0, sp, 0x3A0
    addiu a1, sp, 0x3B0
    jal func_000ED300
    addiu a2, sp, 0x650
    addiu a0, sp, 0x390
    addiu a1, sp, 0x3A0
    jal func_000ED300
    addiu a2, s1, 0x90
    addiu a0, sp, 0x380
    addiu a1, sp, 0x670
    jal func_000DB420
    addiu a2, sp, 0x390
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
    sw v0, 0x64C(sp)
    b L002D81D8
    sw v0, 0x65C(sp)
L002D8194:
    mov.s $f12, $f20
    addiu a0, sp, 0x370
    jal func_0016F6D0
    addiu a1, sp, 0x660
    addiu a0, sp, 0x360
    addiu a1, sp, 0x370
    jal func_000ED300
    addiu a2, s1, 0x90
    addiu a0, sp, 0x350
    addiu a1, sp, 0x670
    jal func_000DB420
    addiu a2, sp, 0x360
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
L002D81D8:
    lui v0, 0x85
    addiu a0, sp, 0x7D0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xA0
    jal func_001F9300
    sw v0, 0x66C(sp)
    lwc1 $f1, -0x686C(gp)
    mtc1 zero, $f2
    add.s $f0, $f1, $f0
    c.le.s $f2, $f0
    bc1tl L002D8208
    mov.s $f2, $f0
L002D8208:
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f20, $f25, $f0
    lui v0, 0x3F80
    lwc1 $f1, -0x6868(gp)
    lwc1 $f0, -0x6864(gp)
    mul.s $f3, $f2, $f1
    mul.s $f0, $f0, $f20
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002D8240
    mov.s $f1, $f0
L002D8240:
    lwc1 $f0, 0x70(s1)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f1
    bc1t L002D8260
    sub.s $f3, $f3, $f0
    b L002D8268
    lwc1 $f1, 0x70(s1)
L002D8260:
    mov.s $f2, $f1
    lwc1 $f1, 0x70(s1)
L002D8268:
    addiu a0, sp, 0x340
    mtc1 zero, $f0
    addiu a1, s1, 0xA0
    adda.s $f0, $f1
    madd.s $f12, $f3, $f2
    jal func_0016F6D0
    swc1 $f12, 0x70(s1)
    addiu a0, sp, 0x670
    jal func_001F92E0
    addiu a1, sp, 0x340
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xB0
    lwc1 $f12, -0x4CF4(gp)
    jal func_0016F6E0
    sw v0, 0x34C(sp)
    addiu a0, sp, 0x670
    jal func_001F92E0
    addiu a1, sp, 0x330
    lui a2, 0x85
    lui v1, 0x76
    addiu a2, a2, -0x5D40
    addiu v1, v1, -0x1028
    sw a2, 0x33C(sp)
    addiu v0, zero, 0x1
    lw a1, 0xFC(s1)
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    lbu v1, 0x0(v1)
    bnel v1, v0, L002D8620
    lw a1, 0xFC(s1)
    sw a2, 0x32C(sp)
    addiu a0, sp, 0x320
    jal func_00517E30
    addiu a1, s0, 0x164
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0x31C(sp)
    addiu a0, sp, 0x630
    addiu a1, sp, 0x320
    jal func_000ED2F0
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu a0, sp, 0x620
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x158
    sw v0, 0x31C(sp)
    sw v0, 0x32C(sp)
    jal func_00517E30
    sw v0, 0x62C(sp)
    addiu a0, sp, 0x610
    addiu a1, sp, 0x630
    jal func_001F9310
    addiu a2, sp, 0x620
    jal Vec3_Normalize
    addiu a0, sp, 0x610
    addiu a0, sp, 0x710
    jal func_001F9300
    addiu a1, sp, 0x610
    mov.s $f22, $f0
    addiu a0, sp, 0x7D0
    jal func_001F9300
    addiu a1, sp, 0x610
    lwc1 $f1, -0x681C(gp)
    c.lt.s $f1, $f22
    bc1fl L002D83B8
    neg.s $f1, $f1
    lw v1, 0xF4(s1)
    addiu v0, zero, -0x1
    beql v1, v0, L002D83A4
    addiu v0, zero, -0x1
    sw zero, 0xF8(s1)
    addiu v0, zero, -0x1
L002D83A4:
    sw v0, 0xF4(s1)
    lwc1 $f1, 0xF8(s1)
    add.s $f1, $f1, $f25
    b L002D83EC
    swc1 $f1, 0xF8(s1)
L002D83B8:
    c.lt.s $f22, $f1
    bc1fl L002D83F0
    lwc1 $f2, 0xF8(s1)
    lw v1, 0xF4(s1)
    addiu v0, zero, 0x1
    beql v1, v0, L002D83DC
    addiu v0, zero, 0x1
    sw zero, 0xF8(s1)
    addiu v0, zero, 0x1
L002D83DC:
    sw v0, 0xF4(s1)
    lwc1 $f1, 0xF8(s1)
    add.s $f1, $f1, $f25
    swc1 $f1, 0xF8(s1)
L002D83EC:
    lwc1 $f2, 0xF8(s1)
L002D83F0:
    lwc1 $f1, -0x6818(gp)
    c.lt.s $f1, $f2
    bc1fl L002D8424
    lbu v0, 0x6E0(sp)
    lw v1, 0xF4(s1)
    addiu v0, zero, -0x1
    bnel v1, v0, L002D841C
    lui v0, 0x3F80
    lui v0, 0xBF80
    b L002D8420
    sw v0, 0xF0(s1)
L002D841C:
    sw v0, 0xF0(s1)
L002D8420:
    lbu v0, 0x6E0(sp)
L002D8424:
    beqz v0, L002D8468
    nop
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002D8458
    addiu v1, zero, 0x1
    addiu v1, zero, -0x1
    lui v0, 0xBF80
    sw v1, 0xF4(s1)
    swc1 $f1, 0xF8(s1)
    b L002D8468
    sw v0, 0xF0(s1)
L002D8458:
    lui v0, 0x3F80
    sw v1, 0xF4(s1)
    swc1 $f1, 0xF8(s1)
    sw v0, 0xF0(s1)
L002D8468:
    lui v0, 0x85
    addiu a0, sp, 0x600
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x60C(sp)
    lw a1, 0xFC(s1)
    lui v1, 0x76
    addiu v1, v1, -0x101C
    addiu v0, zero, 0x1
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    lw v1, 0x0(v1)
    beql v1, v0, L002D8504
    lui v0, 0x3F80
    addiu v0, zero, -0x1
    beql v1, v0, L002D84BC
    lui v0, 0xBF80
    b L002D854C
    lwc1 $f12, 0xF0(s1)
L002D84BC:
    addiu a0, sp, 0x300
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x610
    lwc1 $f12, -0x6814(gp)
    addiu a0, sp, 0x2F0
    jal func_0016F6D0
    addiu a1, sp, 0x300
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x600
    jal func_000DB420
    addiu a2, sp, 0x2F0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2EC(sp)
    sw v0, 0x2FC(sp)
    b L002D858C
    sw v0, 0x30C(sp)
L002D8504:
    addiu a0, sp, 0x2D0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x610
    lwc1 $f12, -0x6814(gp)
    addiu a0, sp, 0x2C0
    jal func_0016F6D0
    addiu a1, sp, 0x2D0
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x600
    jal func_000DB420
    addiu a2, sp, 0x2C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    b L002D858C
    sw v0, 0x2DC(sp)
L002D854C:
    addiu a0, sp, 0x2A0
    jal func_0016F6D0
    addiu a1, sp, 0x610
    lwc1 $f12, -0x6814(gp)
    addiu a0, sp, 0x290
    jal func_0016F6D0
    addiu a1, sp, 0x2A0
    addiu a0, sp, 0x280
    addiu a1, sp, 0x600
    jal func_000DB420
    addiu a2, sp, 0x290
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
L002D858C:
    addiu a0, sp, 0x270
    addiu a1, sp, 0x600
    jal func_000ED2F0
    addiu a2, s1, 0xE0
    lwc1 $f1, -0x6810(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f25
    c.lt.s $f0, $f1
    bc1fl L002D85BC
    mov.s $f0, $f1
L002D85BC:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002D85D0
    mov.s $f12, $f0
L002D85D0:
    addiu a0, sp, 0x260
    jal func_0016F6D0
    addiu a1, sp, 0x270
    addiu a0, s1, 0xE0
    jal func_001F92E0
    addiu a1, sp, 0x260
    lui v0, 0x85
    addiu a0, sp, 0x670
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xE0
    sw v0, 0x26C(sp)
    jal func_001F92E0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x60C(sp)
    sw v0, 0x61C(sp)
    sw v0, 0x62C(sp)
    sw v0, 0x63C(sp)
    lw a1, 0xFC(s1)
L002D8620:
    lui v1, 0x76
    addiu v1, v1, -0x1020
    addiu v0, zero, 0x1
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    lbu v1, 0x0(v1)
    bnel v1, v0, L002D88F4
    addiu a0, sp, 0x1F0
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.eq.s $f0, $f21
    bc1f L002D88F0
    nop
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x164
    jal func_00517E30
    sw v0, 0x25C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x5F0
    addiu a1, sp, 0x250
    jal func_000ED2F0
    addiu a2, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0x5F0
    addiu v0, v0, -0x5D40
    sw v0, 0x24C(sp)
    jal Vec3_Normalize
    sw v0, 0x25C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5E0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x158
    jal func_00517E30
    sw v0, 0x5EC(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x5E0
    addiu a0, sp, 0x5D0
    addiu a1, sp, 0x5F0
    jal func_001F9310
    addiu a2, sp, 0x5E0
    jal Vec3_Normalize
    addiu a0, sp, 0x5D0
    addiu a0, sp, 0x5C0
    addiu a1, sp, 0x670
    jal func_000ED2F0
    addiu a2, s1, 0x110
    addiu a0, sp, 0x5C0
    jal func_001F9300
    addiu a1, sp, 0x5D0
    mov.s $f21, $f0
    addiu a0, sp, 0x5C0
    jal func_001F9300
    addiu a1, sp, 0x5E0
    mov.s $f24, $f0
    addiu a0, sp, 0x5C0
    jal func_001F9300
    addiu a1, sp, 0x5F0
    lwc1 $f1, -0x6808(gp)
    lwc1 $f3, -0x67F8(gp)
    mul.s $f23, $f21, $f1
    sub.s $f1, $f21, $f23
    c.lt.s $f3, $f1
    bc1fl L002D8750
    sub.s $f2, $f21, $f23
    sub.s $f23, $f21, $f3
    sub.s $f2, $f21, $f23
L002D8750:
    neg.s $f1, $f3
    c.lt.s $f2, $f1
    bc1fl L002D8768
    lwc1 $f1, -0x67FC(gp)
    add.s $f23, $f21, $f3
    lwc1 $f1, -0x67FC(gp)
L002D8768:
    lwc1 $f3, -0x67E4(gp)
    mul.s $f22, $f0, $f1
    sub.s $f1, $f0, $f22
    c.lt.s $f3, $f1
    bc1fl L002D8788
    sub.s $f2, $f0, $f22
    sub.s $f22, $f0, $f3
    sub.s $f2, $f0, $f22
L002D8788:
    neg.s $f1, $f3
    c.lt.s $f2, $f1
    bc1fl L002D87A0
    lbu v0, 0x6C0(sp)
    add.s $f22, $f0, $f3
    lbu v0, 0x6C0(sp)
L002D87A0:
    beqz v0, L002D87FC
    nop
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f24
    bc1fl L002D87C0
    lwc1 $f0, -0x67E8(gp)
    lwc1 $f0, -0x6800(gp)
L002D87C0:
    mul.s $f21, $f24, $f0
    sub.s $f0, $f24, $f21
    lwc1 $f1, -0x67F0(gp)
    c.lt.s $f1, $f0
    bc1fl L002D87E0
    lwc1 $f2, -0x67E8(gp)
    sub.s $f21, $f24, $f1
    lwc1 $f2, -0x67E8(gp)
L002D87E0:
    sub.s $f1, $f24, $f21
    neg.s $f0, $f2
    c.lt.s $f1, $f0
    bc1fl L002D8850
    addiu a0, sp, 0x230
    b L002D884C
    add.s $f21, $f24, $f2
L002D87FC:
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f24
    bc1fl L002D8814
    lwc1 $f0, -0x67EC(gp)
    lwc1 $f0, -0x6804(gp)
L002D8814:
    mul.s $f21, $f24, $f0
    sub.s $f0, $f24, $f21
    lwc1 $f1, -0x67F4(gp)
    c.lt.s $f1, $f0
    bc1fl L002D8834
    lwc1 $f2, -0x67EC(gp)
    sub.s $f21, $f24, $f1
    lwc1 $f2, -0x67EC(gp)
L002D8834:
    sub.s $f1, $f24, $f21
    neg.s $f0, $f2
    c.lt.s $f1, $f0
    bc1f L002D884C
    nop
    add.s $f21, $f24, $f2
L002D884C:
    addiu a0, sp, 0x230
L002D8850:
    addiu a1, sp, 0x670
    jal func_000DB420
    addiu a2, s1, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x5F0
    mov.s $f12, $f22
    jal func_0016F6D0
    sw v0, 0x23C(sp)
    addiu a0, sp, 0x670
    jal func_001F92E0
    addiu a1, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x5E0
    mov.s $f12, $f21
    jal func_0016F6D0
    sw v0, 0x22C(sp)
    addiu a0, sp, 0x670
    jal func_001F92E0
    addiu a1, sp, 0x210
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x5D0
    mov.s $f12, $f23
    jal func_0016F6D0
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x670
    jal func_001F92E0
    addiu a1, sp, 0x200
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    sw v0, 0x5CC(sp)
    sw v0, 0x5DC(sp)
    sw v0, 0x5EC(sp)
    sw v0, 0x5FC(sp)
L002D88F0:
    addiu a0, sp, 0x1F0
L002D88F4:
    addiu a1, s1, 0x110
    jal func_000DB420
    addiu a2, sp, 0x670
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x7A0
    sw v0, 0x1FC(sp)
    jal func_000ED2F0
    addiu a2, s1, 0x80
    lwc1 $f1, -0x6848(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L002D893C
    mov.s $f0, $f1
L002D893C:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002D8950
    mov.s $f12, $f0
L002D8950:
    addiu a0, sp, 0x1D0
    jal func_0016F6D0
    addiu a1, sp, 0x1E0
    addiu a0, s1, 0x80
    jal func_001F92E0
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    addiu a0, s1, 0x80
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    jal Vec3_Normalize
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x5B0
    addiu a1, sp, 0x1C0
    jal func_000ED2F0
    addiu a2, sp, 0x670
    lui v0, 0x85
    addiu a1, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    lw a0, 0xFC(s1)
    lui v0, 0x76
    addiu v0, v0, -0x101F
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 3
    addu v0, v0, v1
    lbu v0, 0x0(v0)
    bne v0, a1, L002D8A04
    daddiu s2, zero, 0x1
    addiu a0, s1, 0xA0
    jal func_001F9300
    addiu a1, sp, 0x5B0
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002D8A08
    andi s2, s2, 0xFF
    daddu s2, zero, zero
L002D8A04:
    andi s2, s2, 0xFF
L002D8A08:
    addiu v0, zero, 0x1
    bnel s2, v0, L002D8A4C
    addiu a0, sp, 0x1A0
    addiu a0, sp, 0x5B0
    jal func_001F9300
    addiu a1, sp, 0x680
    mov.s $f12, $f0
    addiu a0, sp, 0x1B0
    jal func_0016F6E0
    addiu a1, sp, 0x680
    addiu a0, sp, 0x5B0
    jal func_001F92F0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x1A0
L002D8A4C:
    addiu a1, sp, 0x670
    jal func_000ED2F0
    addiu a2, s1, 0x90
    addiu a0, sp, 0x1A0
    jal func_001F9300
    addiu a1, s1, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    addiu v0, zero, 0x1
    bne s2, v0, L002D8AC4
    mov.s $f20, $f0
    lwc1 $f2, 0x74(s1)
    mtc1 zero, $f1
    nop
    sub.s $f0, $f0, $f2
    c.le.s $f1, $f0
    bc1tl L002D8A98
    mov.s $f1, $f0
L002D8A98:
    lwc1 $f0, -0x7E50(gp)
    addiu a0, sp, 0x190
    addiu a1, s1, 0xB0
    jal func_0016F6E0
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x5B0
    jal func_001F92E0
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
L002D8AC4:
    addiu a0, sp, 0x5B0
    jal Vec3_Normalize
    swc1 $f20, 0x74(s1)
    mtc1 zero, $f21
    addiu v0, zero, 0x1
    bne s2, v0, L002D8BC4
    mov.s $f22, $f21
    lwc1 $f0, 0x5B8(sp)
    lwc1 $f1, 0x5B0(sp)
    lwc1 $f12, 0x5B4(sp)
    mul.s $f0, $f0, $f0
    adda.s $f21, $f0
    madd.s $f0, $f1, $f1
    sqrt.s $f13, $f0
    nop
    nop
    jal func_0067B4B8
    nop
    lw a0, 0xFC(s1)
    lui v0, 0x76
    addiu v0, v0, -0x102C
    lwc1 $f3, -0x7E3C(gp)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 3
    addu v0, v0, v1
    lwc1 $f2, 0x0(v0)
    mov.s $f1, $f21
    adda.s $f1, $f2
    jal func_000F28E0
    msub.s $f12, $f3, $f0
    lwc1 $f1, -0x6824(gp)
    lwc1 $f12, 0x5B0(sp)
    lwc1 $f13, 0x5B8(sp)
    jal func_0067B4B8
    mul.s $f23, $f1, $f0
    lui a1, 0x7C
    addiu a0, sp, 0x570
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x570
    jal func_001F9F90
    mov.s $f12, $f20
    lwc1 $f0, -0x7E84(gp)
    addiu a0, sp, 0x570
    neg.s $f1, $f23
    jal func_001F9F00
    mul.s $f12, $f0, $f1
    neg.s $f12, $f20
    jal func_001F9F90
    addiu a0, sp, 0x570
    addiu a0, sp, 0x180
    addiu a1, sp, 0x570
    jal func_001DA790
    addiu a2, sp, 0x5B0
    addiu a0, sp, 0x170
    addiu a1, sp, 0x5B0
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
L002D8BC4:
    lwc1 $f1, 0x5B8(sp)
    lwc1 $f0, 0x5B0(sp)
    lwc1 $f12, 0x5B4(sp)
    mula.s $f1, $f1
    madd.s $f0, $f0, $f0
    sqrt.s $f13, $f0
    nop
    nop
    jal func_0067B4B8
    nop
    lw a0, 0xFC(s1)
    lui v0, 0x76
    mtc1 zero, $f1
    addiu v0, v0, -0x1030
    c.lt.s $f0, $f1
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 3
    addu v0, v0, v1
    lwc1 $f2, 0x0(v0)
    bc1f L002D8C58
    mov.s $f20, $f0
    lwc1 $f3, -0x7E3C(gp)
    adda.s $f1, $f2
    lwc1 $f2, -0x6854(gp)
    mul.s $f0, $f3, $f0
    lwc1 $f1, -0x6858(gp)
    madd.s $f12, $f0, $f2
    c.lt.s $f12, $f1
    bc1fl L002D8C48
    addiu a0, sp, 0x5B0
    mov.s $f12, $f1
    addiu a0, sp, 0x5B0
L002D8C48:
    jal func_001F94D0
    nop
    b L002D8C78
    lwc1 $f12, -0x685C(gp)
L002D8C58:
    adda.s $f1, $f2
    addiu a0, sp, 0x5B0
    lwc1 $f2, -0x7E3C(gp)
    lwc1 $f1, -0x6850(gp)
    mul.s $f0, $f2, $f0
    jal func_001F94D0
    madd.s $f12, $f0, $f1
    lwc1 $f12, -0x685C(gp)
L002D8C78:
    jal func_001F94D0
    addiu a0, sp, 0x5B0
    lwc1 $f1, 0x170(s0)
    addiu a0, sp, 0x5B0
    lwc1 $f0, -0x757C(gp)
    lwc1 $f2, -0x7ED4(gp)
    cvt.s.w $f1, $f1
    cvt.s.w $f0, $f0
    mul.s $f1, $f2, $f1
    mul.s $f0, $f2, $f0
    div.s $f12, $f0, $f1
    nop
    nop
    jal func_001F94D0
    nop
    addiu v0, zero, 0x1
    bnel s2, v0, L002D8CEC
    addiu v0, zero, 0x1
    lwc1 $f2, -0x7E84(gp)
    lwc1 $f1, -0x684C(gp)
    mtc1 zero, $f0
    nop
    add.s $f0, $f20, $f0
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1f L002D8CE8
    nop
    sub.s $f21, $f1, $f20
L002D8CE8:
    addiu v0, zero, 0x1
L002D8CEC:
    bne s2, v0, L002D8D74
    nop
    lwc1 $f13, 0x5B8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x5B0(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x530
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x530
    jal func_001F9F90
    mov.s $f12, $f20
    neg.s $f12, $f22
    jal func_001F9F90
    addiu a0, sp, 0x530
    neg.s $f12, $f21
    jal func_001F9F00
    addiu a0, sp, 0x530
    neg.s $f12, $f20
    jal func_001F9F90
    addiu a0, sp, 0x530
    addiu a0, sp, 0x160
    addiu a1, sp, 0x530
    jal func_001DA790
    addiu a2, sp, 0x5B0
    addiu a0, sp, 0x150
    addiu a1, sp, 0x5B0
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
L002D8D74:
    lui v0, 0x85
    addiu a0, sp, 0x520
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x140
    sw v0, 0x14C(sp)
    lwc1 $f12, -0x6844(gp)
    lui v0, 0x3F80
    addiu a2, s1, 0x80
    sw v0, 0x144(sp)
    sw zero, 0x140(sp)
    jal func_001F9510
    sw zero, 0x148(sp)
    lui v0, 0x85
    addiu a0, sp, 0x520
    addiu v0, v0, -0x5D40
    jal Vec3_Normalize
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x510
    addiu a1, sp, 0x670
    jal func_000ED300
    addiu a2, sp, 0x5B0
    lw a2, 0xFC(s1)
    lui v0, 0x76
    addiu v0, v0, -0x1024
    addiu a0, sp, 0x130
    lwc1 $f0, -0x6860(gp)
    addiu a1, s1, 0xB0
    sll v1, a2, 1
    addu v1, v1, a2
    sll v1, v1, 3
    addu v0, v0, v1
    lwc1 $f1, 0x0(v0)
    jal func_0016F6E0
    add.s $f12, $f0, $f1
    addiu a0, sp, 0x670
    jal func_001F92E0
    addiu a1, sp, 0x130
    lui v0, 0x85
    lui v1, 0x76
    addiu v0, v0, -0x5D40
    addiu v1, v1, -0x101E
    sw v0, 0x13C(sp)
    lw a1, 0xFC(s1)
    addiu v0, zero, 0x1
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    lbu v1, 0x0(v1)
    bnel v1, v0, L002D90E0
    daddu a0, s1, zero
    jal func_00164080
    daddu a0, s1, zero
    c.le.s $f0, $f25
    bc1t L002D90DC
    nop
    addiu a0, sp, 0x120
    addiu a1, sp, 0x510
    jal func_000ED2F0
    addiu a2, sp, 0x800
    jal func_001F93A0
    addiu a0, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x500
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    mov.s $f21, $f0
    sw v0, 0x12C(sp)
    jal func_00517E30
    sw v0, 0x50C(sp)
    lui v0, 0x85
    sw zero, 0x110(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x118(sp)
    sw v0, 0x11C(sp)
    lui v0, 0x3F80
    sw v0, 0x114(sp)
    lw a0, 0x68(s1)
    jal func_00212E30
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    lw a0, 0x68(s1)
    jal func_00212DD0
    addiu a1, sp, 0x500
    addiu a0, sp, 0x100
    addiu a1, sp, 0x510
    jal func_000ED2F0
    addiu a2, sp, 0x500
    lui v0, 0x4270
    addiu a0, sp, 0xF0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xF0
    jal func_0016F6F0
    mov.s $f12, $f25
    lw a0, 0x68(s1)
    jal func_002119A0
    addiu a1, sp, 0xE0
    lwc1 $f0, -0x7F04(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    lw a0, 0x68(s1)
    jal func_0020F470
    mul.s $f12, $f0, $f25
    lw a1, 0x68(s1)
    jal func_00212E20
    addiu a0, sp, 0xD0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x510
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    jal func_00212E80
    lw a0, 0x68(s1)
    lw v0, 0x4(v0)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnel v0, zero, L002D90D0
    sw zero, 0x100(s1)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x510
    jal func_000ED2F0
    addiu a2, sp, 0x800
    jal func_001F93A0
    addiu a0, sp, 0xB0
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_001ECFA0
    sw v0, 0xBC(sp)
    daddu a1, v0, zero
    jal func_00201E80
    addiu a0, sp, 0x828
    lui v0, 0x85
    addiu a0, sp, 0x4D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4EC(sp)
    lw t0, -0x4F9C(gp)
    addiu a0, sp, 0x828
    addiu a1, sp, 0x4D0
    addiu a2, sp, 0x800
    jal func_00201EA0
    addiu a3, sp, 0x510
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bnel v1, v0, L002D90C0
    sw zero, 0x100(s1)
    lwc1 $f0, 0x100(s1)
    add.s $f1, $f0, $f25
    swc1 $f1, 0x100(s1)
    lwc1 $f0, -0x680C(gp)
    c.lt.s $f0, $f1
    bc1f L002D90C0
    nop
    lwc1 $f0, -0x7E38(gp)
    mul.s $f0, $f0, $f21
    c.lt.s $f0, $f20
    bc1f L002D90C0
    nop
    lui v0, 0x85
    addiu a0, sp, 0x4C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4D0
    jal func_001F9760
    sw v0, 0x4CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4E0
    jal func_001F9760
    sw v0, 0x4BC(sp)
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0x4C0
    lwc1 $f12, -0x7EF8(gp)
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x4B0
    jal func_000ED300
    addiu a2, sp, 0x90
    addiu a0, sp, 0x70
    addiu a1, sp, 0x510
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    sw v0, 0x4BC(sp)
    sw v0, 0x4CC(sp)
L002D90C0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4EC(sp)
    sw v0, 0x4DC(sp)
L002D90D0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x50C(sp)
L002D90DC:
    daddu a0, s1, zero
L002D90E0:
    jal func_000F6AF0
    nop
    daddu a0, s0, zero
    addiu a1, sp, 0x510
    mov.s $f12, $f0
    addiu a2, sp, 0x520
    jal func_000F6370
    addiu a3, sp, 0x670
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw a0, 0x51C(sp)
    sw a0, 0x52C(sp)
    sw a0, 0x5BC(sp)
    sw a0, 0x67C(sp)
    sw a0, 0x68C(sp)
    sw v1, 0x6BC(sp)
    sw v1, 0x6DC(sp)
    sw a0, 0x71C(sp)
    sw v1, 0x6FC(sp)
    sw v1, 0x73C(sp)
    sw v1, 0x75C(sp)
    sw a0, 0x77C(sp)
    sw v1, 0x78C(sp)
    sw a0, 0x7AC(sp)
    sw v1, 0x7BC(sp)
    sw v1, 0x7EC(sp)
    sw a0, 0x7DC(sp)
    sw a0, 0x80C(sp)
    ld ra, 0x60(sp)
    lwc1 $f25, 0x14(sp)
    lq s3, 0x50(sp)
    lwc1 $f24, 0x10(sp)
    lq s2, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x830
}
#pragma schedule on
/* CPlayer3DForwardCamera_vfunc05 was func_002D7A10 (address 0x002D7A10); evidence: analysis/naming/names.csv */
