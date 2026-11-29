/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00178640(void);
extern "C" void func_001788D0(void);
extern "C" void func_00183660(void);
extern "C" void func_00193130(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_00186060(void) {
    addiu sp, sp, -0x150
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, t0, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f22, 0x8(sp)
    daddu a0, s2, zero
    swc1 $f21, 0x4(sp)
    jal func_001F9300
    swc1 $f20, 0x0(sp)
    lw a0, 0x37C(s4)
    mov.s $f20, $f0
    jal func_001788D0
    addiu a1, zero, 0x36
    beql v0, zero, L001860CC
    lbu v0, 0x284(s4)
    b L00186428
    daddu v0, zero, zero
    lbu v0, 0x284(s4)
L001860CC:
    beqz v0, L0018626C
    daddu s0, zero, zero
    lw a0, 0x114(s4)
    addiu a1, sp, 0x14C
    addiu a2, sp, 0x148
    jal func_00167510
    addiu a3, zero, 0x19
    beql v0, zero, L00186154
    lbu v0, -0x5120(gp)
    jal func_00193130
    lw a0, 0x14C(sp)
    bltzl v0, L00186110
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00186128
    cvt.s.w $f2, $f0
    srl v1, v0, 1
L00186110:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L00186128:
    lwc1 $f1, 0x148(sp)
    mtc1 zero, $f0
    nop
    mul.s $f1, $f1, $f2
    c.eq.s $f1, $f0
    bc1f L00186154
    addiu v0, zero, 0x1
    daddu v0, zero, zero
    b L00186158
    andi v0, v0, 0xFF
    lbu v0, -0x5120(gp)
L00186154:
    andi v0, v0, 0xFF
L00186158:
    beqz v0, L001863D8
    nop
    bnel s5, zero, L0018625C
    addiu a0, s4, 0x120
    addiu a0, sp, 0xE0
    jal func_0016E680
    daddu a1, s4, zero
    addiu a0, sp, 0x110
    jal func_001F93C0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    jal func_001F93C0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0x100
    jal func_001F9300
    addiu a1, sp, 0x110
    lw a0, 0x114(s4)
    abs.s $f21, $f0
    addiu a1, sp, 0x144
    addiu a2, sp, 0x140
    jal func_00167510
    addiu a3, zero, 0x16
    beql v0, zero, L001861DC
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x144(sp)
    lwc1 $f1, 0x140(sp)
    b L001861DC
    mul.s $f1, $f1, $f0
    lwc1 $f1, -0x5124(gp)
L001861DC:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    c.le.s $f21, $f0
    bc1t L00186244
    nop
    lw a0, 0x114(s4)
    addiu a1, sp, 0x13C
    addiu a2, sp, 0x138
    jal func_00167510
    addiu a3, zero, 0x13
    beql v0, zero, L00186228
    lwc1 $f0, -0x5124(gp)
    jal func_00167660
    lw a0, 0x13C(sp)
    lwc1 $f1, 0x138(sp)
    b L00186228
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x5124(gp)
L00186228:
    c.lt.s $f20, $f0
    bc1f L00186244
    nop
    addiu a0, s4, 0x120
    jal func_00178640
    addiu a1, zero, 0x2
    daddiu s0, zero, 0x1
L00186244:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    b L001863D8
    sw v0, 0x11C(sp)
    addiu a0, s4, 0x120
L0018625C:
    jal func_00178640
    addiu a1, zero, 0x2
    b L001863D8
    daddiu s0, zero, 0x1
L0018626C:
    bnez s1, L001863D8
    nop
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xFC(sp)
    daddu a0, s4, zero
    jal func_0016E880
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xD0
    jal func_0016FF70
    daddu a1, s2, zero
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xD0
    jal func_001F9300
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu a1, zero, 0x40
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    lw a0, 0x37C(s4)
    jal func_001788D0
    mov.s $f22, $f0
    bnez v0, L001863CC
    nop
    lw a0, 0x37C(s4)
    jal func_001788D0
    addiu a1, zero, 0x3E
    bnez v0, L001863CC
    nop
    lwc1 $f0, 0x4(s3)
    lw a0, 0x114(s4)
    addiu a1, sp, 0x134
    addiu a2, sp, 0x130
    addiu a3, zero, 0x38
    jal func_00167510
    abs.s $f21, $f0
    beql v0, zero, L00186330
    lwc1 $f0, -0x5124(gp)
    jal func_00167660
    lw a0, 0x134(sp)
    lwc1 $f1, 0x130(sp)
    b L00186330
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x5124(gp)
L00186330:
    c.lt.s $f21, $f0
    bc1f L001863CC
    nop
    lw a0, 0x114(s4)
    addiu a1, sp, 0x12C
    addiu a2, sp, 0x128
    jal func_00167510
    addiu a3, zero, 0x39
    beql v0, zero, L00186370
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x12C(sp)
    lwc1 $f1, 0x128(sp)
    b L00186370
    mul.s $f1, $f1, $f0
    lwc1 $f1, -0x5124(gp)
L00186370:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    abs.s $f1, $f0
    abs.s $f0, $f22
    c.le.s $f0, $f1
    bc1t L001863CC
    nop
    addiu a0, s4, 0x120
    jal func_00178640
    addiu a1, zero, 0x5
    addiu a0, sp, 0xB0
    jal func_001F93C0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xA0
    addiu a1, s4, 0x2D0
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    daddiu s0, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
L001863CC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
L001863D8:
    beql s0, zero, L00186428
    daddu v0, s0, zero
    daddu a2, s2, zero
    addiu a0, sp, 0x90
    jal func_000DB420
    addiu a1, s4, 0x2B0
    lui v0, 0x85
    daddu a2, s3, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0x9C(sp)
    jal func_000DB420
    addiu a1, s4, 0x2A0
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    jal func_00183660
    swc1 $f20, 0x2C0(s4)
    daddu v0, s0, zero
L00186428:
    ld ra, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s5, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

