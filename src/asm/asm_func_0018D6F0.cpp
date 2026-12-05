/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DF00(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001788D0(void);
extern "C" void func_0018E1C0(void);
extern "C" void func_0018F5B0(void);
extern "C" void func_001904B0(void);
extern "C" void func_00190600(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8E60(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_002119A0(void);
extern "C" void func_002119F0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00213240(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B2A0(void);
extern "C" void func_0067B488(void);
#pragma schedule off
extern "C" asm void func_0018D6F0(void) {
    addiu sp, sp, -0x440
    sd ra, 0x90(sp)
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    daddu s5, a1, zero
    sq s3, 0x50(sp)
    daddu s4, a0, zero
    sq s2, 0x40(sp)
    daddu s3, a2, zero
    sq s1, 0x30(sp)
    daddu s2, a3, zero
    sq s0, 0x20(sp)
    addiu a1, sp, 0x43C
    swc1 $f26, 0x18(sp)
    addiu a2, sp, 0x438
    swc1 $f25, 0x14(sp)
    addiu a3, zero, 0x5E
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0x114(a0)
    jal func_00167510
    mov.s $f24, $f12
    beql v0, zero, L0018D770
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x43C(sp)
    lwc1 $f1, 0x438(sp)
    mul.s $f1, $f1, $f0
L0018D770:
    lwc1 $f0, -0x7E84(gp)
    lw a0, 0x114(s4)
    addiu a1, sp, 0x434
    addiu a2, sp, 0x430
    addiu a3, zero, 0x5D
    jal func_00167510
    mul.s $f20, $f0, $f1
    beql v0, zero, L0018D7A4
    lwc1 $f22, -0x5124(gp)
    jal func_00167660
    lw a0, 0x434(sp)
    lwc1 $f1, 0x430(sp)
    mul.s $f22, $f1, $f0
L0018D7A4:
    jal func_0067B2A0
    mov.s $f12, $f20
    lui v0, 0x85
    addiu a0, sp, 0x400
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    mov.s $f21, $f0
    jal func_001F9760
    sw v0, 0x40C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3F0
    addiu v0, v0, -0x5D40
    daddu a1, s5, zero
    jal func_001F9760
    sw v0, 0x3FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3E0
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_001F9760
    sw v0, 0x3EC(sp)
    addiu a0, sp, 0x3D0
    jal func_0016DF10
    daddu a1, s4, zero
    jal func_001F93A0
    daddu a0, s3, zero
    mov.s $f20, $f0
    addiu a0, sp, 0x3C0
    daddu a1, s3, zero
    jal func_0016F6F0
    mov.s $f12, $f20
    mul.s $f0, $f22, $f21
    daddu a0, s4, zero
    div.s $f23, $f0, $f20
    nop
    nop
    jal func_0016E550
    nop
    lw a0, 0x114(s4)
    daddu s1, v0, zero
    addiu a1, sp, 0x42C
    addiu a2, sp, 0x428
    jal func_00167510
    addiu a3, zero, 0x5C
    beql v0, zero, L0018D86C
    lwc1 $f2, -0x5124(gp)
    jal func_00167660
    lw a0, 0x42C(sp)
    lwc1 $f1, 0x428(sp)
    mul.s $f2, $f1, $f0
L0018D86C:
    lwc1 $f0, -0x7E84(gp)
    lui v0, 0x3F00
    mtc1 v0, $f1
    daddu s0, zero, zero
    lui v0, 0x7C
    mul.s $f22, $f0, $f2
    lwc1 $f0, 0x3380(v0)
    mov.s $f21, $f24
    b L0018DF5C
    mul.s $f20, $f1, $f0
L0018D894:
    c.lt.s $f23, $f21
    bc1fl L0018D8A4
    mov.s $f26, $f21
    mov.s $f26, $f23
L0018D8A4:
    lui v0, 0x85
    addiu a0, sp, 0x400
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x300
    sw v0, 0x30C(sp)
    sub.s $f21, $f21, $f26
    lui v0, 0x3F80
    sw zero, 0x300(sp)
    sw v0, 0x304(sp)
    jal func_001F9300
    sw zero, 0x308(sp)
    jal func_0067B488
    mov.s $f12, $f0
    lui v0, 0x85
    addiu a0, sp, 0x3B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3F0
    mov.s $f25, $f0
    sw v0, 0x30C(sp)
    jal func_001F9760
    sw v0, 0x3BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3E0
    jal func_001F9760
    sw v0, 0x3AC(sp)
    daddu a0, s1, zero
    jal func_00212E30
    addiu a1, sp, 0x400
    daddu a0, s1, zero
    jal func_00212DD0
    addiu a1, sp, 0x3F0
    addiu a0, sp, 0x2F0
    jal func_0016DF10
    daddu a1, s4, zero
    daddu a0, s1, zero
    jal func_00211690
    addiu a1, sp, 0x2F0
    daddu a0, s1, zero
    jal func_002119A0
    addiu a1, sp, 0x3E0
    add.s $f12, $f22, $f25
    c.lt.s $f20, $f12
    bc1f L0018D960
    nop
    mov.s $f12, $f20
L0018D960:
    jal func_00213240
    daddu a0, s1, zero
    mov.s $f12, $f26
    jal func_0020F470
    daddu a0, s1, zero
    addiu a0, sp, 0x2E0
    jal func_00212E20
    daddu a1, s1, zero
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x3F0
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x2DC(sp)
    jal func_002119F0
    sw v0, 0x2EC(sp)
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x3E0
    jal func_000DB420
    addiu a2, sp, 0x2C0
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    jal func_001F94C0
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x38C(sp)
    addiu a0, sp, 0x370
    jal func_0016FF70
    addiu a1, sp, 0x400
    lwc1 $f25, 0x3D0(s4)
    lwc1 $f0, -0x7DE0(gp)
    c.le.s $f25, $f0
    bc1tl L0018DA0C
    mov.s $f25, $f0
L0018DA0C:
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x400
    jal func_0016F6D0
    mov.s $f12, $f25
    addiu a0, sp, 0x360
    addiu a1, sp, 0x3F0
    jal func_000ED300
    addiu a2, sp, 0x2A0
    lui v0, 0x85
    addiu a1, sp, 0x424
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x420
    sw v0, 0x2AC(sp)
    lw a0, 0x114(s4)
    jal func_00167510
    addiu a3, zero, 0x5D
    beql v0, zero, L0018DA64
    lwc1 $f0, -0x5124(gp)
    jal func_00167660
    lw a0, 0x424(sp)
    lwc1 $f1, 0x420(sp)
    mul.s $f0, $f1, $f0
L0018DA64:
    add.s $f12, $f25, $f0
    addiu a0, sp, 0x290
    jal func_0016F6D0
    addiu a1, sp, 0x370
    addiu a0, sp, 0x350
    addiu a1, sp, 0x360
    jal func_000ED300
    addiu a2, sp, 0x290
    lui v0, 0x85
    addiu a0, sp, 0x320
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(sp)
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x33C(sp)
    daddu a0, s4, zero
    addiu a1, sp, 0x320
    addiu a2, sp, 0x360
    jal func_00190600
    addiu a3, sp, 0x350
    andi v0, v0, 0xFF
    beql v0, zero, L0018DEF0
    addiu a0, s4, 0x260
    lw a1, 0x340(sp)
    jal func_001904B0
    daddu a0, s4, zero
    bnez v0, L0018DEEC
    nop
    lw a1, 0x340(sp)
    jal func_0018F5B0
    daddu a0, s4, zero
    bnel v0, zero, L0018DB3C
    lui v0, 0x85
    addiu a0, s4, 0x260
    jal func_001F94C0
    sb zero, 0x240(s4)
    lui v0, 0x85
    sw zero, 0x280(s4)
    addiu v0, v0, -0x5D40
    daddiu s0, zero, 0x1
    sw v0, 0x33C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    b L0018DF70
    sw v0, 0x3BC(sp)
L0018DB3C:
    sw zero, 0x280(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x288(sp)
    sw v0, 0x28C(sp)
    lui v0, 0x3F80
    sw v0, 0x284(sp)
    lw a0, 0x37C(s4)
    jal func_001788D0
    addiu a1, zero, 0xF
    beql v0, zero, L0018DB70
    lw a0, 0x114(s4)
    b L0018DBC4
    daddiu v1, zero, 0x1
L0018DB70:
    addiu a1, sp, 0x41C
    addiu a2, sp, 0x418
    jal func_00167510
    addiu a3, zero, 0x5C
    beql v0, zero, L0018DB98
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x41C(sp)
    lwc1 $f1, 0x418(sp)
    mul.s $f1, $f1, $f0
L0018DB98:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    mov.s $f25, $f0
    addiu a0, sp, 0x280
    jal func_001F9300
    addiu a1, sp, 0x320
    c.lt.s $f0, $f25
    bc1tl L0018DBC4
    daddu v1, zero, zero
    daddiu v1, zero, 0x1
L0018DBC4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L0018DC54
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x270
    jal func_00212E20
    daddu a1, s1, zero
    daddu a0, s4, zero
    addiu a1, sp, 0x3B0
    addiu a2, sp, 0x270
    addiu a3, sp, 0x3A0
    addiu t0, sp, 0x400
    jal func_0018E1C0
    addiu t1, sp, 0x320
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L0018DC54
    sw v0, 0x27C(sp)
    addiu a0, s4, 0x260
    jal func_001F94C0
    sb zero, 0x240(s4)
    lui v0, 0x85
    sw zero, 0x280(s4)
    addiu v0, v0, -0x5D40
    daddiu s0, zero, 0x1
    sw v0, 0x33C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    b L0018DF70
    sw v0, 0x3BC(sp)
L0018DC54:
    addiu a0, sp, 0x260
    addiu a1, sp, 0x3F0
    jal func_000ED2F0
    addiu a2, sp, 0x330
    addiu a0, sp, 0x260
    jal func_001F9300
    addiu a1, sp, 0x400
    lwc1 $f1, -0x7DA4(gp)
    c.le.s $f0, $f1
    bc1f L0018DC84
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0018DC84:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L0018DD14
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x320
    jal func_001F9300
    addiu a1, sp, 0x330
    neg.s $f25, $f0
    addiu a0, sp, 0x3F0
    jal func_001F9300
    addiu a1, sp, 0x320
    add.s $f1, $f25, $f0
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0018DD18
    lw a0, 0x340(sp)
    addiu a0, s4, 0x260
    jal func_001F94C0
    sb zero, 0x240(s4)
    lui v0, 0x85
    sw zero, 0x280(s4)
    addiu v0, v0, -0x5D40
    daddu s0, zero, zero
    sw v0, 0x33C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    b L0018DF70
    sw v0, 0x3BC(sp)
L0018DD14:
    lw a0, 0x340(sp)
L0018DD18:
    beqz a0, L0018DD3C
    daddu s6, zero, zero
    lw t9, 0x0(a0)
    lw t9, 0x28(t9)
    jalr ra, t9
    addiu a1, zero, 0x2003
    beqz v0, L0018DD3C
    nop
    daddiu s6, zero, 0x1
L0018DD3C:
    bnez s6, L0018DF30
    nop
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    sw v0, 0xDC(sp)
    lui v0, 0x3F80
    sw zero, 0xD0(sp)
    sw v0, 0xD4(sp)
    jal func_001F93C0
    sw zero, 0xD8(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xD0
    sw v0, 0xBC(sp)
    addiu a2, sp, 0xC0
    lui v0, 0x3F80
    addiu a3, sp, 0xB0
    sw v0, 0xB8(sp)
    sw zero, 0xB0(sp)
    jal func_001F8E60
    sw zero, 0xB4(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x330
    lwc1 $f0, 0xE0(sp)
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    addiu a2, s4, 0x340
    sw v0, 0xDC(sp)
    swc1 $f0, 0x330(s4)
    lwc1 $f0, 0xE4(sp)
    swc1 $f0, 0x334(s4)
    lwc1 $f0, 0xE8(sp)
    swc1 $f0, 0x338(s4)
    lwc1 $f0, 0xEC(sp)
    jal func_001F8840
    swc1 $f0, 0x33C(s4)
    daddu a0, s4, zero
    jal func_0016DF00
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x400
    sw v0, 0x25C(sp)
    addiu a2, sp, 0x320
    lui v0, 0x3F80
    addiu a3, sp, 0x250
    sw v0, 0x258(sp)
    sw zero, 0x250(sp)
    jal func_001F8E60
    sw zero, 0x254(sp)
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x310
    jal func_001FA1B0
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x210
    jal func_001FA620
    addiu a2, sp, 0x3E0
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x3E0
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x3E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    sw v0, 0x1FC(sp)
    jal func_001F9300
    sw v0, 0x20C(sp)
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0018DE84
    mov.s $f12, $f0
L0018DE84:
    addiu a0, sp, 0x1E0
    jal func_0016F6E0
    addiu a1, sp, 0x320
    addiu a0, sp, 0x3E0
    jal func_001F92F0
    addiu a1, sp, 0x1E0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x1D0
    sw v1, 0x1EC(sp)
    addiu a1, sp, 0x3F0
    sb v0, 0x240(s4)
    jal func_000DB420
    addiu a2, sp, 0x330
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x400
    sw v0, 0x1DC(sp)
    jal func_000DB420
    addiu a2, sp, 0x320
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0018DF30
    sw v0, 0x1CC(sp)
L0018DEEC:
    addiu a0, s4, 0x260
L0018DEF0:
    jal func_001F94C0
    sb zero, 0x240(s4)
    lui v0, 0x85
    sw zero, 0x280(s4)
    addiu v0, v0, -0x5D40
    daddu s0, zero, zero
    sw v0, 0x33C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    b L0018DF70
    sw v0, 0x3BC(sp)
L0018DF30:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x33C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    sw v0, 0x37C(sp)
    sw v0, 0x38C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
L0018DF5C:
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1f L0018D894
    nop
L0018DF70:
    lbu v0, 0x240(s4)
    bnel v0, zero, L0018E118
    daddu a1, s5, zero
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    sw v0, 0x1BC(sp)
    lui v0, 0x3F80
    sw zero, 0x1B0(sp)
    sw v0, 0x1B4(sp)
    jal func_001F9300
    sw zero, 0x1B8(sp)
    jal func_0067B488
    mov.s $f12, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f23, $f0
    beqz s0, L0018E0A0
    sw v0, 0x1BC(sp)
    daddu a0, s1, zero
    jal func_00212E30
    daddu a1, s2, zero
    daddu a0, s1, zero
    jal func_00212DD0
    daddu a1, s5, zero
    daddu a0, s1, zero
    jal func_00211690
    addiu a1, sp, 0x3D0
    daddu a0, s1, zero
    jal func_002119A0
    daddu a1, s3, zero
    add.s $f0, $f22, $f23
    c.lt.s $f20, $f0
    bc1fl L0018E000
    mov.s $f20, $f0
L0018E000:
    mov.s $f12, $f20
    jal func_00213240
    daddu a0, s1, zero
    mov.s $f12, $f24
    jal func_0020F470
    daddu a0, s1, zero
    addiu a0, sp, 0x1A0
    jal func_00212E20
    daddu a1, s1, zero
    addiu a0, sp, 0x190
    addiu a1, sp, 0x3F0
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    daddu a1, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x180
    sw v0, 0x19C(sp)
    jal func_002119F0
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x3E0
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x400
    sw v0, 0x17C(sp)
    daddu a2, s2, zero
    jal func_000DB420
    sw v0, 0x18C(sp)
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3D0
    jal func_0016DF00
    sw v0, 0x16C(sp)
    b L0018E114
    nop
L0018E0A0:
    lwc1 $f0, -0x7EE4(gp)
    c.le.s $f21, $f0
    bc1t L0018E114
    nop
    mov.s $f12, $f21
    jal func_0020F470
    daddu a0, s1, zero
    addiu a0, sp, 0x150
    jal func_00212E20
    daddu a1, s1, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x3F0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    daddu a1, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    sw v0, 0x14C(sp)
    jal func_002119F0
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x3E0
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
L0018E114:
    daddu a1, s5, zero
L0018E118:
    addiu a0, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0x3F0
    lui v0, 0x85
    daddu a1, s3, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x100
    sw v0, 0x11C(sp)
    jal func_000DB420
    addiu a2, sp, 0x3E0
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xF0
    sw v0, 0x10C(sp)
    jal func_000DB420
    addiu a2, sp, 0x400
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    sw v1, 0x3CC(sp)
    sw v1, 0x3EC(sp)
    sw v1, 0x3FC(sp)
    sw v1, 0x40C(sp)
    ld ra, 0x90(sp)
    lwc1 $f26, 0x18(sp)
    lq s6, 0x80(sp)
    lwc1 $f25, 0x14(sp)
    lq s5, 0x70(sp)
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
    addiu sp, sp, 0x440
}
#pragma schedule on

