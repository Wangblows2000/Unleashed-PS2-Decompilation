/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E010(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_001733F0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E80(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001873A0(void);
extern "C" void func_00189010(void);
extern "C" void func_00189030(void);
extern "C" void func_00189070(void);
extern "C" void func_001D8920(void);
extern "C" void func_001DC800(void);
extern "C" void func_001E5890(void);
extern "C" void func_001E6A40(void);
extern "C" void func_001E6A60(void);
extern "C" void func_001E7000(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9B80(void);
extern "C" void func_001FA0F0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_0043F540(void);
extern "C" void func_0043FE80(void);
extern "C" void func_0043FF10(void);
extern "C" void func_004402E0(void);
extern "C" void func_00440380(void);
extern "C" void func_004406F0(void);
#pragma schedule off
extern "C" asm void func_0043DC10(void) {
    addiu sp, sp, -0x820
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s3, v0, zero
    addiu a1, zero, 0x5
    jal func_001856C0
    daddu a0, s3, zero
    bnel v0, zero, L0043DC6C
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_001856D0
    addiu a1, zero, 0x5
    daddu a0, s3, zero
L0043DC6C:
    jal func_001E6A40
    nop
    daddu s5, v0, zero
    daddu a0, s4, zero
    lw v0, 0x0(v0)
    xori v0, v0, 0x3
    jal func_0043FE80
    sltiu s7, v0, 0x1
    beqz s7, L0043DE8C
    nop
    lbu v0, 0x269(s4)
    daddu a0, s3, zero
    addiu a1, zero, 0x25
    jal func_001856C0
    sb v0, 0x268(s4)
    sb v0, 0x269(s4)
    lbu v0, 0x268(s4)
    bnel v0, zero, L0043DD4C
    lbu v0, 0x269(s4)
    lbu v1, 0x269(s4)
    addiu v0, zero, 0x1
    bne v1, v0, L0043DD48
    nop
    sb v0, 0x26A(s4)
    addiu a1, sp, 0x814
    lw a0, 0x114(s3)
    addiu a2, sp, 0x810
    jal func_00167510
    addiu a3, zero, 0x8
    beql v0, zero, L0043DCF8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x814(sp)
    lwc1 $f1, 0x810(sp)
    mul.s $f0, $f1, $f0
L0043DCF8:
    swc1 $f0, 0x26C(s4)
    jal func_00189030
    daddu a0, s3, zero
    swc1 $f0, 0x270(s4)
    addiu a0, sp, 0x550
    jal func_00189010
    daddu a1, s3, zero
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0x540
    jal func_0016F6D0
    addiu a1, sp, 0x550
    daddu a0, s3, zero
    jal func_00189070
    addiu a1, sp, 0x540
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x54C(sp)
    sw v1, 0x55C(sp)
    sb v0, 0x26B(s4)
L0043DD48:
    lbu v0, 0x269(s4)
L0043DD4C:
    beql v0, zero, L0043DE54
    addiu a0, sp, 0x530
    jal func_00182E50
    daddu a0, s3, zero
    bnez v0, L0043DE50
    nop
    lbu v0, 0x26B(s4)
    beql v0, zero, L0043DDB4
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_0016E010
    addiu a1, zero, 0x1
    beqz v0, L0043DDB0
    nop
    lwc1 $f1, 0x26C(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L0043DDB0
    nop
    adda.s $f0, $f1
    lwc1 $f0, -0x7D08(gp)
    msub.s $f0, $f0, $f1
    swc1 $f0, 0x26C(s4)
    sb zero, 0x26B(s4)
L0043DDB0:
    daddu a0, s3, zero
L0043DDB4:
    jal func_0017F480
    nop
    lwc1 $f2, 0x26C(s4)
    addiu a1, sp, 0x80C
    lwc1 $f3, 0x270(s4)
    addiu a2, sp, 0x808
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    msub.s $f0, $f3, $f0
    swc1 $f0, 0x26C(s4)
    lw a0, 0x114(s3)
    jal func_00167510
    addiu a3, zero, 0x62
    beql v0, zero, L0043DE04
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x80C(sp)
    lwc1 $f1, 0x808(sp)
    mul.s $f0, $f1, $f0
L0043DE04:
    lwc1 $f1, 0x26C(s4)
    neg.s $f0, $f0
    c.lt.s $f1, $f0
    bc1f L0043DE8C
    nop
    lw a0, 0x114(s3)
    addiu a1, sp, 0x804
    addiu a2, sp, 0x800
    jal func_00167510
    addiu a3, zero, 0x62
    beql v0, zero, L0043DE44
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x804(sp)
    lwc1 $f1, 0x800(sp)
    mul.s $f0, $f1, $f0
L0043DE44:
    neg.s $f0, $f0
    b L0043DE8C
    swc1 $f0, 0x26C(s4)
L0043DE50:
    addiu a0, sp, 0x530
L0043DE54:
    daddu a1, s3, zero
    jal func_00189010
    sb zero, 0x26A(s4)
    lwc1 $f12, 0x270(s4)
    addiu a0, sp, 0x520
    jal func_0016F6D0
    addiu a1, sp, 0x530
    daddu a0, s3, zero
    jal func_00189070
    addiu a1, sp, 0x520
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x52C(sp)
    sw v0, 0x53C(sp)
L0043DE8C:
    lui v0, 0x85
    addiu a0, sp, 0x7F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x7E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x7D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7DC(sp)
    daddu a0, s3, zero
    addiu a1, sp, 0x7F0
    addiu a2, sp, 0x7E0
    addiu a3, sp, 0x7D0
    addiu t0, sp, 0x81C
    jal func_001E6A60
    addiu t1, sp, 0x818
    jal func_0017F480
    daddu a0, s3, zero
    lwc1 $f1, 0xCC(s4)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu a0, s3, zero
    mul.s $f20, $f1, $f0
    sw v0, 0x7DC(sp)
    sw v0, 0x7EC(sp)
    jal func_001D8920
    sw v0, 0x7FC(sp)
    daddu s2, v0, zero
    addiu a0, sp, 0x510
    jal func_0016DE60
    daddu a1, s3, zero
    addiu a0, sp, 0x500
    jal func_00183250
    daddu a1, s3, zero
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x4F0
    jal func_0016F6D0
    addiu a1, sp, 0x500
    addiu a0, sp, 0x7C0
    addiu a1, sp, 0x510
    jal func_000ED300
    addiu a2, sp, 0x4F0
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x4FC(sp)
    sw v0, 0x50C(sp)
    sw v0, 0x51C(sp)
    lw t9, 0x0(s2)
    lw t9, 0x1C(t9)
    jalr ra, t9
    mov.s $f12, $f20
    lui v0, 0x85
    addiu a0, sp, 0x7B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x7A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x790
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x79C(sp)
    lw t9, 0x0(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    srl a1, v0, 1
    daddu a0, s2, zero
    addiu a2, sp, 0x7B0
    addiu a3, sp, 0x7A0
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x790
    addiu a0, sp, 0x780
    addiu a1, sp, 0x790
    jal func_001F9310
    addiu a2, sp, 0x7A0
    addiu a0, sp, 0x740
    addiu a1, sp, 0x790
    addiu a2, sp, 0x7A0
    jal func_001F9B80
    addiu a3, sp, 0x780
    addiu a0, sp, 0x700
    jal func_001FA0F0
    addiu a1, sp, 0x740
    daddu a0, s4, zero
    jal func_00440380
    daddu a1, s2, zero
    lbu v0, 0xA0(s4)
    beql v0, zero, L0043E050
    daddu a0, s4, zero
    addiu a0, sp, 0x4B0
    jal func_001FA490
    addiu a1, sp, 0x740
    daddu a0, s4, zero
    daddu a1, s2, zero
    jal func_004406F0
    addiu a2, sp, 0x4B0
    daddu a0, s4, zero
L0043E050:
    jal func_004402E0
    daddu a1, s2, zero
    beql v0, zero, L0043E0E0
    addiu v0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x4A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x7B0
    jal func_001F9760
    sw v0, 0x4AC(sp)
    lui v0, 0x41A0
    daddu a0, s3, zero
    mtc1 v0, $f12
    jal func_001E7000
    addiu a1, sp, 0x4A0
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L0043E0D0
    sw v0, 0x4AC(sp)
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s3, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x78C(sp)
    sw v1, 0x79C(sp)
    sw v1, 0x7AC(sp)
    sw v1, 0x7BC(sp)
    b L0043EE54
    sw v1, 0x7CC(sp)
L0043E0D0:
    jal func_001D8920
    daddu a0, s3, zero
    daddu s2, v0, zero
    addiu v0, zero, 0x1
L0043E0E0:
    addiu a0, s4, 0x60
    sb v0, 0xA0(s4)
    jal func_001FA490
    addiu a1, sp, 0x740
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x78C(sp)
    sw v0, 0x79C(sp)
    sw v0, 0x7AC(sp)
    sw v0, 0x7BC(sp)
    lw t9, 0x0(s2)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s2, zero
    mov.s $f12, $f0
    jal func_001DC800
    daddu a0, s3, zero
    daddu a0, s4, zero
    addiu a1, s5, 0x80
    jal func_0043FF10
    mov.s $f12, $f20
    bnel v0, zero, L0043E15C
    mov.s $f12, $f20
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s3, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0043EE54
    sw v1, 0x7CC(sp)
L0043E15C:
    daddu a0, s4, zero
    jal func_0043FF10
    addiu a1, s5, 0x90
    bnel v0, zero, L0043E190
    daddu a0, s4, zero
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s3, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0043EE54
    sw v1, 0x7CC(sp)
L0043E190:
    jal func_0043F540
    nop
    lui a0, 0x85
    addiu v0, zero, 0x1
    addiu a0, a0, -0x5D40
    sw a0, 0x7CC(sp)
    lw v1, 0xC(s5)
    bnel v1, v0, L0043EE30
    daddu a0, s3, zero
    sw a0, 0x6FC(sp)
    jal func_001F94C0
    addiu a0, sp, 0x6F0
    daddu a0, s3, zero
    jal func_0016E880
    addiu a1, sp, 0x6F0
    lw t9, 0x0(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    srl s6, v0, 1
    addiu a0, sp, 0x6E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x6D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x6C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x6B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6BC(sp)
    jal func_001F93A0
    addiu a0, sp, 0x6F0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L0043E250
    mov.s $f1, $f0
L0043E250:
    lwc1 $f3, -0x7DE0(gp)
    c.le.s $f3, $f1
    bc1tl L0043E260
    mov.s $f3, $f1
L0043E260:
    lwc1 $f2, 0xD0(s4)
    lw t9, 0x0(s2)
    lwc1 $f1, 0xD4(s4)
    daddu a0, s2, zero
    mtc1 zero, $f0
    addiu s1, s5, 0xB0
    adda.s $f0, $f2
    lw t9, 0x28(t9)
    sub.s $f0, $f1, $f2
    addiu s0, s5, 0xB4
    jalr ra, t9
    madd.s $f20, $f3, $f0
    lw t9, 0x0(s2)
    mov.s $f12, $f0
    daddu a0, s2, zero
    daddu a1, s6, zero
    addiu a2, sp, 0x6E0
    addiu a3, sp, 0x6D0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x6C0
    addiu a0, sp, 0x490
    addiu a1, sp, 0x6D0
    jal func_001F9310
    addiu a2, sp, 0x6C0
    addiu a0, sp, 0x480
    addiu a1, sp, 0x6B0
    jal func_000DB420
    addiu a2, sp, 0x490
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x424(sp)
    sw v1, 0x48C(sp)
    addiu a0, sp, 0x430
    sw v1, 0x49C(sp)
    addiu a1, sp, 0x420
    sw v1, 0x42C(sp)
    addiu a2, sp, 0x6D0
    sw zero, 0x420(sp)
    jal func_001F8BE0
    sw zero, 0x428(sp)
    addiu a0, sp, 0x440
    jal func_001F8A30
    addiu a1, sp, 0x430
    addiu a0, sp, 0x410
    addiu a1, sp, 0x440
    jal func_001FA590
    addiu a2, sp, 0x6F0
    addiu a0, sp, 0x400
    addiu a1, sp, 0x6F0
    jal func_000DB420
    addiu a2, sp, 0x410
    lui v0, 0x85
    addiu a0, sp, 0x3F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x6F0
    sw v0, 0x40C(sp)
    sw v0, 0x41C(sp)
    jal func_001F93C0
    sw v0, 0x42C(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0x3E0
    jal func_0016F6D0
    addiu a1, sp, 0x3F0
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x6A0
    jal func_0016F6D0
    addiu a1, sp, 0x3E0
    lui v0, 0x85
    addiu a0, sp, 0x6B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x6A0
    sw v0, 0x3EC(sp)
    jal func_001F9300
    sw v0, 0x3FC(sp)
    lwc1 $f1, 0x0(s1)
    addiu a0, sp, 0x6C0
    addiu a1, sp, 0x6A0
    add.s $f0, $f1, $f0
    jal func_001F9300
    swc1 $f0, 0x0(s1)
    lwc1 $f1, 0x0(s0)
    lui v0, 0x4000
    mtc1 v0, $f2
    add.s $f0, $f1, $f0
    swc1 $f0, 0x0(s0)
    lwc1 $f1, 0x3C(s5)
    lwc1 $f0, 0x0(s0)
    div.s $f2, $f1, $f2
    nop
    neg.s $f1, $f2
    c.lt.s $f0, $f1
    bc1f L0043E3EC
    nop
    b L0043E3FC
    swc1 $f1, 0x0(s0)
L0043E3EC:
    c.le.s $f0, $f2
    bc1tl L0043E400
    lw t9, 0x0(s2)
    swc1 $f2, 0x0(s0)
L0043E3FC:
    lw t9, 0x0(s2)
L0043E400:
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    div.s $f2, $f0, $f1
    lwc1 $f0, 0x0(s1)
    neg.s $f1, $f2
    c.lt.s $f0, $f1
    bc1f L0043E438
    nop
    b L0043E448
    swc1 $f1, 0x0(s1)
L0043E438:
    c.le.s $f0, $f2
    bc1tl L0043E44C
    addiu a0, sp, 0x690
    swc1 $f2, 0x0(s1)
L0043E448:
    addiu a0, sp, 0x690
L0043E44C:
    jal func_0016DE60
    daddu a1, s3, zero
    lui v0, 0x85
    addiu a0, sp, 0x680
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x68C(sp)
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f20, $f0
    jal func_00182E50
    daddu a0, s3, zero
    bnel v0, zero, L0043E57C
    daddu a0, s3, zero
    addiu a0, sp, 0x3D0
    jal func_0016DE60
    daddu a1, s3, zero
    lui v0, 0x3F00
    addiu a0, sp, 0x3C0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x6D0
    addiu a0, sp, 0x670
    addiu a1, sp, 0x3D0
    jal func_000ED300
    addiu a2, sp, 0x3C0
    lui v0, 0x85
    addiu a0, sp, 0x3B0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x3CC(sp)
    jal func_0016DE60
    sw v0, 0x3DC(sp)
    lui v0, 0x41A0
    addiu a0, sp, 0x3A0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x6D0
    addiu a0, sp, 0x660
    addiu a1, sp, 0x3B0
    jal func_000ED2F0
    addiu a2, sp, 0x3A0
    lui v0, 0x85
    addiu a0, sp, 0x630
    addiu v0, v0, -0x5D40
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
    jal func_001F94C0
    sw v0, 0x63C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x640
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x64C(sp)
    lw t0, -0x4FA8(gp)
    daddu a0, s3, zero
    addiu a1, sp, 0x630
    addiu a2, sp, 0x670
    jal func_00182E80
    addiu a3, sp, 0x660
    beqz v0, L0043E560
    nop
    addiu a0, sp, 0x390
    addiu a1, sp, 0x690
    jal func_000DB420
    addiu a2, sp, 0x640
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x39C(sp)
L0043E560:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x64C(sp)
    sw v0, 0x63C(sp)
    sw v0, 0x66C(sp)
    sw v0, 0x67C(sp)
    daddu a0, s3, zero
L0043E57C:
    jal func_001856C0
    addiu a1, zero, 0x2D
    beql v0, zero, L0043E924
    daddu a0, s3, zero
    sw zero, 0x0(s1)
    lw t9, 0x0(s2)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lwc1 $f1, 0x0(s0)
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    daddu a1, s6, zero
    addiu a2, sp, 0x6E0
    addiu a3, sp, 0x6D0
    add.s $f12, $f1, $f0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x6C0
    addiu a0, sp, 0x380
    addiu a1, sp, 0x6D0
    jal func_001F9310
    addiu a2, sp, 0x6C0
    addiu a0, sp, 0x370
    addiu a1, sp, 0x6B0
    jal func_000DB420
    addiu a2, sp, 0x380
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    lwc1 $f12, 0x0(s1)
    jal func_0016F6D0
    addiu a1, sp, 0x6B0
    addiu a0, sp, 0x6E0
    jal func_001F92E0
    addiu a1, sp, 0x360
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_00183250
    sw v0, 0x36C(sp)
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_00182E50
    sw v0, 0x35C(sp)
    beqz v0, L0043E7E8
    nop
    addiu a0, sp, 0x340
    addiu a1, sp, 0x6E0
    jal func_000ED2F0
    addiu a2, sp, 0x690
    mov.s $f12, $f20
    addiu a0, sp, 0x330
    jal func_0016F6F0
    addiu a1, sp, 0x340
    addiu a0, sp, 0x320
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0x330
    lui v0, 0x85
    addiu a0, sp, 0x620
    addiu v0, v0, -0x5D40
    sw v0, 0x32C(sp)
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    jal func_001F94C0
    sw v0, 0x62C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x610
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x61C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x600
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x60C(sp)
    lw t9, 0x0(s2)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    daddu a1, s6, zero
    mov.s $f12, $f0
    daddu a0, s2, zero
    addiu a2, sp, 0x620
    addiu a3, sp, 0x610
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x600
    addiu a0, sp, 0x310
    jal func_0016DE60
    daddu a1, s3, zero
    addiu a0, sp, 0x5F0
    addiu a1, sp, 0x310
    jal func_000ED2F0
    addiu a2, sp, 0x620
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x610
    sw v0, 0x31C(sp)
    jal func_001F9310
    addiu a2, sp, 0x600
    addiu a0, sp, 0x5E0
    jal func_001F93C0
    addiu a1, sp, 0x300
    lui v0, 0x85
    addiu a0, sp, 0x5E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x680
    jal func_001F9300
    sw v0, 0x30C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x2F0
    jal func_0016F6D0
    addiu a1, sp, 0x5E0
    addiu a0, sp, 0x680
    jal func_001F92F0
    addiu a1, sp, 0x2F0
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_00183250
    sw v0, 0x2FC(sp)
    addiu a0, sp, 0x5E0
    jal func_001F9300
    addiu a1, sp, 0x2E0
    mov.s $f12, $f0
    addiu a0, sp, 0x2D0
    jal func_0016F6D0
    addiu a1, sp, 0x5E0
    addiu a0, sp, 0x680
    jal func_001F92E0
    addiu a1, sp, 0x2D0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x680
    sw v0, 0x2DC(sp)
    jal func_001832D0
    sw v0, 0x2EC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5EC(sp)
    sw v0, 0x5FC(sp)
    sw v0, 0x60C(sp)
    sw v0, 0x61C(sp)
    b L0043EDB0
    sw v0, 0x62C(sp)
L0043E7E8:
    beql s7, zero, L0043E890
    addiu a0, sp, 0x260
    lbu v0, 0x26A(s4)
    beqz v0, L0043E88C
    nop
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x6E0
    jal func_000ED2F0
    addiu a2, sp, 0x690
    mov.s $f12, $f20
    addiu a0, sp, 0x2B0
    jal func_0016F6F0
    addiu a1, sp, 0x2C0
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0x2B0
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    jal func_00189010
    sw v0, 0x2CC(sp)
    addiu a0, sp, 0x280
    jal func_0016FF70
    addiu a1, sp, 0x290
    lwc1 $f12, 0x26C(s4)
    addiu a0, sp, 0x270
    jal func_0016F6D0
    addiu a1, sp, 0x280
    addiu a0, sp, 0x680
    jal func_001F92E0
    addiu a1, sp, 0x270
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x27C(sp)
    sw v0, 0x28C(sp)
    b L0043E910
    sw v0, 0x29C(sp)
L0043E88C:
    addiu a0, sp, 0x260
L0043E890:
    addiu a1, sp, 0x6E0
    jal func_000ED2F0
    addiu a2, sp, 0x690
    mov.s $f12, $f20
    addiu a0, sp, 0x250
    jal func_0016F6F0
    addiu a1, sp, 0x260
    addiu a0, sp, 0x240
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0x250
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x234(sp)
    sw v1, 0x24C(sp)
    addiu a0, sp, 0x220
    sw v1, 0x25C(sp)
    daddu a1, s3, zero
    sw v1, 0x26C(sp)
    sw v1, 0x23C(sp)
    sw zero, 0x230(sp)
    jal func_00183250
    sw zero, 0x238(sp)
    addiu a0, sp, 0x230
    jal func_001F9300
    addiu a1, sp, 0x220
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f0, 0x684(sp)
    sw v0, 0x22C(sp)
    sw v0, 0x23C(sp)
L0043E910:
    daddu a0, s3, zero
    jal func_001832D0
    addiu a1, sp, 0x680
    b L0043EDB4
    daddu a0, s3, zero
L0043E924:
    jal func_001856C0
    addiu a1, zero, 0x19
    bnez v0, L0043EDB0
    nop
    lbu v0, 0xA8(s4)
    beql v0, zero, L0043EA2C
    lbu v0, 0xA9(s4)
    daddu a0, s3, zero
    jal func_001856C0
    addiu a1, zero, 0x2D
    bnez v0, L0043EA28
    nop
    lui v0, 0x85
    addiu a0, sp, 0x5D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5BC(sp)
    lw t9, 0x0(s2)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    mov.s $f12, $f0
    daddu a0, s2, zero
    daddu a1, s6, zero
    addiu a2, sp, 0x5D0
    addiu a3, sp, 0x5C0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x5B0
    addiu a0, sp, 0x210
    jal func_0016DE60
    daddu a1, s3, zero
    addiu a0, sp, 0x5A0
    addiu a1, sp, 0x210
    jal func_000ED2F0
    addiu a2, sp, 0x5D0
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x5C0
    sw v0, 0x21C(sp)
    jal func_001F9310
    addiu a2, sp, 0x5B0
    addiu a0, sp, 0x200
    jal func_001F9300
    addiu a1, sp, 0x5A0
    lui v0, 0x85
    swc1 $f0, 0x0(s1)
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    sw v0, 0x5AC(sp)
    sw v0, 0x5BC(sp)
    sw v0, 0x5CC(sp)
    sw v0, 0x5DC(sp)
L0043EA28:
    lbu v0, 0xA9(s4)
L0043EA2C:
    beql v0, zero, L0043EB38
    lw v1, 0x0(s5)
    daddu a0, s3, zero
    jal func_001856C0
    addiu a1, zero, 0x19
    bnez v0, L0043EB34
    nop
    lui v0, 0x85
    addiu a0, sp, 0x590
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x59C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x580
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x58C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x570
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x57C(sp)
    lw t9, 0x0(s2)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    mov.s $f12, $f0
    daddu a0, s2, zero
    daddu a1, s6, zero
    addiu a2, sp, 0x590
    addiu a3, sp, 0x580
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x570
    addiu a0, sp, 0x1F0
    jal func_0016DE60
    daddu a1, s3, zero
    addiu a0, sp, 0x560
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, sp, 0x590
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x580
    sw v0, 0x1FC(sp)
    jal func_001F9310
    addiu a2, sp, 0x570
    addiu a0, sp, 0x1E0
    jal func_001F9300
    addiu a1, sp, 0x560
    lui v0, 0x85
    addiu a0, sp, 0x570
    swc1 $f0, 0x0(s1)
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    jal func_001F9300
    addiu a1, sp, 0x560
    lui v0, 0x85
    swc1 $f0, 0x0(s0)
    addiu v0, v0, -0x5D40
    sw v0, 0x56C(sp)
    sw v0, 0x57C(sp)
    sw v0, 0x58C(sp)
    sw v0, 0x59C(sp)
L0043EB34:
    lw v1, 0x0(s5)
L0043EB38:
    addiu v0, zero, 0x1
    bnel v1, v0, L0043EB4C
    lw t9, 0x0(s2)
    sw zero, 0x0(s1)
    lw t9, 0x0(s2)
L0043EB4C:
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lwc1 $f1, 0x0(s0)
    lw t9, 0x0(s2)
    daddu a1, s6, zero
    daddu a0, s2, zero
    addiu a2, sp, 0x6E0
    addiu a3, sp, 0x6D0
    add.s $f12, $f1, $f0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x6C0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x6D0
    jal func_001F9310
    addiu a2, sp, 0x6C0
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x6B0
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    lwc1 $f12, 0x0(s1)
    jal func_0016F6D0
    addiu a1, sp, 0x6B0
    addiu a0, sp, 0x6E0
    jal func_001F92E0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_00183250
    sw v0, 0x1BC(sp)
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_00182E50
    sw v0, 0x1AC(sp)
    beqz v0, L0043EC5C
    nop
    addiu a0, sp, 0x190
    addiu a1, sp, 0x6E0
    jal func_000ED2F0
    addiu a2, sp, 0x690
    addiu a0, sp, 0x180
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x680
    mov.s $f12, $f20
    sw v0, 0x18C(sp)
    jal func_0016F6F0
    sw v0, 0x19C(sp)
    daddu a0, s3, zero
    jal func_001832D0
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0043ED90
    sw v0, 0x17C(sp)
L0043EC5C:
    beql s7, zero, L0043ED04
    addiu a0, sp, 0x100
    lbu v0, 0x26A(s4)
    beqz v0, L0043ED00
    nop
    addiu a0, sp, 0x160
    addiu a1, sp, 0x6E0
    jal func_000ED2F0
    addiu a2, sp, 0x690
    mov.s $f12, $f20
    addiu a0, sp, 0x150
    jal func_0016F6F0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x140
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    jal func_00189010
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x120
    jal func_0016FF70
    addiu a1, sp, 0x130
    lwc1 $f12, 0x26C(s4)
    addiu a0, sp, 0x110
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, sp, 0x680
    jal func_001F92E0
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    b L0043ED84
    sw v0, 0x13C(sp)
L0043ED00:
    addiu a0, sp, 0x100
L0043ED04:
    addiu a1, sp, 0x6E0
    jal func_000ED2F0
    addiu a2, sp, 0x690
    mov.s $f12, $f20
    addiu a0, sp, 0xF0
    jal func_0016F6F0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x680
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0xD4(sp)
    sw v1, 0xEC(sp)
    addiu a0, sp, 0xC0
    sw v1, 0xFC(sp)
    daddu a1, s3, zero
    sw v1, 0x10C(sp)
    sw v1, 0xDC(sp)
    sw zero, 0xD0(sp)
    jal func_00183250
    sw zero, 0xD8(sp)
    addiu a0, sp, 0xD0
    jal func_001F9300
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f0, 0x684(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
L0043ED84:
    daddu a0, s3, zero
    jal func_001832D0
    addiu a1, sp, 0x680
L0043ED90:
    jal func_0017F480
    daddu a0, s3, zero
    mov.s $f12, $f0
    daddu a0, s3, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, -0x5E88(gp)
    jal func_001873A0
    mul.s $f13, $f1, $f0
L0043EDB0:
    daddu a0, s3, zero
L0043EDB4:
    jal func_00182E50
    nop
    beqz v0, L0043EE04
    nop
    addiu a0, sp, 0xB0
    jal func_0016FF70
    addiu a1, sp, 0x6D0
    jal func_00189030
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0xB0
    daddu a0, s3, zero
    jal func_00189070
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
L0043EE04:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x68C(sp)
    sw v0, 0x69C(sp)
    sw v0, 0x6AC(sp)
    sw v0, 0x6BC(sp)
    sw v0, 0x6CC(sp)
    sw v0, 0x6DC(sp)
    sw v0, 0x6EC(sp)
    sw v0, 0x6FC(sp)
    daddu a0, s3, zero
L0043EE30:
    jal func_001856C0
    addiu a1, zero, 0x2D
    daddu a0, s3, zero
    sb v0, 0xA8(s4)
    jal func_001856C0
    addiu a1, zero, 0x19
    sb v0, 0xA9(s4)
    jal func_001733F0
    daddu a0, s4, zero
L0043EE54:
    ld ra, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x820
}
#pragma schedule on

