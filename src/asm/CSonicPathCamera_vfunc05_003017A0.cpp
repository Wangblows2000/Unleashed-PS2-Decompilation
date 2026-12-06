/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D7540(void);
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F92E0(void);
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
extern "C" void func_001F9920(void);
extern "C" void func_001F9A20(void);
extern "C" void func_001F9B80(void);
extern "C" void func_001F9C90(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA0F0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00212E80(void);
extern "C" void func_002383A0(void);
extern "C" void func_002385B0(void);
extern "C" void func_0027F460(void);
extern "C" void func_003003E0(void);
extern "C" void func_00303660(void);
extern "C" void func_00517E30(void);
extern "C" void func_005182E0(void);
extern "C" void func_0067A650(void);
extern "C" void func_0067AB60(void);
extern "C" void func_0067B358(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00688688(void);
extern "C" void func_00688B18(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void CSonicPathCamera_vfunc05(void) {
    addiu sp, sp, -0xA90
    sd ra, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    daddu s0, a0, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s3, v0, zero
    jal func_001640A0
    daddu a0, s0, zero
    mov.s $f23, $f0
    jal func_000F6AF0
    daddu a0, s0, zero
    lw v0, 0x80(s0)
    daddu a1, zero, zero
    swc1 $f0, 0x14(v0)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s2, v0, zero
    addiu a0, sp, 0xA70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xA7C(sp)
    lui v0, 0x85
    sw zero, 0xA50(sp)
    addiu v0, v0, 0x2918
    sw v0, 0xA5C(sp)
    addiu v0, sp, 0xA70
    beqz s2, L00301850
    sw v0, 0xA60(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0xA50
L00301850:
    lw a2, 0xA60(sp)
    addiu a0, sp, 0x5B0
    jal func_000DB420
    addiu a1, sp, 0xA70
    lui v0, 0x85
    addiu a0, sp, 0xA40
    addiu v0, v0, -0x5D40
    sw v0, 0x5BC(sp)
    jal func_001F94C0
    sw v0, 0xA4C(sp)
    lui v0, 0x85
    sw zero, 0xA20(sp)
    addiu v0, v0, 0x998
    sw v0, 0xA2C(sp)
    addiu v0, sp, 0xA40
    beqz s2, L003018A8
    sw v0, 0xA30(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0xA20
L003018A8:
    lw a2, 0xA30(sp)
    addiu a0, sp, 0x5A0
    jal func_000DB420
    addiu a1, sp, 0xA40
    lui v0, 0x85
    addiu a0, sp, 0xA10
    addiu v0, v0, -0x5D40
    sw v0, 0x5AC(sp)
    jal func_001F94C0
    sw v0, 0xA1C(sp)
    lui v0, 0x85
    sw zero, 0x9F0(sp)
    addiu v0, v0, 0x28F8
    sw v0, 0x9FC(sp)
    addiu v0, sp, 0xA10
    beqz s2, L00301900
    sw v0, 0xA00(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a1, sp, 0x9F0
L00301900:
    lw a2, 0xA00(sp)
    addiu a0, sp, 0x590
    jal func_000DB420
    addiu a1, sp, 0xA10
    lui v0, 0x85
    addiu a0, sp, 0x9E0
    addiu v0, v0, -0x5D40
    sw v0, 0x59C(sp)
    jal func_001F94C0
    sw v0, 0x9EC(sp)
    lui v0, 0x85
    sw zero, 0x9C0(sp)
    addiu v0, v0, 0x2908
    sw v0, 0x9CC(sp)
    addiu v0, sp, 0x9E0
    beqz s2, L00301958
    sw v0, 0x9D0(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xC4(t9)
    jalr ra, t9
    addiu a1, sp, 0x9C0
L00301958:
    lw a2, 0x9D0(sp)
    addiu a0, sp, 0x580
    jal func_000DB420
    addiu a1, sp, 0x9E0
    lui v0, 0x85
    sw zero, 0x9A0(sp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x9A0
    sw v0, 0x58C(sp)
    lui v0, 0x85
    sb zero, 0x9B0(sp)
    addiu v0, v0, 0x2A48
    sb zero, 0x9B1(sp)
    sw v0, 0x9AC(sp)
    beqz s2, L003019A8
    sb zero, 0x9B2(sp)
    lw t9, 0x1C(s2)
    lw t9, 0xCC(t9)
    jalr ra, t9
    daddu a0, s2, zero
L003019A8:
    lui v0, 0x85
    addiu a0, sp, 0x980
    addiu v0, v0, 0x1D80
    sw zero, 0x970(sp)
    sw v0, 0x97C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x98C(sp)
    beqz s2, L003019E4
    addiu a1, sp, 0x970
    lw t9, 0x1C(s2)
    lw t9, 0xD0(t9)
    jalr ra, t9
    daddu a0, s2, zero
L003019E4:
    lui v0, 0x85
    addiu a0, sp, 0x950
    addiu v0, v0, 0x2A18
    sw zero, 0x930(sp)
    sw v0, 0x93C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x95C(sp)
    beqz s2, L00301A24
    addiu s1, sp, 0x930
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xD4(t9)
    jalr ra, t9
    daddu a1, s1, zero
L00301A24:
    lui v0, 0x85
    sw zero, 0x910(sp)
    addiu v0, v0, -0x5090
    addiu a1, sp, 0x910
    sw v0, 0x91C(sp)
    beqz s2, L00301A50
    sb zero, 0x920(sp)
    lw t9, 0x1C(s2)
    lw t9, 0xB0(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00301A50:
    lbu v1, 0xE8(s0)
    addiu v0, zero, 0x1
    bne v1, v0, L00301A80
    nop
    lui a2, 0x7C
    addiu a0, sp, 0x570
    addiu a1, sp, 0xA40
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x57C(sp)
L00301A80:
    lui v0, 0x85
    addiu a0, sp, 0x900
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x90C(sp)
    jal func_001F93A0
    addiu a0, sp, 0xA40
    lwc1 $f20, -0x65F8(gp)
    mov.s $f21, $f0
    c.lt.s $f21, $f20
    bc1f L00301AD0
    lwc1 $f22, -0x65F4(gp)
    addiu a0, sp, 0x560
    addiu a1, sp, 0x900
    jal func_000DB420
    addiu a2, sp, 0x9E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00301B84
    sw v0, 0x56C(sp)
L00301AD0:
    c.lt.s $f22, $f21
    bc1fl L00301B10
    lui v0, 0x85
    addiu a0, sp, 0x550
    addiu a1, sp, 0xA40
    jal func_0016F6F0
    mov.s $f12, $f21
    addiu a0, sp, 0x540
    addiu a1, sp, 0x900
    jal func_000DB420
    addiu a2, sp, 0x550
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x54C(sp)
    b L00301B84
    sw v0, 0x55C(sp)
L00301B10:
    addiu a0, sp, 0x8F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x9E0
    jal func_001F9760
    sw v0, 0x8FC(sp)
    addiu a0, sp, 0x8E0
    addiu a1, sp, 0xA40
    jal func_0016F6F0
    mov.s $f12, $f21
    sub.s $f0, $f22, $f20
    addiu a0, sp, 0x530
    addiu a1, sp, 0x8F0
    addiu a2, sp, 0x8E0
    sub.s $f1, $f21, $f20
    div.s $f12, $f1, $f0
    nop
    nop
    jal func_001F9510
    nop
    addiu a0, sp, 0x520
    addiu a1, sp, 0x900
    jal func_000DB420
    addiu a2, sp, 0x530
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x52C(sp)
    sw v0, 0x53C(sp)
    sw v0, 0x8EC(sp)
    sw v0, 0x8FC(sp)
L00301B84:
    lbu v1, 0x6C(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L00301DF0
    lwc1 $f0, -0x4C80(gp)
    jal func_001F93A0
    addiu a0, sp, 0xA40
    lwc1 $f2, -0x66C0(gp)
    lwc1 $f1, -0x4C98(gp)
    mul.s $f20, $f2, $f0
    c.lt.s $f20, $f1
    bc1fl L00301BBC
    lwc1 $f0, -0x66BC(gp)
    mov.s $f20, $f1
    lwc1 $f0, -0x66BC(gp)
L00301BBC:
    c.lt.s $f0, $f20
    bc1f L00301BCC
    nop
    mov.s $f20, $f0
L00301BCC:
    lui v0, 0x85
    addiu a0, sp, 0x8D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA70
    jal func_001F9760
    sw v0, 0x8DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x8C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x8CC(sp)
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, 0x70(s0)
    jal func_00688688
    mul.s $f12, $f1, $f0
    jal func_0067AB60
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    swc1 $f0, 0x8C0(sp)
    sw zero, 0x8C4(sp)
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, 0x70(s0)
    jal func_00688688
    mul.s $f12, $f1, $f0
    jal func_0067A650
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    swc1 $f0, 0x8C8(sp)
    addiu a0, sp, 0xA40
    jal func_001F9300
    addiu a1, sp, 0x8C0
    lwc1 $f3, -0x66B8(gp)
    lwc1 $f2, -0x7E84(gp)
    lwc1 $f1, 0x70(s0)
    mul.s $f22, $f3, $f0
    jal func_00688688
    mul.s $f12, $f2, $f1
    jal func_0067AB60
    daddu a0, v0, zero
    daddu s2, v0, zero
    jal func_00688688
    mov.s $f12, $f22
    daddu a1, s2, zero
    jal func_00688B18
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lwc1 $f2, 0x8D0(sp)
    lwc1 $f1, -0x7E84(gp)
    add.s $f0, $f2, $f0
    swc1 $f0, 0x8D0(sp)
    lwc1 $f0, 0x70(s0)
    jal func_00688688
    mul.s $f12, $f1, $f0
    jal func_0067A650
    daddu a0, v0, zero
    mov.s $f12, $f22
    jal func_00688688
    daddu s2, v0, zero
    daddu a1, s2, zero
    jal func_00688B18
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lwc1 $f1, 0x8D8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x8D0
    sw v0, 0x8CC(sp)
    mov.s $f12, $f20
    add.s $f0, $f1, $f0
    swc1 $f0, 0x8D8(sp)
    lw a0, 0x64(s0)
    jal func_002385B0
    daddu a2, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0x8B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x8BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x8A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x8AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x890
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x89C(sp)
    lw a0, 0x64(s0)
    addiu a1, sp, 0x8B0
    addiu a2, sp, 0x8A0
    jal func_002383A0
    addiu a3, sp, 0x890
    addiu a0, sp, 0x890
    addiu a1, sp, 0xA8C
    jal func_000D7590
    addiu a2, sp, 0xA88
    lwc1 $f1, 0xA88(sp)
    lui v0, 0x3BB4
    mtc1 v0, $f2
    lui v0, 0x3F80
    cvt.s.w $f1, $f1
    mul.s $f2, $f2, $f1
    lwc1 $f1, -0x66C4(gp)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f23
    c.lt.s $f0, $f1
    bc1fl L00301D94
    mov.s $f0, $f1
L00301D94:
    mtc1 zero, $f20
    nop
    c.le.s $f20, $f0
    bc1tl L00301DA8
    mov.s $f20, $f0
L00301DA8:
    lwc1 $f0, 0x70(s0)
    jal func_000F28E0
    sub.s $f12, $f2, $f0
    lwc1 $f2, 0x70(s0)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f12, $f0, $f20
    jal func_000F28E0
    swc1 $f12, 0x70(s0)
    lui v0, 0x85
    swc1 $f0, 0x70(s0)
    addiu v0, v0, -0x5D40
    sw v0, 0x89C(sp)
    sw v0, 0x8AC(sp)
    sw v0, 0x8BC(sp)
    sw v0, 0x8DC(sp)
    lwc1 $f0, -0x4C80(gp)
L00301DF0:
    mtc1 zero, $f20
    nop
    sub.s $f0, $f21, $f0
    c.le.s $f20, $f0
    bc1tl L00301E08
    mov.s $f20, $f0
L00301E08:
    addiu a0, sp, 0x510
    addiu a1, sp, 0xA10
    jal func_000ED2F0
    addiu a2, s0, 0xA0
    lwc1 $f1, -0x6678(gp)
    lui v0, 0x3F80
    lwc1 $f2, -0x4C84(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    mtc1 v0, $f12
    madd.s $f0, $f2, $f20
    c.lt.s $f12, $f0
    bc1fl L00301E44
    mov.s $f12, $f0
L00301E44:
    addiu a0, sp, 0x500
    jal func_0016F6D0
    addiu a1, sp, 0x510
    addiu a0, sp, 0x4F0
    addiu a1, sp, 0x500
    jal func_0016F6D0
    mov.s $f12, $f23
    addiu a0, s0, 0xA0
    jal func_001F92E0
    addiu a1, sp, 0x4F0
    lui v0, 0x85
    addiu a0, s0, 0xA0
    addiu v0, v0, -0x5D40
    sw v0, 0x4FC(sp)
    sw v0, 0x50C(sp)
    jal Vec3_Normalize
    sw v0, 0x51C(sp)
    addiu a0, sp, 0xA40
    jal func_001F9300
    addiu a1, s0, 0xA0
    mov.s $f12, $f0
    addiu a0, sp, 0x4E0
    jal func_0016F6E0
    addiu a1, s0, 0xA0
    addiu a0, sp, 0x880
    addiu a1, sp, 0xA40
    jal func_000ED2F0
    addiu a2, sp, 0x4E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4EC(sp)
    lbu v0, 0xE0(s0)
    bnez v0, L00301ED8
    nop
    lwc1 $f0, 0xE4(s0)
    add.s $f0, $f0, $f23
    swc1 $f0, 0xE4(s0)
L00301ED8:
    lui v0, 0x85
    addiu a0, sp, 0x870
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA70
    jal func_001F9760
    sw v0, 0x87C(sp)
    jal func_001F93A0
    addiu a0, sp, 0xA40
    lwc1 $f2, -0x65DC(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f2, $f0
    c.lt.s $f1, $f0
    bc1fl L00301F18
    mov.s $f1, $f0
L00301F18:
    lui v1, 0x3F80
    lui v0, 0x85
    mtc1 v1, $f0
    addiu v0, v0, -0x5D40
    sub.s $f1, $f0, $f1
    sw v0, 0x4DC(sp)
    addiu a0, sp, 0x4D0
    addiu a1, s0, 0xF0
    lwc1 $f0, -0x4C70(gp)
    jal func_001F9760
    mul.s $f22, $f0, $f1
    lui v0, 0x85
    addiu a0, sp, 0x4C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA70
    jal func_001F9760
    sw v0, 0x4CC(sp)
    addiu a0, sp, 0x4D0
    jal func_003003E0
    addiu a1, sp, 0x4C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4CC(sp)
    mov.s $f21, $f0
    sw v0, 0x4DC(sp)
    lwc1 $f1, 0x110(s0)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    c.lt.s $f22, $f0
    bc1f L00302048
    mov.s $f20, $f0
    jal func_001F93A0
    addiu a0, sp, 0xA40
    lwc1 $f2, -0x4C6C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f2, $f0
    c.lt.s $f1, $f0
    bc1fl L00301FBC
    mov.s $f1, $f0
L00301FBC:
    lui v0, 0xBF80
    mtc1 v0, $f2
    nop
    c.le.s $f2, $f1
    bc1tl L00301FD4
    mov.s $f2, $f1
L00301FD4:
    lwc1 $f1, -0x65D8(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f24, $f1, $f2
    c.lt.s $f0, $f24
    bc1f L00301FF8
    nop
    mov.s $f24, $f0
L00301FF8:
    mtc1 zero, $f0
    nop
    c.lt.s $f24, $f0
    bc1fl L00302014
    sub.s $f12, $f21, $f22
    mov.s $f24, $f0
    sub.s $f12, $f21, $f22
L00302014:
    jal func_000F28E0
    nop
    lwc1 $f1, 0x110(s0)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    lwc1 $f2, 0x110(s0)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f12, $f24, $f0
    jal func_000F28E0
    swc1 $f12, 0x110(s0)
    swc1 $f0, 0x110(s0)
L00302048:
    neg.s $f0, $f22
    c.lt.s $f20, $f0
    bc1fl L00302110
    lwc1 $f0, 0x110(s0)
    jal func_001F93A0
    addiu a0, sp, 0xA40
    lwc1 $f2, -0x4C6C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f2, $f0
    c.lt.s $f1, $f0
    bc1fl L00302080
    mov.s $f1, $f0
L00302080:
    lui v0, 0xBF80
    mtc1 v0, $f2
    nop
    c.le.s $f2, $f1
    bc1tl L00302098
    mov.s $f2, $f1
L00302098:
    lwc1 $f1, -0x65D8(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f20, $f1, $f2
    c.lt.s $f0, $f20
    bc1f L003020BC
    nop
    mov.s $f20, $f0
L003020BC:
    mtc1 zero, $f0
    nop
    c.lt.s $f20, $f0
    bc1fl L003020D8
    add.s $f12, $f21, $f22
    mov.s $f20, $f0
    add.s $f12, $f21, $f22
L003020D8:
    jal func_000F28E0
    nop
    lwc1 $f1, 0x110(s0)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    lwc1 $f2, 0x110(s0)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f12, $f20, $f0
    jal func_000F28E0
    swc1 $f12, 0x110(s0)
    swc1 $f0, 0x110(s0)
    lwc1 $f0, 0x110(s0)
L00302110:
    jal func_000F28E0
    sub.s $f12, $f0, $f21
    lui a1, 0x7C
    addiu a0, sp, 0x830
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f0, -0x7ED8(gp)
    mul.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x830
    addiu a0, sp, 0x820
    addiu a1, sp, 0xA70
    jal func_000ED2F0
    addiu a2, s0, 0xF0
    addiu a0, sp, 0x810
    addiu a1, sp, 0x830
    jal func_001FA590
    addiu a2, sp, 0x820
    addiu a0, sp, 0x4B0
    addiu a1, s0, 0xF0
    jal func_000ED300
    addiu a2, sp, 0x810
    addiu a0, sp, 0x4A0
    addiu a1, sp, 0x870
    jal func_000DB420
    addiu a2, sp, 0x4B0
    lui v0, 0x85
    addiu a0, sp, 0x800
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x14C
    sw v0, 0x4AC(sp)
    sw v0, 0x4BC(sp)
    sw v0, 0x81C(sp)
    sw v0, 0x82C(sp)
    jal func_00517E30
    sw v0, 0x80C(sp)
    lbu v0, 0x9B0(sp)
    bnez v0, L00302244
    nop
    addiu a0, sp, 0x880
    jal func_001F9300
    addiu a1, sp, 0x9E0
    mov.s $f12, $f0
    addiu a0, sp, 0x7F0
    jal func_0016F6E0
    addiu a1, sp, 0x9E0
    addiu a0, sp, 0x490
    addiu a1, sp, 0x870
    jal func_000ED2F0
    addiu a2, sp, 0x800
    addiu a0, sp, 0x7E0
    jal func_001F93C0
    addiu a1, sp, 0x490
    lui v0, 0x85
    addiu a0, sp, 0x480
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x7F0
    sw v0, 0x49C(sp)
    jal func_0016F6D0
    mov.s $f12, $f23
    lwc1 $f0, -0x4C7C(gp)
    addiu a0, sp, 0x470
    addiu a1, sp, 0x480
    jal func_0016F6D0
    neg.s $f12, $f0
    addiu a0, sp, 0x800
    jal func_001F92E0
    addiu a1, sp, 0x470
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x47C(sp)
    sw v0, 0x48C(sp)
    sw v0, 0x7EC(sp)
    sw v0, 0x7FC(sp)
L00302244:
    lui v0, 0x85
    addiu a0, sp, 0x750
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x75C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x740
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x74C(sp)
    addiu a0, sp, 0x460
    addiu a1, sp, 0x740
    jal func_000DB420
    addiu a2, sp, 0x9E0
    lui v0, 0x85
    addiu a0, sp, 0x450
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x740
    sw v0, 0x46C(sp)
    jal func_001F9310
    addiu a2, s0, 0xA0
    addiu a0, sp, 0x440
    addiu a1, sp, 0x750
    jal func_000DB420
    addiu a2, sp, 0x450
    lui v0, 0x85
    addiu a0, sp, 0x750
    addiu v0, v0, -0x5D40
    sw v0, 0x44C(sp)
    jal Vec3_Normalize
    sw v0, 0x45C(sp)
    addiu a0, sp, 0x430
    addiu a1, s0, 0xA0
    jal func_001F9310
    addiu a2, sp, 0x750
    addiu a0, sp, 0x420
    addiu a1, sp, 0x740
    jal func_000DB420
    addiu a2, sp, 0x430
    lui v0, 0x85
    addiu a0, sp, 0x7A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x750
    sw v0, 0x42C(sp)
    addiu a2, s0, 0xA0
    sw v0, 0x43C(sp)
    jal func_001F9B80
    addiu a3, sp, 0x740
    addiu a0, sp, 0x3E0
    jal func_001FA0F0
    addiu a1, sp, 0x7A0
    addiu a0, sp, 0x760
    jal func_001FA490
    addiu a1, sp, 0x3E0
    lui v0, 0x85
    addiu a0, sp, 0xA40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x900
    jal func_001F9300
    sw v0, 0x74C(sp)
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f0
    bc1tl L00302348
    mov.s $f3, $f0
L00302348:
    lwc1 $f1, -0x4C88(gp)
    addiu a0, sp, 0x730
    lwc1 $f2, -0x6690(gp)
    addiu a1, sp, 0x900
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    jal func_0016F6D0
    madd.s $f12, $f3, $f2
    addiu a0, sp, 0x3D0
    addiu a1, sp, 0x730
    jal func_000ED2F0
    addiu a2, s0, 0xB0
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x668C(gp)
    mtc1 v0, $f12
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f23
    c.lt.s $f12, $f0
    bc1fl L003023A0
    mov.s $f12, $f0
L003023A0:
    addiu a0, sp, 0x3C0
    jal func_0016F6D0
    addiu a1, sp, 0x3D0
    addiu a0, s0, 0xB0
    jal func_001F92E0
    addiu a1, sp, 0x3C0
    lui v0, 0x85
    addiu a0, sp, 0x870
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0xB0
    sw v0, 0x3CC(sp)
    jal func_001F92E0
    sw v0, 0x3DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x720
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x7A0
    sw v0, 0x73C(sp)
    jal func_001FA620
    addiu a2, s0, 0x90
    addiu a0, sp, 0x710
    addiu a1, sp, 0x7A0
    jal func_001FA620
    addiu a2, sp, 0x870
    lwc1 $f22, 0x724(sp)
    addiu a0, sp, 0x3B0
    lwc1 $f20, 0x720(sp)
    addiu a1, sp, 0x710
    jal func_000ED2F0
    addiu a2, sp, 0x720
    lui v1, 0x4000
    lui v0, 0x3F80
    mtc1 v1, $f0
    nop
    div.s $f21, $f23, $f0
    lwc1 $f1, -0x7F04(gp)
    lwc1 $f0, -0x666C(gp)
    mtc1 v0, $f12
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f12, $f0
    bc1fl L0030244C
    mov.s $f12, $f0
L0030244C:
    addiu a0, sp, 0x3A0
    jal func_0016F6D0
    addiu a1, sp, 0x3B0
    addiu a0, sp, 0x720
    jal func_001F92E0
    addiu a1, sp, 0x3A0
    lui v0, 0x85
    addiu a0, sp, 0x6D0
    addiu v0, v0, -0x5D40
    swc1 $f22, 0x724(sp)
    sw v0, 0x3AC(sp)
    swc1 $f20, 0x720(sp)
    sw v0, 0x3BC(sp)
    lw v0, 0xDC(s3)
    jal func_005182E0
    addiu a1, v0, 0x100
    addiu a0, sp, 0x6C0
    jal func_001F9C90
    addiu a1, sp, 0x6D0
    addiu a0, sp, 0x750
    jal func_001F9300
    addiu a1, sp, 0x6C0
    abs.s $f8, $f0
    lui v0, 0x3F80
    lwc1 $f1, 0xE4(s0)
    lwc1 $f0, -0x6600(gp)
    mtc1 v0, $f7
    div.s $f0, $f1, $f0
    nop
    nop
    c.lt.s $f7, $f0
    bc1fl L003024D0
    mov.s $f7, $f0
L003024D0:
    lui v0, 0x3F80
    mtc1 v0, $f5
    lwc1 $f1, -0x6654(gp)
    sub.s $f2, $f5, $f7
    lwc1 $f3, -0x6650(gp)
    mula.s $f1, $f7
    sub.s $f4, $f5, $f8
    madd.s $f1, $f3, $f2
    lwc1 $f6, -0x666C(gp)
    mula.s $f1, $f8
    lwc1 $f0, -0x7F04(gp)
    madd.s $f1, $f6, $f4
    mul.s $f0, $f0, $f1
    mul.s $f0, $f0, $f23
    c.lt.s $f5, $f0
    bc1fl L00302514
    mov.s $f5, $f0
L00302514:
    lwc1 $f1, 0x720(sp)
    lwc1 $f4, 0x710(sp)
    mtc1 zero, $f3
    nop
    adda.s $f3, $f1
    sub.s $f1, $f4, $f1
    madd.s $f1, $f1, $f5
    sub.s $f2, $f4, $f1
    swc1 $f1, 0x720(sp)
    lwc1 $f0, -0x6658(gp)
    abs.s $f1, $f2
    c.lt.s $f0, $f1
    bc1fl L0030256C
    lwc1 $f4, 0x714(sp)
    c.lt.s $f3, $f2
    bc1fl L00302564
    add.s $f0, $f4, $f0
    sub.s $f0, $f4, $f0
    b L00302568
    swc1 $f0, 0x720(sp)
L00302564:
    swc1 $f0, 0x720(sp)
L00302568:
    lwc1 $f4, 0x714(sp)
L0030256C:
    lui v0, 0x85
    lwc1 $f1, 0x724(sp)
    addiu v0, v0, -0x5D40
    mtc1 zero, $f0
    nop
    sub.s $f3, $f4, $f1
    c.le.s $f3, $f0
    bc1t L003025D0
    sw v0, 0x6CC(sp)
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x6668(gp)
    mtc1 v0, $f2
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f23
    c.lt.s $f2, $f0
    bc1fl L003025B4
    mov.s $f2, $f0
L003025B4:
    lwc1 $f1, 0x724(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    b L0030260C
    swc1 $f0, 0x724(sp)
L003025D0:
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x6664(gp)
    mtc1 v0, $f2
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f23
    c.lt.s $f2, $f0
    bc1fl L003025F4
    mov.s $f2, $f0
L003025F4:
    lwc1 $f1, 0x724(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x724(sp)
L0030260C:
    lwc1 $f0, 0x724(sp)
    lwc1 $f1, -0x6660(gp)
    sub.s $f0, $f4, $f0
    c.le.s $f0, $f1
    bc1tl L00302630
    lwc1 $f0, 0x724(sp)
    sub.s $f0, $f4, $f1
    swc1 $f0, 0x724(sp)
    lwc1 $f0, 0x724(sp)
L00302630:
    lwc1 $f2, -0x665C(gp)
    sub.s $f1, $f4, $f0
    neg.s $f0, $f2
    c.lt.s $f1, $f0
    bc1fl L00302654
    addiu a0, sp, 0x390
    add.s $f0, $f4, $f2
    swc1 $f0, 0x724(sp)
    addiu a0, sp, 0x390
L00302654:
    addiu a1, sp, 0x760
    jal func_001FA620
    addiu a2, sp, 0x720
    addiu a0, sp, 0x380
    addiu a1, s0, 0x90
    jal func_000DB420
    addiu a2, sp, 0x390
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x870
    sw v0, 0x38C(sp)
    addiu a2, s0, 0x90
    jal func_000DB420
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x6B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x800
    sw v0, 0x37C(sp)
    addiu a2, sp, 0x870
    sw v0, 0x71C(sp)
    jal func_000ED2F0
    sw v0, 0x72C(sp)
    lwc1 $f1, 0x6B0(sp)
    lwc1 $f0, 0x6B8(sp)
    neg.s $f12, $f1
    jal func_000D7540
    neg.s $f13, $f0
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    lui v0, 0x3BB4
    mtc1 v0, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x70(s0)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    mov.s $f22, $f0
    jal func_001F93A0
    addiu a0, sp, 0xA40
    lwc1 $f2, -0x66B0(gp)
    mtc1 zero, $f1
    nop
    sub.s $f3, $f0, $f2
    c.lt.s $f3, $f1
    bc1fl L00302720
    lwc1 $f2, -0x66AC(gp)
    mov.s $f3, $f1
    lwc1 $f2, -0x66AC(gp)
L00302720:
    lwc1 $f1, -0x66B4(gp)
    lwc1 $f0, -0x4C94(gp)
    mul.s $f2, $f3, $f2
    add.s $f20, $f1, $f2
    c.lt.s $f20, $f0
    bc1fl L00302744
    lwc1 $f0, -0x66A8(gp)
    mov.s $f20, $f0
    lwc1 $f0, -0x66A8(gp)
L00302744:
    c.lt.s $f0, $f20
    bc1fl L00302758
    lwc1 $f1, -0x66A0(gp)
    mov.s $f20, $f0
    lwc1 $f1, -0x66A0(gp)
L00302758:
    lwc1 $f0, 0x78(s0)
    c.lt.s $f0, $f1
    bc1fl L00302794
    lwc1 $f12, 0xA40(sp)
    nop
    nop
    div.s $f1, $f0, $f1
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    sub.s $f0, $f0, $f1
    mula.s $f20, $f1
    lwc1 $f1, -0x66A4(gp)
    madd.s $f20, $f1, $f0
    lwc1 $f12, 0xA40(sp)
L00302794:
    lwc1 $f24, 0x70(s0)
    jal func_000D7540
    lwc1 $f13, 0xA48(sp)
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    lui v0, 0x3BB4
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    sub.s $f24, $f24, $f0
    jal func_000F28E0
    mov.s $f12, $f24
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L003027EC
    mov.s $f12, $f24
    jal func_000F28E0
    mov.s $f12, $f24
    b L003027F4
    neg.s $f0, $f0
L003027EC:
    jal func_000F28E0
    nop
L003027F4:
    lui v0, 0x42B4
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1f L00302890
    nop
    sub.s $f0, $f0, $f1
    addiu a0, sp, 0xA40
    div.s $f24, $f0, $f1
    nop
    nop
    jal func_001F93A0
    nop
    lwc1 $f3, -0x4C90(gp)
    lui v0, 0x3F80
    lwc1 $f2, -0x669C(gp)
    mtc1 v0, $f1
    nop
    sub.s $f0, $f0, $f3
    mul.s $f2, $f2, $f0
    c.lt.s $f1, $f2
    bc1f L00302854
    nop
    mov.s $f2, $f1
L00302854:
    mtc1 zero, $f0
    nop
    c.lt.s $f2, $f0
    bc1fl L00302870
    mul.s $f2, $f24, $f2
    mov.s $f2, $f0
    mul.s $f2, $f24, $f2
L00302870:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    sub.s $f1, $f0, $f2
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    madd.s $f20, $f20, $f1
L00302890:
    lui a1, 0x7C
    addiu a0, sp, 0x670
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    mul.s $f0, $f22, $f20
    mul.s $f1, $f21, $f0
    lwc1 $f0, -0x7ED8(gp)
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x670
    addiu a0, sp, 0x360
    addiu a1, sp, 0x670
    jal func_001FA590
    addiu a2, sp, 0x6B0
    addiu a0, sp, 0x350
    addiu a1, sp, 0x6B0
    jal func_000DB420
    addiu a2, sp, 0x360
    lbu v0, 0x994(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x35C(sp)
    bnez v0, L00302998
    sw v1, 0x36C(sp)
    lbu v0, 0x940(sp)
    bnel v0, zero, L0030299C
    lwc1 $f0, 0x874(sp)
    lwc1 $f4, 0xC0(s0)
    lwc1 $f2, 0x874(sp)
    c.le.s $f2, $f4
    bc1tl L0030295C
    lwc1 $f1, -0x7F04(gp)
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x661C(gp)
    mtc1 v0, $f3
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f3, $f0
    bc1fl L0030293C
    mov.s $f3, $f0
L0030293C:
    sub.s $f2, $f2, $f4
    lwc1 $f1, 0x6B4(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f2, $f3
    b L00302998
    swc1 $f0, 0x6B4(sp)
L0030295C:
    lui v0, 0x3F80
    lwc1 $f0, -0x4C78(gp)
    mtc1 v0, $f3
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f3, $f0
    bc1fl L0030297C
    mov.s $f3, $f0
L0030297C:
    sub.s $f2, $f2, $f4
    lwc1 $f1, 0x6B4(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f2, $f3
    swc1 $f0, 0x6B4(sp)
L00302998:
    lwc1 $f0, 0x874(sp)
L0030299C:
    addiu a0, sp, 0x660
    addiu a1, sp, 0x7A0
    addiu a2, sp, 0x6B0
    jal func_001FA620
    swc1 $f0, 0xC0(s0)
    lwc1 $f1, 0x668(sp)
    lwc1 $f0, 0x660(sp)
    lwc1 $f12, 0x664(sp)
    mula.s $f1, $f1
    madd.s $f0, $f0, $f0
    sqrt.s $f13, $f0
    nop
    nop
    jal func_0067B4B8
    nop
    lwc1 $f2, -0x7E3C(gp)
    lwc1 $f1, -0x6604(gp)
    mtc1 zero, $f3
    nop
    mul.s $f0, $f2, $f0
    sub.s $f1, $f0, $f1
    c.lt.s $f1, $f3
    bc1fl L00302A2C
    lwc1 $f0, -0x6620(gp)
    lwc1 $f0, -0x6620(gp)
    add.s $f0, $f1, $f0
    c.lt.s $f3, $f0
    bc1fl L00302A10
    mov.s $f3, $f0
L00302A10:
    lwc1 $f1, -0x6638(gp)
    lwc1 $f2, -0x6630(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    b L00302A54
    madd.s $f20, $f2, $f3
L00302A2C:
    sub.s $f0, $f1, $f0
    c.le.s $f3, $f0
    bc1tl L00302A3C
    mov.s $f3, $f0
L00302A3C:
    lwc1 $f1, -0x6638(gp)
    lwc1 $f2, -0x662C(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f20, $f2, $f3
L00302A54:
    lwc1 $f0, 0x170(s3)
    lbu v0, 0x920(sp)
    lwc1 $f1, -0x6628(gp)
    lwc1 $f2, -0x7ED4(gp)
    cvt.s.w $f0, $f0
    mul.s $f3, $f20, $f1
    mul.s $f1, $f2, $f0
    lwc1 $f0, -0x757C(gp)
    cvt.s.w $f0, $f0
    mul.s $f0, $f2, $f0
    div.s $f0, $f0, $f1
    nop
    nop
    beqz v0, L00302A98
    mul.s $f20, $f3, $f0
    lwc1 $f0, -0x65E4(gp)
    mul.s $f20, $f20, $f0
L00302A98:
    lwc1 $f13, 0xA48(sp)
    lwc1 $f22, 0x70(s0)
    jal func_000D7540
    lwc1 $f12, 0xA40(sp)
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    lui v0, 0x3BB4
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    sub.s $f22, $f22, $f0
    jal func_000F28E0
    mov.s $f12, $f22
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L00302AF4
    mov.s $f12, $f22
    jal func_000F28E0
    mov.s $f12, $f22
    b L00302AFC
    neg.s $f0, $f0
L00302AF4:
    jal func_000F28E0
    nop
L00302AFC:
    lui v0, 0x42B4
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L00302BA0
    lwc1 $f3, 0xEC(s0)
    sub.s $f0, $f0, $f1
    addiu a0, sp, 0xA40
    div.s $f22, $f0, $f1
    nop
    nop
    jal func_001F93A0
    nop
    lwc1 $f3, -0x4C8C(gp)
    lui v0, 0x3F80
    lwc1 $f2, -0x6694(gp)
    mtc1 v0, $f1
    nop
    sub.s $f0, $f0, $f3
    mul.s $f2, $f2, $f0
    c.lt.s $f1, $f2
    bc1f L00302B5C
    nop
    mov.s $f2, $f1
L00302B5C:
    mtc1 zero, $f0
    nop
    c.lt.s $f2, $f0
    bc1fl L00302B78
    mul.s $f1, $f22, $f2
    mov.s $f2, $f0
    mul.s $f1, $f22, $f2
L00302B78:
    lui v0, 0x3F80
    lwc1 $f3, -0x6698(gp)
    mtc1 v0, $f2
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    sub.s $f0, $f3, $f2
    madd.s $f0, $f0, $f1
    mul.s $f20, $f20, $f0
    lwc1 $f3, 0xEC(s0)
L00302BA0:
    lwc1 $f0, -0x65F0(gp)
    lwc1 $f2, -0x65EC(gp)
    sub.s $f1, $f20, $f3
    mul.s $f1, $f1, $f0
    c.lt.s $f2, $f1
    bc1fl L00302BC4
    neg.s $f0, $f2
    mov.s $f1, $f2
    neg.s $f0, $f2
L00302BC4:
    c.lt.s $f1, $f0
    bc1f L00302BD4
    nop
    mov.s $f1, $f0
L00302BD4:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    lwc1 $f0, -0x6634(gp)
    madd.s $f20, $f1, $f23
    c.lt.s $f20, $f0
    bc1fl L00302BFC
    lwc1 $f0, -0x65E8(gp)
    mov.s $f20, $f0
    lwc1 $f0, -0x65E8(gp)
L00302BFC:
    c.lt.s $f0, $f20
    bc1fl L00302C10
    addiu a0, sp, 0x650
    mov.s $f20, $f0
    addiu a0, sp, 0x650
L00302C10:
    addiu a1, sp, 0x660
    jal func_001F93C0
    swc1 $f20, 0xEC(s0)
    sw zero, 0x654(sp)
    jal func_0067B358
    lwc1 $f12, 0xC8(s0)
    mov.s $f22, $f0
    jal func_001F93A0
    addiu a0, sp, 0x650
    mul.s $f0, $f0, $f22
    addiu a0, sp, 0x650
    jal Vec3_Normalize
    swc1 $f0, 0x654(sp)
    addiu a0, sp, 0x650
    jal func_001F94D0
    mov.s $f12, $f20
    lwc1 $f22, 0x664(sp)
    addiu a0, sp, 0x340
    addiu a1, sp, 0x650
    jal func_000ED2F0
    addiu a2, sp, 0x660
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x664C(gp)
    mtc1 v0, $f12
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f12, $f0
    bc1fl L00302C88
    mov.s $f12, $f0
L00302C88:
    addiu a0, sp, 0x330
    jal func_0016F6D0
    addiu a1, sp, 0x340
    addiu a0, sp, 0x660
    jal func_001F92E0
    addiu a1, sp, 0x330
    lwc1 $f4, 0x654(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mtc1 zero, $f0
    sw v0, 0x33C(sp)
    sub.s $f3, $f4, $f22
    sw v0, 0x34C(sp)
    c.le.s $f3, $f0
    bc1t L00302D08
    swc1 $f22, 0x664(sp)
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x6648(gp)
    mtc1 v0, $f2
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f2, $f0
    bc1fl L00302CEC
    mov.s $f2, $f0
L00302CEC:
    lwc1 $f1, 0x664(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    b L00302D44
    swc1 $f0, 0x664(sp)
L00302D08:
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x6644(gp)
    mtc1 v0, $f2
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f2, $f0
    bc1fl L00302D2C
    mov.s $f2, $f0
L00302D2C:
    lwc1 $f1, 0x664(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x664(sp)
L00302D44:
    lwc1 $f0, 0x664(sp)
    lwc1 $f1, -0x6640(gp)
    sub.s $f0, $f4, $f0
    c.le.s $f0, $f1
    bc1tl L00302D68
    lwc1 $f0, 0x664(sp)
    sub.s $f0, $f4, $f1
    swc1 $f0, 0x664(sp)
    lwc1 $f0, 0x664(sp)
L00302D68:
    lwc1 $f2, -0x663C(gp)
    sub.s $f1, $f4, $f0
    neg.s $f0, $f2
    c.lt.s $f1, $f0
    bc1fl L00302D8C
    lbu v0, 0x9B0(sp)
    add.s $f0, $f4, $f2
    swc1 $f0, 0x664(sp)
    lbu v0, 0x9B0(sp)
L00302D8C:
    beql v0, zero, L00302EB4
    lwc1 $f1, -0x7F04(gp)
    lwc1 $f13, 0x668(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x660(sp)
    lbu v0, 0x9B2(sp)
    beqz v0, L00302DBC
    mov.s $f22, $f0
    lui v0, 0x3F80
    mtc1 v0, $f3
    b L00302DC8
    lui v0, 0x4334
L00302DBC:
    lui v0, 0xBF80
    mtc1 v0, $f3
    lui v0, 0x4334
L00302DC8:
    addiu a0, sp, 0xA84
    mtc1 v0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    lwc1 $f2, -0x4C74(gp)
    lwc1 $f0, -0x7E84(gp)
    mov.s $f12, $f22
    madd.s $f1, $f2, $f3
    mul.s $f0, $f0, $f1
    jal func_001F9A20
    swc1 $f0, 0xA84(sp)
    jal func_001F93A0
    addiu a0, sp, 0x880
    lwc1 $f3, -0x6618(gp)
    addiu a0, s0, 0xC4
    lwc1 $f4, -0x6614(gp)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f3
    lwc1 $f1, -0x7E84(gp)
    madd.s $f0, $f4, $f0
    lwc1 $f13, 0xA84(sp)
    mul.s $f16, $f1, $f0
    lwc1 $f0, -0x6608(gp)
    lwc1 $f14, -0x7E64(gp)
    mov.s $f12, $f22
    mul.s $f15, $f1, $f0
    jal func_001F9920
    mov.s $f17, $f23
    lui v0, 0x85
    sw zero, 0x2D0(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x2D8(sp)
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0x2E0
    lui v0, 0x3F80
    addiu a1, sp, 0x2D0
    sw v0, 0x2D4(sp)
    lwc1 $f0, 0xC4(s0)
    jal func_001F8B20
    mul.s $f12, $f0, $f23
    addiu a0, sp, 0x2F0
    jal func_001FA1B0
    addiu a1, sp, 0x2E0
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x2F0
    jal func_001FA620
    addiu a2, sp, 0x660
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x660
    jal func_000DB420
    addiu a2, sp, 0x2C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    b L00302F64
    sw v0, 0x2DC(sp)
L00302EB4:
    lui v0, 0x3F80
    lwc1 $f0, -0x6610(gp)
    mtc1 v0, $f2
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f23
    c.lt.s $f2, $f0
    bc1f L00302EDC
    lwc1 $f3, 0xC4(s0)
    b L00302EE4
    lwc1 $f1, 0xC4(s0)
L00302EDC:
    mov.s $f2, $f0
    lwc1 $f1, 0xC4(s0)
L00302EE4:
    lui v1, 0x85
    mtc1 zero, $f0
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    addiu a0, sp, 0x260
    adda.s $f0, $f1
    addiu a1, sp, 0x250
    msub.s $f0, $f3, $f2
    swc1 $f0, 0xC4(s0)
    sw v1, 0x25C(sp)
    sw v0, 0x254(sp)
    sw zero, 0x250(sp)
    sw zero, 0x258(sp)
    lwc1 $f0, 0xC4(s0)
    jal func_001F8B20
    mul.s $f12, $f0, $f23
    addiu a0, sp, 0x270
    jal func_001FA1B0
    addiu a1, sp, 0x260
    addiu a0, sp, 0x240
    addiu a1, sp, 0x270
    jal func_001FA620
    addiu a2, sp, 0x660
    addiu a0, sp, 0x230
    addiu a1, sp, 0x660
    jal func_000DB420
    addiu a2, sp, 0x240
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    sw v0, 0x24C(sp)
    sw v0, 0x25C(sp)
L00302F64:
    addiu a0, sp, 0x220
    addiu a1, sp, 0x760
    jal func_001FA620
    addiu a2, sp, 0x660
    addiu a0, sp, 0x210
    addiu a1, sp, 0x6B0
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x640
    addiu v0, v0, -0x5D40
    sw v0, 0x21C(sp)
    sw v0, 0x22C(sp)
    sw v0, 0x65C(sp)
    jal func_001F94C0
    sw v0, 0x64C(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x870
    jal func_000ED300
    addiu a2, sp, 0x6B0
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x800
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x1E4(sp)
    lwc1 $f12, -0x6624(gp)
    sw v1, 0x1FC(sp)
    addiu a0, sp, 0x1D0
    sw v1, 0x20C(sp)
    addiu a1, sp, 0x1E0
    sw v1, 0x1EC(sp)
    addiu a2, s0, 0xA0
    sw zero, 0x1E0(sp)
    jal func_001F9510
    sw zero, 0x1E8(sp)
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x640
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x640
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    jal Vec3_Normalize
    sw v0, 0x1EC(sp)
    lbu v0, 0x920(sp)
    beql v0, zero, L00303064
    lwc1 $f2, 0x6B8(sp)
    lwc1 $f2, 0x6B8(sp)
    lwc1 $f1, 0x6B0(sp)
    lwc1 $f0, -0x65E0(gp)
    mula.s $f2, $f2
    madd.s $f1, $f1, $f1
    div.s $f0, $f0, $f20
    nop
    sqrt.s $f1, $f1
    nop
    nop
    b L00303080
    mul.s $f12, $f0, $f1
L00303064:
    lwc1 $f1, 0x6B0(sp)
    lwc1 $f0, -0x6670(gp)
    mula.s $f2, $f2
    madd.s $f1, $f1, $f1
    div.s $f0, $f0, $f20
    sqrt.s $f1, $f1
    mul.s $f12, $f0, $f1
L00303080:
    addiu a0, sp, 0x1B0
    jal func_0016F6E0
    addiu a1, s0, 0xA0
    addiu a0, sp, 0x870
    jal func_001F92E0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x6B0
    jal func_001F93C0
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x630
    jal func_0016FF70
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x620
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x158
    sw v0, 0x1AC(sp)
    jal func_00517E30
    sw v0, 0x62C(sp)
    addiu a0, sp, 0x610
    addiu a1, sp, 0x620
    jal func_001F9310
    addiu a2, sp, 0x6B0
    jal Vec3_Normalize
    addiu a0, sp, 0x610
    lbu v0, 0x960(sp)
    beql v0, zero, L00303128
    addiu a0, s1, 0x20
    addiu a0, sp, 0x190
    jal func_001F93C0
    addiu a1, sp, 0xA40
    addiu a0, sp, 0x190
    jal func_001F9300
    addiu a1, sp, 0x610
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    b L00303134
    sw v0, 0x19C(sp)
L00303128:
    jal func_001F9300
    addiu a1, sp, 0x610
    mov.s $f20, $f0
L00303134:
    addiu a0, sp, 0xA40
    jal func_001F9300
    addiu a1, sp, 0x630
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f0
    bc1tl L00303154
    mov.s $f2, $f0
L00303154:
    lwc1 $f0, -0x6684(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f2, $f0
    c.lt.s $f1, $f0
    bc1fl L00303174
    mov.s $f1, $f0
L00303174:
    lwc1 $f0, -0x6688(gp)
    lbu v0, 0x9B0(sp)
    mul.s $f0, $f20, $f0
    beqz v0, L00303190
    mul.s $f12, $f0, $f1
    lwc1 $f0, -0x660C(gp)
    mul.s $f12, $f12, $f0
L00303190:
    addiu a0, sp, 0x600
    jal func_0016F6D0
    addiu a1, sp, 0x610
    jal func_001F93B0
    addiu a0, s0, 0xD0
    mov.s $f20, $f0
    jal func_001F93B0
    addiu a0, sp, 0x600
    c.lt.s $f0, $f20
    bc1fl L0030321C
    addiu a0, sp, 0x160
    addiu a0, sp, 0x180
    addiu a1, sp, 0x600
    jal func_000ED2F0
    addiu a2, s0, 0xD0
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x667C(gp)
    mtc1 v0, $f12
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f12, $f0
    bc1fl L003031F0
    mov.s $f12, $f0
L003031F0:
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, sp, 0x180
    addiu a0, s0, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    b L00303274
    sw v0, 0x18C(sp)
L0030321C:
    addiu a1, sp, 0x600
    jal func_000ED2F0
    addiu a2, s0, 0xD0
    lwc1 $f1, -0x7F04(gp)
    lui v0, 0x3F80
    lwc1 $f0, -0x6680(gp)
    mtc1 v0, $f12
    mul.s $f0, $f1, $f0
    mul.s $f0, $f0, $f21
    c.lt.s $f12, $f0
    bc1fl L0030324C
    mov.s $f12, $f0
L0030324C:
    addiu a0, sp, 0x150
    jal func_0016F6D0
    addiu a1, sp, 0x160
    addiu a0, s0, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
L00303274:
    addiu a0, sp, 0x870
    jal func_001F92E0
    addiu a1, s0, 0xD0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x60C(sp)
    sw v0, 0x61C(sp)
    sw v0, 0x62C(sp)
    jal func_00164080
    sw v0, 0x63C(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L00303488
    lbu v1, 0x74(s0)
    lui v0, 0x85
    addiu a0, sp, 0x5F0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x14C
    jal func_00517E30
    sw v0, 0x5FC(sp)
    lw a0, 0x88(s0)
    jal func_00212E30
    addiu a1, s0, 0xA0
    lw a0, 0x88(s0)
    jal func_00212DD0
    addiu a1, sp, 0x5F0
    addiu a0, sp, 0x140
    addiu a1, sp, 0x800
    jal func_000ED2F0
    addiu a2, sp, 0x5F0
    lui v0, 0x4270
    addiu a0, sp, 0x130
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x140
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal func_0016F6F0
    mov.s $f12, $f23
    lw a0, 0x88(s0)
    jal func_002119A0
    addiu a1, sp, 0x120
    lwc1 $f0, -0x7F04(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    lw a0, 0x88(s0)
    jal func_0020F470
    mul.s $f12, $f0, $f23
    jal func_00212E80
    lw a0, 0x88(s0)
    lw v0, 0x4(v0)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    beql v0, zero, L00303370
    addiu v0, zero, 0x1
    b L00303374
    sb zero, 0x74(s0)
L00303370:
    sb v0, 0x74(s0)
L00303374:
    lw a1, 0x88(s0)
    jal func_00212E20
    addiu a0, sp, 0x110
    addiu a0, sp, 0x100
    addiu a1, sp, 0x800
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
    lbu v1, 0x74(s0)
    bne v1, v0, L00303478
    nop
    jal func_00212E80
    lw a0, 0x88(s0)
    lw s1, 0x4(v0)
    daddu s2, v0, zero
    blez s1, L00303478
    daddu s4, zero, zero
    b L00303470
    slt v0, s4, s1
L003033D0:
    lw v0, 0x0(s2)
    addu v1, v1, s4
    sll v1, v1, 4
    addu a1, v0, v1
    lwc1 $f1, 0x0(a1)
    lw v0, 0x28(a1)
    lwc1 $f0, 0x4(a1)
    lw a0, 0x20(a1)
    lwc1 $f2, 0x8(a1)
    lw v1, 0x24(a1)
    swc1 $f1, 0x5C0(sp)
    sw v0, 0x5E8(sp)
    swc1 $f0, 0x5C4(sp)
    lw v0, 0x2C(a1)
    lwc1 $f1, 0xC(a1)
    sw a0, 0x5E0(sp)
    lwc1 $f0, 0x10(a1)
    sw v1, 0x5E4(sp)
    swc1 $f2, 0x5C8(sp)
    sw v0, 0x5EC(sp)
    swc1 $f1, 0x5CC(sp)
    swc1 $f0, 0x5D0(sp)
    lwc1 $f2, 0x14(a1)
    lwc1 $f1, 0x18(a1)
    lwc1 $f0, 0x1C(a1)
    swc1 $f2, 0x5D4(sp)
    swc1 $f1, 0x5D8(sp)
    swc1 $f0, 0x5DC(sp)
    lwc1 $f13, 0x5D8(sp)
    jal func_000D7540
    lwc1 $f12, 0x5D0(sp)
    mtc1 v0, $f0
    addiu s4, s4, 0x1
    cvt.s.w $f1, $f0
    lui v0, 0x3BB4
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x7C(s0)
    slt v0, s4, s1
L00303470:
    bnel v0, zero, L003033D0
    sll v1, s4, 1
L00303478:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5FC(sp)
    lbu v1, 0x74(s0)
L00303488:
    addiu v0, zero, 0x1
    bnel v1, v0, L0030349C
    lwc1 $f0, 0x78(s0)
    b L003034A4
    sw zero, 0x78(s0)
L0030349C:
    add.s $f0, $f0, $f23
    swc1 $f0, 0x78(s0)
L003034A4:
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x800
    jal func_001F9760
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x640
    jal func_001F9760
    sw v0, 0xEC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x870
    jal func_001F9760
    sw v0, 0xDC(sp)
    jal func_000F6AF0
    daddu a0, s0, zero
    mov.s $f12, $f0
    daddu a0, s3, zero
    addiu a1, sp, 0xF0
    addiu a2, sp, 0xE0
    jal func_0027F460
    addiu a3, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x800
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_001F9760
    sw v0, 0xCC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x640
    jal func_001F9760
    sw v0, 0xBC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x870
    jal func_001F9760
    sw v0, 0xAC(sp)
    jal func_000F6AF0
    daddu a0, s0, zero
    daddu a0, s3, zero
    addiu a1, sp, 0xC0
    mov.s $f12, $f0
    addiu a2, sp, 0xB0
    jal func_00303660
    addiu a3, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0xF0
    sw v0, 0xAC(sp)
    addiu a2, sp, 0x800
    sw v0, 0xBC(sp)
    jal func_000DB420
    sw v0, 0xCC(sp)
    lui v0, 0x85
    addiu a1, s0, 0x100
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0x9C(sp)
    jal func_000DB420
    addiu a2, sp, 0x870
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw a0, 0x8C(sp)
    sw a0, 0x64C(sp)
    sw a0, 0x66C(sp)
    sw a0, 0x6BC(sp)
    sw a0, 0x75C(sp)
    sw a0, 0x80C(sp)
    sw a0, 0x87C(sp)
    sw a0, 0x88C(sp)
    sw a0, 0x90C(sp)
    sw v1, 0x91C(sp)
    sw a0, 0x95C(sp)
    sw v1, 0x93C(sp)
    sw a0, 0x98C(sp)
    sw v1, 0x97C(sp)
    sw v1, 0x9AC(sp)
    sw v1, 0x9CC(sp)
    sw a0, 0x9EC(sp)
    sw v1, 0x9FC(sp)
    sw a0, 0xA1C(sp)
    sw v1, 0xA2C(sp)
    sw v1, 0xA5C(sp)
    sw a0, 0xA4C(sp)
    sw a0, 0xA7C(sp)
    ld ra, 0x70(sp)
    lwc1 $f24, 0x10(sp)
    lq s4, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0xA90
}
#pragma schedule on
/* CSonicPathCamera_vfunc05 was func_003017A0 (address 0x003017A0); evidence: analysis/naming/names.csv */
