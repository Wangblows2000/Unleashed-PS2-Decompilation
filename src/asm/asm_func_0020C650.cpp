/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00164080(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_00170A40(void);
extern "C" void func_001733F0(void);
extern "C" void func_00178630(void);
extern "C" void func_00178640(void);
extern "C" void func_0017F480(void);
extern "C" void func_00183320(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183720(void);
extern "C" void func_001841A0(void);
extern "C" void func_001841B0(void);
extern "C" void func_00184270(void);
extern "C" void func_001856C0(void);
extern "C" void func_001866C0(void);
extern "C" void func_001873A0(void);
extern "C" void func_001F8830(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_0020C650(void) {
    addiu sp, sp, -0x310
    sd ra, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    daddu s1, a0, zero
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x2B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2AC(sp)
    daddu a0, s1, zero
    jal func_001699C0
    addiu a1, sp, 0x2B0
    jal func_001866C0
    daddu a0, s0, zero
    mov.s $f12, $f0
    jal func_001F94D0
    addiu a0, sp, 0x2B0
    addiu a0, sp, 0x180
    jal func_001F93C0
    addiu a1, sp, 0x2B0
    addiu a0, sp, 0x170
    addiu a1, sp, 0x2A0
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    jal func_001F94C0
    sw v0, 0x29C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    addiu a1, sp, 0x290
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a2, sp, 0x280
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s0, zero
    lwc1 $f1, 0x5C(s1)
    addiu a0, sp, 0x270
    lwc1 $f0, -0x7E14(gp)
    daddu a1, s0, zero
    mul.s $f0, $f1, $f0
    jal func_00184270
    swc1 $f0, 0x5C(s1)
    addiu a0, sp, 0x260
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x270
    jal func_001F9300
    addiu a1, sp, 0x260
    lui v1, 0x3F80
    lui v0, 0x4000
    mtc1 v1, $f1
    addiu a0, sp, 0x250
    sub.s $f1, $f1, $f0
    daddu a1, s0, zero
    mtc1 v0, $f0
    nop
    div.s $f21, $f1, $f0
    nop
    nop
    jal func_0016E610
    nop
    addiu a0, sp, 0x250
    jal func_001F9300
    addiu a1, sp, 0x270
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0020C820
    lw a0, 0x114(s0)
    lw a0, 0x114(s0)
    addiu a1, sp, 0x304
    addiu a2, sp, 0x300
    jal func_00167510
    addiu a3, zero, 0x110
    beql v0, zero, L0020C7F8
    lwc1 $f20, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x304(sp)
    lwc1 $f1, 0x300(sp)
    mul.s $f20, $f1, $f0
L0020C7F8:
    jal func_0017F480
    daddu a0, s0, zero
    mul.s $f2, $f20, $f0
    lwc1 $f1, 0x5C(s1)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f0, $f21, $f2
    b L0020C86C
    swc1 $f0, 0x5C(s1)
L0020C820:
    addiu a1, sp, 0x2FC
    addiu a2, sp, 0x2F8
    jal func_00167510
    addiu a3, zero, 0x110
    beql v0, zero, L0020C848
    lwc1 $f20, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2FC(sp)
    lwc1 $f1, 0x2F8(sp)
    mul.s $f20, $f1, $f0
L0020C848:
    jal func_0017F480
    daddu a0, s0, zero
    mul.s $f2, $f20, $f0
    lwc1 $f1, 0x5C(s1)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f21, $f2
    swc1 $f0, 0x5C(s1)
L0020C86C:
    lui v0, 0x85
    addiu a1, sp, 0x2F4
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x2F0
    sw v0, 0x25C(sp)
    sw v0, 0x26C(sp)
    sw v0, 0x27C(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x113
    beql v0, zero, L0020C8AC
    lwc1 $f21, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2F4(sp)
    lwc1 $f1, 0x2F0(sp)
    mul.s $f21, $f1, $f0
L0020C8AC:
    jal func_001866C0
    daddu a0, s0, zero
    lwc1 $f1, -0x7D24(gp)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2B0
    jal func_001F9300
    mul.s $f22, $f1, $f0
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1fl L0020C8E4
    lw a0, 0x114(s0)
    neg.s $f22, $f22
    lw a0, 0x114(s0)
L0020C8E4:
    addiu a1, sp, 0x2EC
    addiu a2, sp, 0x2E8
    jal func_00167510
    addiu a3, zero, 0x111
    beql v0, zero, L0020C90C
    lwc1 $f20, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2EC(sp)
    lwc1 $f1, 0x2E8(sp)
    mul.s $f20, $f1, $f0
L0020C90C:
    jal func_0017F480
    daddu a0, s0, zero
    mul.s $f2, $f20, $f0
    lwc1 $f1, 0x5C(s1)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f0, $f22, $f2
    c.lt.s $f21, $f0
    bc1f L0020C93C
    swc1 $f0, 0x5C(s1)
    mov.s $f0, $f21
L0020C93C:
    neg.s $f20, $f21
    c.le.s $f20, $f0
    bc1t L0020C950
    nop
    mov.s $f0, $f20
L0020C950:
    swc1 $f0, 0x5C(s1)
    jal func_001841A0
    daddu a0, s0, zero
    lwc1 $f0, 0x0(v0)
    lui a1, 0x85
    addiu a1, a1, -0x5D40
    lui v1, 0x3F80
    daddu a0, s0, zero
    swc1 $f0, 0x240(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x244(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x248(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x24C(sp)
    sw a1, 0x15C(sp)
    sw v1, 0x154(sp)
    sw zero, 0x150(sp)
    jal func_0017F480
    sw zero, 0x158(sp)
    lwc1 $f1, 0x5C(s1)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x150
    jal func_001F8B20
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x240
    jal func_001F8830
    addiu a1, sp, 0x160
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    sw v0, 0x15C(sp)
    jal func_001841B0
    addiu a2, zero, 0x1
    jal func_001866C0
    daddu a0, s0, zero
    lwc1 $f1, -0x7DA4(gp)
    addiu a0, sp, 0x280
    addiu a1, sp, 0x2B0
    jal func_001F9300
    mul.s $f24, $f1, $f0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L0020CA14
    addiu a0, sp, 0x140
    neg.s $f24, $f24
    addiu a0, sp, 0x140
L0020CA14:
    jal func_0016E680
    daddu a1, s0, zero
    lw a0, 0x114(s0)
    addiu a1, sp, 0x30C
    addiu a2, sp, 0x308
    jal func_00167510
    addiu a3, zero, 0x112
    beql v0, zero, L0020CA48
    lwc1 $f23, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x30C(sp)
    lwc1 $f1, 0x308(sp)
    mul.s $f23, $f1, $f0
L0020CA48:
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0x290
    lui v0, 0x7C
    lwc1 $f1, 0x3388(v0)
    abs.s $f2, $f0
    c.lt.s $f2, $f1
    bc1f L0020CA78
    nop
    mtc1 zero, $f22
    b L0020CAA4
    daddu a0, s0, zero
L0020CA78:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0020CA9C
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f22
    b L0020CAA0
    nop
L0020CA9C:
    mtc1 v0, $f22
L0020CAA0:
    daddu a0, s0, zero
L0020CAA4:
    jal func_0017F480
    nop
    mul.s $f0, $f23, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mul.s $f2, $f24, $f0
    lwc1 $f1, 0x5C(s1)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f22, $f2
    swc1 $f0, 0x5C(s1)
    sw v0, 0x14C(sp)
    lwc1 $f0, 0x5C(s1)
    c.lt.s $f21, $f0
    bc1fl L0020CAE8
    mov.s $f21, $f0
L0020CAE8:
    c.le.s $f20, $f21
    bc1tl L0020CAF4
    mov.s $f20, $f21
L0020CAF4:
    daddu a0, s0, zero
    jal func_001841A0
    swc1 $f20, 0x5C(s1)
    lwc1 $f0, 0x0(v0)
    lui a1, 0x85
    addiu a1, a1, -0x5D40
    lui v1, 0x3F80
    daddu a0, s0, zero
    swc1 $f0, 0x230(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x234(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x238(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x23C(sp)
    sw a1, 0x12C(sp)
    sw v1, 0x124(sp)
    sw zero, 0x120(sp)
    jal func_0017F480
    sw zero, 0x128(sp)
    lwc1 $f1, 0x5C(s1)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x120
    jal func_001F8B20
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x230
    jal func_001F8830
    addiu a1, sp, 0x130
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    sw v0, 0x12C(sp)
    jal func_001841B0
    addiu a2, zero, 0x1
    addiu a0, sp, 0x220
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0x110
    jal func_0016E610
    daddu a1, s0, zero
    addiu a0, sp, 0x110
    jal func_001F9300
    addiu a1, sp, 0x220
    lui v0, 0x85
    addiu a1, sp, 0x2E4
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x2E0
    sw v0, 0x11C(sp)
    mov.s $f21, $f0
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x114
    beql v0, zero, L0020CBE0
    lwc1 $f20, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2E4(sp)
    lwc1 $f1, 0x2E0(sp)
    mul.s $f20, $f1, $f0
L0020CBE0:
    jal func_0017F480
    daddu a0, s0, zero
    mul.s $f1, $f21, $f20
    addiu a0, sp, 0x100
    daddu a1, s0, zero
    jal func_0016E610
    mul.s $f20, $f1, $f0
    mov.s $f12, $f20
    addiu a0, sp, 0xF0
    jal func_0016F6E0
    addiu a1, sp, 0x100
    addiu a0, sp, 0x220
    jal func_001F92F0
    addiu a1, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0xFC(sp)
    jal func_0016E680
    sw v0, 0x10C(sp)
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    jal func_001866C0
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xC0
    jal func_0016F6D0
    addiu a1, sp, 0xD0
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2DC
    addiu a2, sp, 0x2D8
    jal func_00167510
    addiu a3, zero, 0x115
    beql v0, zero, L0020CC90
    lwc1 $f12, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2DC(sp)
    lwc1 $f1, 0x2D8(sp)
    mul.s $f12, $f1, $f0
L0020CC90:
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x220
    jal func_001F92E0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    jal func_00183320
    sw v0, 0xEC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_0016E610
    sw v0, 0x22C(sp)
    addiu a0, sp, 0x200
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x1F0
    jal func_00184270
    daddu a1, s0, zero
    addiu a0, sp, 0x210
    jal func_001F9300
    addiu a1, sp, 0x1F0
    lwc1 $f12, -0x7D14(gp)
    jal func_0067AFC8
    mov.s $f20, $f0
    c.le.s $f20, $f0
    bc1tl L0020CD48
    lwc1 $f12, -0x7D14(gp)
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x4F
    beqz v0, L0020CD80
    nop
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x11
    b L0020CD80
    nop
L0020CD48:
    jal func_0067AFC8
    nop
    neg.s $f0, $f0
    c.lt.s $f20, $f0
    bc1f L0020CD80
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x4F
    bnez v0, L0020CD80
    nop
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x11
L0020CD80:
    lui v0, 0x85
    addiu a0, s0, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x11
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
    jal func_00178630
    sw v0, 0x21C(sp)
    bnel v0, zero, L0020D004
    addiu a0, sp, 0x1C0
    addiu a0, sp, 0x280
    jal func_001F9300
    addiu a1, sp, 0x2A0
    mov.s $f22, $f0
    addiu a0, sp, 0x290
    jal func_001F9300
    addiu a1, sp, 0x2A0
    jal func_001F93B0
    addiu a0, sp, 0x2B0
    mov.s $f21, $f0
    addiu a0, sp, 0xA0
    jal func_0016E610
    daddu a1, s0, zero
    addiu a0, sp, 0x90
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0xA0
    jal func_001F9300
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, -0x7E40(gp)
    sw v0, 0x9C(sp)
    mov.s $f20, $f0
    jal func_0067AFC8
    sw v0, 0xAC(sp)
    c.le.s $f22, $f0
    bc1tl L0020CEF4
    sw zero, 0x60(s1)
    lui v0, 0x3E80
    mtc1 v0, $f0
    nop
    c.le.s $f21, $f0
    bc1t L0020CEF0
    nop
    addiu a0, sp, 0x80
    jal func_00184270
    daddu a1, s0, zero
    addiu a0, sp, 0x70
    jal func_0016E680
    daddu a1, s0, zero
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2D4
    addiu a2, sp, 0x2D0
    jal func_00167510
    addiu a3, zero, 0x116
    beql v0, zero, L0020CE78
    lwc1 $f1, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2D4(sp)
    lwc1 $f1, 0x2D0(sp)
    mul.s $f1, $f1, $f0
L0020CE78:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    mov.s $f21, $f0
    addiu a0, sp, 0x80
    jal func_001F9300
    addiu a1, sp, 0x70
    c.le.s $f0, $f21
    bc1f L0020CEA4
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0020CEA4:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    beqz v1, L0020CEF4
    sw v0, 0x8C(sp)
    jal func_0017F480
    daddu a0, s0, zero
    lwc1 $f2, 0x60(s1)
    lwc1 $f1, -0x7DA4(gp)
    add.s $f0, $f2, $f0
    c.le.s $f0, $f1
    bc1t L0020CEF4
    swc1 $f0, 0x60(s1)
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x1
    b L0020CEF8
    daddu a0, s1, zero
L0020CEF0:
    sw zero, 0x60(s1)
L0020CEF4:
    daddu a0, s1, zero
L0020CEF8:
    jal func_00164080
    nop
    lui v0, 0x3F00
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1t L0020D000
    nop
    lwc1 $f1, 0x290(sp)
    lui v0, 0x85
    lwc1 $f0, 0x298(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x60
    sw zero, 0x64(sp)
    swc1 $f1, 0x60(sp)
    jal func_001F93C0
    swc1 $f0, 0x68(sp)
    lwc1 $f1, 0x2A0(sp)
    lui v0, 0x85
    lwc1 $f0, 0x2A8(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    addiu a0, sp, 0x1D0
    sw v0, 0x5C(sp)
    addiu a1, sp, 0x50
    swc1 $f1, 0x50(sp)
    sw zero, 0x54(sp)
    jal func_001F93C0
    swc1 $f0, 0x58(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    jal func_001F9300
    sw v0, 0x5C(sp)
    lwc1 $f12, -0x7D10(gp)
    jal func_0067AFC8
    mov.s $f21, $f0
    abs.s $f1, $f21
    c.lt.s $f1, $f0
    bc1f L0020CFF0
    nop
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2CC
    addiu a2, sp, 0x2C8
    addiu a3, zero, 0x117
    jal func_00167510
    abs.s $f20, $f20
    beql v0, zero, L0020CFD8
    lwc1 $f0, -0x4F00(gp)
    jal func_00167660
    lw a0, 0x2CC(sp)
    lwc1 $f1, 0x2C8(sp)
    mul.s $f0, $f1, $f0
L0020CFD8:
    c.lt.s $f20, $f0
    bc1f L0020CFF0
    nop
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x1
L0020CFF0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
L0020D000:
    addiu a0, sp, 0x1C0
L0020D004:
    jal func_0016E610
    daddu a1, s0, zero
    addiu a0, sp, 0x1B0
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x1A0
    jal func_001835D0
    daddu a1, s0, zero
    daddu a1, s0, zero
    jal func_0016DE60
    addiu a0, sp, 0x190
    jal func_001733F0
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x2AC(sp)
    sw v1, 0x2BC(sp)
    ld ra, 0x40(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x310
}
#pragma schedule on

