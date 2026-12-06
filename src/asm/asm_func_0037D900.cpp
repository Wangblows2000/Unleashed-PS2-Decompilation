/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00161D50(void);
extern "C" void func_0016E4F0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0023B010(void);
extern "C" void func_0023B0D0(void);
extern "C" void func_00279180(void);
extern "C" void func_002AEAF0(void);
extern "C" void func_002AEB30(void);
extern "C" void func_002AEB60(void);
extern "C" void func_0037E1E0(void);
extern "C" void func_0037E400(void);
extern "C" void func_0037E710(void);
extern "C" void func_0037E840(void);
extern "C" void func_0037EC30(void);
extern "C" void func_0037F010(void);
extern "C" void func_0037F180(void);
extern "C" void func_003803A0(void);
extern "C" void func_00380570(void);
extern "C" void func_00388EA0(void);
extern "C" void func_0039CC40(void);
extern "C" void func_00508CC0(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00680488(void);
extern "C" void func_00681890(void);
extern "C" void func_00688688(void);
extern "C" void func_00688B18(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void EnmBraveHeart_vfunc03(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, -0x5028(gp)
    lwc1 $f1, 0x524(a0)
    lwc1 $f0, 0x168(v0)
    c.lt.s $f1, $f0
    bc1f L0037D95C
    mov.s $f20, $f12
    lw a0, 0xA0C(s1)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x3190
    beql v0, zero, L0037D960
    lwc1 $f0, 0xB14(s1)
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_0037E400
    addiu a1, a1, -0x3190
L0037D95C:
    lwc1 $f0, 0xB14(s1)
L0037D960:
    daddu a0, s1, zero
    mov.s $f12, $f20
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_0037E710
    sw v0, 0xB14(s1)
    sw zero, 0xD8(sp)
    addiu a0, s1, 0xC04
    sw zero, 0xDC(sp)
    swc1 $f20, 0xD8(sp)
    lw v0, 0xB14(s1)
    addiu a1, sp, 0xD8
    jal func_00161D50
    sw v0, 0xDC(sp)
    daddu a0, s1, zero
    jal func_003803A0
    mov.s $f12, $f20
    lw v0, 0xA1C(s1)
    beql v0, zero, L0037D9C8
    lw v0, 0xA14(s1)
    daddu a0, s1, zero
    jal func_0037E840
    mov.s $f12, $f20
    lw v0, 0xA14(s1)
L0037D9C8:
    beql v0, zero, L0037DA18
    lwc1 $f3, 0x524(s1)
    lw v0, 0xA18(s1)
    beql v0, zero, L0037D9F0
    lwc1 $f0, 0xA94(s1)
    lwc1 $f1, 0xA94(s1)
    lwc1 $f0, -0x75BC(gp)
    mul.s $f0, $f1, $f0
    b L0037DA60
    swc1 $f0, 0xA84(s1)
L0037D9F0:
    lui v0, 0x4000
    mtc1 v0, $f3
    lwc1 $f1, 0xA84(s1)
    mul.s $f3, $f3, $f0
    mtc1 zero, $f0
    lwc1 $f2, -0x75BC(gp)
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    b L0037DA60
    swc1 $f0, 0xA84(s1)
L0037DA18:
    lui v0, 0x4040
    lwc1 $f2, 0xAE4(s1)
    lwc1 $f1, 0xAF8(s1)
    mtc1 v0, $f0
    sub.s $f2, $f3, $f2
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1t L0037DA44
    swc1 $f1, 0xA84(s1)
    b L0037DA60
    swc1 $f0, 0xA84(s1)
L0037DA44:
    lui v0, 0xC040
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0037DA64
    lw v0, 0xA44(s1)
    swc1 $f0, 0xA84(s1)
L0037DA60:
    lw v0, 0xA44(s1)
L0037DA64:
    bnel v0, zero, L0037DBB8
    lw v0, 0xA24(s1)
    lw v0, 0x594(s1)
    addiu a0, sp, 0x90
    jal func_0016E4F0
    addiu a1, v0, 0x20
    lw v0, 0x594(s1)
    addiu a0, sp, 0x80
    jal func_0016E4F0
    addiu a1, v0, 0x20
    lw v0, 0x594(s1)
    addiu a0, sp, 0x70
    jal func_0016E4F0
    addiu a1, v0, 0x20
    lwc1 $f0, 0x90(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xA0
    lwc1 $f1, 0x84(sp)
    sw v0, 0xBC(sp)
    swc1 $f0, 0xB0(sp)
    sw v0, 0x7C(sp)
    lwc1 $f0, 0x78(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    swc1 $f1, 0xB4(sp)
    sw v0, 0xAC(sp)
    jal func_001F94C0
    swc1 $f0, 0xB8(sp)
    lwc1 $f0, 0xB8(sp)
    lui v0, 0xBF80
    mtc1 v0, $f1
    addiu a0, sp, 0x60
    addiu a1, s1, 0xB30
    addiu a2, sp, 0xB0
    mul.s $f0, $f0, $f1
    jal func_001FA620
    swc1 $f0, 0xB8(sp)
    addiu a0, sp, 0x50
    addiu a1, sp, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v1, 0x85
    lui v0, 0x41A0
    addiu v1, v1, -0x5D40
    lwc1 $f1, 0xA0(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    mtc1 v0, $f0
    nop
    swc1 $f1, 0xA80(s1)
    lwc1 $f1, 0xA8(sp)
    swc1 $f1, 0xA88(s1)
    lwc1 $f1, 0xA84(s1)
    swc1 $f1, 0xA84(s1)
    lwc1 $f1, 0xA80(s1)
    c.le.s $f1, $f0
    bc1fl L0037DB6C
    sw zero, 0xA80(s1)
    lui v0, 0xC1A0
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0037DB70
    lwc1 $f1, 0xA88(s1)
    sw zero, 0xA80(s1)
L0037DB6C:
    lwc1 $f1, 0xA88(s1)
L0037DB70:
    lui v0, 0x41A0
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1fl L0037DBA4
    sw zero, 0xA88(s1)
    lui v0, 0xC1A0
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L0037DBA4
    nop
    sw zero, 0xA88(s1)
L0037DBA4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    lw v0, 0xA24(s1)
L0037DBB8:
    beql v0, zero, L0037DBDC
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_0023B0D0
    daddu a1, zero, zero
    jal func_0037EC30
    daddu a0, s1, zero
    b L0037DBE8
    lw v0, 0xA28(s1)
L0037DBDC:
    jal func_0023B0D0
    addiu a1, zero, 0x1
    lw v0, 0xA28(s1)
L0037DBE8:
    beql v0, zero, L0037DDB8
    lwc1 $f0, 0xB04(s1)
    jal func_00279180
    daddu a0, s1, zero
    lw a0, 0xD8(s1)
    beql a0, zero, L0037DC24
    lw v0, 0xA34(s1)
    jal func_002AEAF0
    addiu a1, s1, 0x520
    lw a0, 0xD8(s1)
    jal func_002AEB30
    addiu a1, s1, 0x530
    jal func_002AEB60
    lw a0, 0xD8(s1)
    lw v0, 0xA34(s1)
L0037DC24:
    bnel v0, zero, L0037DC3C
    lw a0, 0x594(s1)
    lw v0, 0xA24(s1)
    beql v0, zero, L0037DCE8
    lw a0, 0x594(s1)
    lw a0, 0x594(s1)
L0037DC3C:
    jal func_0039CC40
    nop
    addiu v1, zero, 0x3
    beql v0, v1, L0037DC60
    lwc1 $f12, 0xB00(s1)
    addiu v1, zero, 0x8
    bnel v0, v1, L0037DCA4
    lwc1 $f12, 0xB00(s1)
    lwc1 $f12, 0xB00(s1)
L0037DC60:
    jal func_00688688
    nop
    ld a0, -0x7F70(gp)
    jal func_00688B18
    daddu a1, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lwc1 $f2, 0xAFC(s1)
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    add.s $f0, $f2, $f0
    c.le.s $f0, $f1
    bc1t L0037DCE4
    swc1 $f0, 0xAFC(s1)
    b L0037DCE4
    swc1 $f1, 0xAFC(s1)
L0037DCA4:
    jal func_00688688
    nop
    ld a0, -0x7F68(gp)
    jal func_00688B18
    daddu a1, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lwc1 $f2, 0xAFC(s1)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    sub.s $f0, $f2, $f0
    c.lt.s $f0, $f1
    bc1f L0037DCE4
    swc1 $f0, 0xAFC(s1)
    swc1 $f1, 0xAFC(s1)
L0037DCE4:
    lw a0, 0x594(s1)
L0037DCE8:
    lwc1 $f0, 0xAFC(s1)
    lw t9, 0x0(a0)
    lw t9, 0x3C(t9)
    jalr ra, t9
    mul.s $f12, $f20, $f0
    lw v0, 0xA34(s1)
    bnel v0, zero, L0037DD18
    daddu a0, s1, zero
    lw v0, 0xA24(s1)
    beql v0, zero, L0037DD24
    daddu a0, s1, zero
    daddu a0, s1, zero
L0037DD18:
    jal func_0037E1E0
    nop
    daddu a0, s1, zero
L0037DD24:
    jal func_0037F010
    nop
    lw v0, -0x51DC(gp)
    lw s0, 0x60(v0)
    beqz s0, L0037DDB4
    nop
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x10A0(v0)
    lw a0, -0x52C4(gp)
    lwc1 $f1, 0x10A4(v1)
    lui v0, 0x76
    lwc1 $f0, 0x10A8(v0)
    swc1 $f2, 0xC8(sp)
    swc1 $f1, 0xCC(sp)
    swc1 $f0, 0xD0(sp)
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    lw t9, 0x1C(s1)
    daddu s2, v0, zero
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s1, zero
    daddu a1, s2, zero
    daddu a2, v0, zero
    jal Matrix4_Multiply
    addiu a0, s1, 0x550
    daddu a0, s0, zero
    daddu a1, zero, zero
    addiu a2, s1, 0x550
    daddu a3, zero, zero
    addiu t0, sp, 0xC8
    jal func_00508CC0
    daddu t1, zero, zero
L0037DDB4:
    lwc1 $f0, 0xB04(s1)
L0037DDB8:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0037DDF0
    lw v0, 0xA34(s1)
    sub.s $f0, $f0, $f20
    c.le.s $f0, $f1
    bc1f L0037DDEC
    swc1 $f0, 0xB04(s1)
    swc1 $f1, 0xB04(s1)
    daddu a0, s1, zero
    jal func_0037F180
    daddu a1, zero, zero
L0037DDEC:
    lw v0, 0xA34(s1)
L0037DDF0:
    bnel v0, zero, L0037DE9C
    lw t9, 0x1C(s1)
    lwc1 $f0, 0xB08(s1)
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L0037DE98
    nop
    adda.s $f1, $f0
    lwc1 $f0, -0x7F04(gp)
    msub.s $f0, $f0, $f20
    c.le.s $f0, $f1
    bc1f L0037DE98
    swc1 $f0, 0xB08(s1)
    lw v0, 0xA10(s1)
    beql v0, zero, L0037DE50
    daddu a0, s1, zero
    lui v0, 0x1
    daddu a0, s1, zero
    ori a1, v0, 0x3FAE
    jal func_00380570
    daddu a2, zero, zero
    b L0037DE5C
    nop
L0037DE50:
    addiu a1, zero, 0x3FAE
    jal func_00380570
    daddu a2, zero, zero
L0037DE5C:
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x4120
    mtc1 v1, $f0
    nop
    mul.s $f2, $f0, $f1
    mtc1 v0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f1, $f2
    swc1 $f0, 0xB08(s1)
L0037DE98:
    lw t9, 0x1C(s1)
L0037DE9C:
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_0023B010
    daddu a0, s1, zero
    addiu a0, s1, 0xDC4
    jal func_00388EA0
    addiu a1, s1, 0x520
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on
/* EnmBraveHeart_vfunc03 was func_0037D900 (address 0x0037D900); evidence: analysis/naming/names.csv */
