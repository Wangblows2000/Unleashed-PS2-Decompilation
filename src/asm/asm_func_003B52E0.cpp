/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00100740(void);
extern "C" void func_0010D330(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218D20(void);
extern "C" void func_00218F40(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00324B20(void);
extern "C" void func_003A3A80(void);
extern "C" void func_003A45B0(void);
extern "C" void func_003A4920(void);
extern "C" void func_003A4BB0(void);
extern "C" void func_003A6330(void);
extern "C" void func_003A69B0(void);
extern "C" void func_003B4190(void);
extern "C" void func_003B4FE0(void);
extern "C" void func_003B6120(void);
extern "C" void func_00420340(void);
extern "C" void func_004204F0(void);
extern "C" void func_00420500(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003B52E0(void) {
    addiu sp, sp, -0x230
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_003B6120
    lw a0, 0x50(a0)
    beql v0, zero, L003B5584
    lw a0, -0x5028(gp)
    jal func_003A6330
    lw a0, 0x50(s1)
    lw v1, -0x5028(gp)
    lui v0, 0x4561
    mtc1 v0, $f0
    lwc1 $f2, 0x28(v1)
    c.le.s $f2, $f0
    bc1t L003B5330
    lw s0, 0x50(s1)
    lwc1 $f2, -0x7EF4(gp)
L003B5330:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    bc1t L003B5358
    swc1 $f2, 0xC04(s0)
    cvt.w.s $f0, $f2
    mfc1 a1, $f0
    b L003B5374
    lui v1, 0x4270
L003B5358:
    sub.s $f0, $f2, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
    lui v1, 0x4270
L003B5374:
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    div.s $f1, $f2, $f0
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003B53AC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L003B53C4
    addiu v0, zero, 0x3C
L003B53AC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L003B53C4:
    divu v1, v0
    mfhi a2
    bltzl a1, L003B53E0
    srl v1, a1, 1
    mtc1 a1, $f0
    b L003B53F8
    cvt.s.w $f0, $f0
L003B53E0:
    andi v0, a1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003B53F8:
    sub.s $f1, $f2, $f0
    lui v1, 0x447A
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003B5434
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L003B544C
    addiu v0, zero, 0x3C
L003B5434:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, v0
    addiu v0, zero, 0x3C
L003B544C:
    addiu a0, sp, 0xC0
    divu a1, v0
    lui a1, 0x7F
    nop
    mfhi a3
    jal func_00681230
    addiu a1, a1, 0x700
    jal func_00324B20
    addiu a0, zero, 0x2
    bnel v0, zero, L003B5498
    lw a0, 0x50(s1)
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6F0
    addiu a2, a2, 0x710
    jal func_00218D20
    addiu a3, sp, 0xC0
    lw a0, 0x50(s1)
L003B5498:
    jal func_003A69B0
    nop
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beqz v0, L003B5580
    nop
    jal func_00420340
    nop
    jal func_004204F0
    daddu a0, v0, zero
    lui a1, 0x7F
    andi a2, v0, 0xFF
    addiu a0, sp, 0x1E0
    jal func_00681230
    addiu a1, a1, 0x6B8
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x60
    addiu a2, a2, 0x1128
    addiu a3, sp, 0x1E0
    jal func_00218D20
    addiu a0, v0, 0x854
    jal func_00420340
    nop
    jal func_00420500
    daddu a0, v0, zero
    lui a1, 0x7F
    andi a2, v0, 0xFF
    addiu a0, sp, 0x1E0
    jal func_00681230
    addiu a1, a1, 0x6B8
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x70
    addiu a2, a2, 0x1138
    addiu a3, sp, 0x1E0
    jal func_00218D20
    addiu a0, v0, 0x854
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B5570
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x86C(v0)
    jal func_002178B0
    addiu a1, a1, 0x678
    b L003B5580
    nop
L003B5570:
    lui a1, 0x7F
    lw a0, 0x86C(v0)
    jal func_002178B0
    addiu a1, a1, 0x688
L003B5580:
    lw a0, -0x5028(gp)
L003B5584:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B5BF8
    daddu a0, s1, zero
    jal func_003B6120
    lw a0, 0x50(s1)
    beql v0, zero, L003B5D30
    ld ra, 0x30(sp)
    lui v0, 0x88
    addiu v1, zero, 0x58
    lw v0, -0x850(v0)
    bnel v0, v1, L003B579C
    lw a0, -0x5028(gp)
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    bnel v0, zero, L003B55DC
    lui v1, 0x85
    b L003B560C
    daddu s0, zero, zero
L003B55DC:
    sw zero, 0xA0(sp)
    addiu v1, v1, -0xFC8
    daddu a0, v0, zero
    sw v1, 0xAC(sp)
    lw t9, 0x1C(v0)
    lw t9, 0xA4(t9)
    jalr ra, t9
    addiu a1, sp, 0xA0
    lui v0, 0x85
    lw s0, 0xB0(sp)
    addiu v0, v0, -0x59D0
    sw v0, 0xAC(sp)
L003B560C:
    lui a1, 0x7F
    lw s2, 0x50(s1)
    addiu a0, sp, 0x1C0
    jal func_00681230
    addiu a1, a1, 0x4F8
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x580
    jal func_00218F40
    addiu a2, sp, 0x1C0
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x220
    lui a1, 0x7F
    addiu a0, sp, 0x1C0
    addiu a1, a1, 0x518
    jal func_00681230
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal func_003A4BB0
    daddu a1, s0, zero
    addiu a0, sp, 0x220
    jal func_00100740
    addiu a1, sp, 0x1C0
    beqz v0, L003B56A4
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x80
    addiu a1, a1, 0x518
    jal func_00681230
    daddu a2, s0, zero
    lw a0, 0x87C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x580
    addiu a2, a2, 0x4F8
    jal func_00218D20
    addiu a3, sp, 0x80
L003B56A4:
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L003B5704
    lw a0, 0x86C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s2, 0x854
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, -0xE8
    bnel v0, zero, L003B5750
    daddiu v0, zero, 0x1
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s2, 0x854
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, 0x4A8
    beql v0, zero, L003B5750
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
    b L003B5750
    nop
L003B5704:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, -0xE8
    bnel v0, zero, L003B5750
    daddiu v0, zero, 0x1
    lw a0, 0x86C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0xF8
    jal func_00217440
    addiu a2, a2, 0x4A8
    beqz v0, L003B574C
    nop
    daddiu v0, zero, 0x1
    b L003B5750
    nop
L003B574C:
    daddu v0, zero, zero
L003B5750:
    beql v0, zero, L003B576C
    lw v0, 0xAE4(s2)
    addiu a0, sp, 0x220
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003B5788
    lw v0, -0x5028(gp)
L003B576C:
    beql v0, s0, L003B577C
    addiu a0, sp, 0x220
    sw s0, 0xAE4(s2)
    addiu a0, sp, 0x220
L003B577C:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, -0x5028(gp)
L003B5788:
    lwc1 $f12, 0x28(v0)
    jal func_003B4190
    lw a0, 0x50(s1)
    b L003B5D2C
    nop
L003B579C:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    bnel v0, zero, L003B57B8
    lui v1, 0x85
    b L003B57E8
    daddu s0, zero, zero
L003B57B8:
    sw zero, 0x60(sp)
    addiu v1, v1, -0xFC8
    daddu a0, v0, zero
    sw v1, 0x6C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0xA4(t9)
    jalr ra, t9
    addiu a1, sp, 0x60
    lui v0, 0x85
    lw s0, 0x70(sp)
    addiu v0, v0, -0x59D0
    sw v0, 0x6C(sp)
L003B57E8:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    lw s2, 0x50(s1)
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B581C
    lui a1, 0x7F
    lui a1, 0x7F
    addiu a0, sp, 0x1A0
    jal func_00681230
    addiu a1, a1, 0x4F8
    b L003B582C
    lw a0, 0x86C(s2)
L003B581C:
    addiu a0, sp, 0x1A0
    jal func_00681230
    addiu a1, a1, 0x508
    lw a0, 0x86C(s2)
L003B582C:
    lui a1, 0x7F
    addiu a1, a1, 0x4C0
    jal func_00218F40
    addiu a2, sp, 0x1A0
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x210
    lui a1, 0x7F
    addiu a0, sp, 0x1A0
    addiu a1, a1, 0x518
    jal func_00681230
    daddu a2, s0, zero
    daddu a0, s2, zero
    jal func_003A4920
    daddu a1, s0, zero
    addiu a0, sp, 0x210
    jal func_00100740
    addiu a1, sp, 0x1A0
    beql v0, zero, L003B58EC
    addiu a0, sp, 0x210
    lui a1, 0x7F
    daddu a2, s0, zero
    addiu a0, sp, 0x40
    addiu a1, a1, 0x518
    jal func_00681230
    sw s0, 0xAE4(s2)
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003B58D0
    lw a0, 0x86C(s2)
    lw a0, 0x86C(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x4C0
    addiu a2, a2, 0x4F8
    jal func_00218D20
    addiu a3, sp, 0x40
    b L003B58E8
    nop
L003B58D0:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x4C0
    addiu a2, a2, 0x508
    jal func_00218D20
    addiu a3, sp, 0x40
L003B58E8:
    addiu a0, sp, 0x210
L003B58EC:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, -0x5028(gp)
    lwc1 $f12, 0x28(v0)
    jal func_003B4190
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002173B0
    addiu a1, a1, 0x170
    beql v0, zero, L003B59C0
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x170
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, -0x128
    beql v0, zero, L003B5988
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x208
    addiu a2, a2, 0x170
    addiu a3, a3, -0x130
    lw a1, 0x870(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x208
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x208(sp)
    b L003B59BC
    nop
L003B5988:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x170
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, -0x130
    beqz v0, L003B59BC
    nop
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x170
L003B59BC:
    lw v0, 0x50(s1)
L003B59C0:
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002173B0
    addiu a1, a1, 0x160
    beql v0, zero, L003B5A50
    lw a0, -0x5028(gp)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, 0x200
    beql v0, zero, L003B5A18
    lw v0, 0x50(s1)
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x160
    b L003B5A4C
    nop
L003B5A18:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x160
    lw a0, 0x870(v0)
    jal func_00217440
    addiu a2, a2, 0x208
    beqz v0, L003B5A4C
    nop
    lw v0, 0x50(s1)
    lui a1, 0x7F
    lw a0, 0x870(v0)
    jal func_002178B0
    addiu a1, a1, 0x160
L003B5A4C:
    lw a0, -0x5028(gp)
L003B5A50:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    beql v0, zero, L003B5B80
    lw a0, -0x5028(gp)
    lui v1, 0x85
    sw zero, 0x160(sp)
    addiu v1, v1, 0x6388
    daddu a0, v0, zero
    sw v1, 0x16C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0xA8(t9)
    jalr ra, t9
    addiu a1, sp, 0x160
    lw v0, 0x180(sp)
    bltzl v0, L003B5AA0
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003B5AB8
    cvt.s.w $f1, $f0
L003B5AA0:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L003B5AB8:
    lw v0, 0x17C(sp)
    bltzl v0, L003B5AD0
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003B5AE8
    cvt.s.w $f2, $f0
L003B5AD0:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003B5AE8:
    lw v1, 0x50(s1)
    lw v0, 0x178(sp)
    bltz v0, L003B5B04
    addiu a0, v1, 0xC18
    mtc1 v0, $f0
    b L003B5B20
    cvt.s.w $f0, $f0
L003B5B04:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003B5B20:
    swc1 $f0, 0x0(a0)
    swc1 $f2, 0x4(a0)
    swc1 $f1, 0x8(a0)
    lwc1 $f0, 0x174(sp)
    lw v0, 0x50(s1)
    swc1 $f0, 0xB18(v0)
    lw v0, 0x17C(sp)
    bltzl v0, L003B5B50
    srl v1, v0, 1
    mtc1 v0, $f0
    b L003B5B68
    cvt.s.w $f0, $f0
L003B5B50:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003B5B68:
    lw v1, 0x50(s1)
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    swc1 $f0, 0xC1C(v1)
    sw v0, 0x16C(sp)
    lw a0, -0x5028(gp)
L003B5B80:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    beql v0, zero, L003B5BE0
    lw v0, 0x50(s1)
    lui v1, 0x85
    sw zero, 0x140(sp)
    addiu v1, v1, 0x6378
    daddu a0, v0, zero
    sw v1, 0x14C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0xAC(t9)
    jalr ra, t9
    addiu a1, sp, 0x140
    lwc1 $f0, 0x150(sp)
    lw v1, 0x50(s1)
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    swc1 $f0, 0xC24(v1)
    lwc1 $f0, 0x150(sp)
    lw v1, 0x50(s1)
    swc1 $f0, 0xB08(v1)
    sw v0, 0x14C(sp)
    lw v0, 0x50(s1)
L003B5BE0:
    daddu a0, s1, zero
    lwc1 $f0, 0xC24(v0)
    jal func_003B4FE0
    swc1 $f0, 0xB14(v0)
    b L003B5D2C
    nop
L003B5BF8:
    jal func_003A3A80
    nop
    jal func_003A45B0
    daddu a0, s1, zero
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    beql v0, zero, L003B5C74
    lw a0, -0x5028(gp)
    lui v1, 0x85
    sw zero, 0x120(sp)
    addiu v1, v1, 0x4738
    daddu a0, v0, zero
    sw v1, 0x12C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0x150(t9)
    jalr ra, t9
    addiu a1, sp, 0x120
    lwc1 $f0, 0x130(sp)
    lui v0, 0x85
    lw v1, 0x50(s1)
    addiu v0, v0, -0x59D0
    cvt.s.w $f0, $f0
    swc1 $f0, 0xBB0(v1)
    lwc1 $f0, 0x134(sp)
    lw v1, 0x50(s1)
    cvt.s.w $f0, $f0
    swc1 $f0, 0xBB4(v1)
    sw v0, 0x12C(sp)
    lw a0, -0x5028(gp)
L003B5C74:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    beql v0, zero, L003B5CC8
    lw a0, -0x5028(gp)
    lui v1, 0x85
    sw zero, 0x100(sp)
    addiu v1, v1, 0x6358
    daddu a0, v0, zero
    sw v1, 0x10C(sp)
    lw t9, 0x1C(v0)
    lw t9, 0x158(t9)
    jalr ra, t9
    addiu a1, sp, 0x100
    lwc1 $f0, 0x110(sp)
    lw v1, 0x50(s1)
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    swc1 $f0, 0xBA8(v1)
    sw v0, 0x10C(sp)
    lw a0, -0x5028(gp)
L003B5CC8:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu a0, v0, zero
    beqz a0, L003B5D2C
    nop
    lui v0, 0x85
    sw zero, 0xE0(sp)
    addiu v0, v0, 0x4728
    sw v0, 0xEC(sp)
    lw t9, 0x1C(a0)
    lw t9, 0x154(t9)
    jalr ra, t9
    addiu a1, sp, 0xE0
    lwc1 $f0, 0xF0(sp)
    lui v1, 0x85
    lw a0, 0x50(s1)
    addiu v1, v1, -0x59D0
    cvt.s.w $f0, $f0
    swc1 $f0, 0xBB8(a0)
    lwc1 $f0, 0xF4(sp)
    lw a0, 0x50(s1)
    cvt.s.w $f0, $f0
    swc1 $f0, 0xBBC(a0)
    sw v1, 0xEC(sp)
L003B5D2C:
    ld ra, 0x30(sp)
L003B5D30:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

