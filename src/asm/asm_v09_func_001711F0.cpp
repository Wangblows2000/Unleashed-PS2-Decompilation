/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016E6F0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00171840(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E80(void);
extern "C" void func_001835B0(void);
extern "C" void func_00186060(void);
extern "C" void func_0018F640(void);
extern "C" void func_001904B0(void);
extern "C" void func_00190510(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00211A00(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_001711F0(void) {
    addiu sp, sp, -0x2C0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a2, zero
    mov.s $f21, $f12
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s4, v0, zero
    jal func_0016E550
    daddu a0, s4, zero
    daddu s5, v0, zero
    addiu a0, sp, 0x280
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x29C(sp)
    addiu a0, sp, 0x210
    jal func_0016E680
    daddu a1, s4, zero
    addiu a0, sp, 0x200
    jal func_001F93C0
    addiu a1, sp, 0x210
    addiu a0, sp, 0x200
    jal func_001F9300
    daddu a1, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    mov.s $f20, $f0
    sw v0, 0x20C(sp)
    jal func_0016DE60
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x1E0
    jal func_0016E6F0
    daddu a1, s4, zero
    addiu a0, sp, 0x1D0
    jal func_001F93C0
    addiu a1, sp, 0x1E0
    lui v0, 0x3F00
    addiu a0, sp, 0x1C0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x1D0
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x1C0
    addiu a0, sp, 0x1A0
    jal func_001F93C0
    daddu a1, s0, zero
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0x190
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x270
    addiu a1, sp, 0x1B0
    jal func_000ED300
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    jal func_0016E680
    sw v0, 0x1FC(sp)
    addiu a0, sp, 0x170
    jal func_001F93C0
    addiu a1, sp, 0x180
    mov.s $f12, $f20
    addiu a0, sp, 0x160
    jal func_0016F6D0
    addiu a1, sp, 0x170
    addiu a0, sp, 0x150
    addiu a1, sp, 0x160
    jal func_0016F6D0
    mov.s $f12, $f21
    addiu a0, sp, 0x260
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x150
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x280
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x270
    sw v0, 0x16C(sp)
    addiu a3, sp, 0x260
    sw v0, 0x17C(sp)
    jal func_00190510
    sw v0, 0x18C(sp)
    andi s3, v0, 0xFF
    beqz s3, L00171418
    nop
    lw a1, 0x2A0(sp)
    jal func_001904B0
    daddu a0, s4, zero
    beqz v0, L00171418
    nop
    addiu a3, zero, 0x1
    daddu a0, s4, zero
    daddu a1, s0, zero
    addiu a2, sp, 0x280
    jal func_00186060
    daddu t0, a3, zero
    beql v0, zero, L00171508
    daddu a0, s4, zero
    sw zero, 0x0(s1)
    lui v0, 0x3F80
    sw v0, 0x4(s1)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw zero, 0x8(s1)
    addiu v0, zero, 0x1
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x29C(sp)
    b L001717F8
    sw v1, 0x28C(sp)
L00171418:
    beqz s3, L00171504
    nop
    addiu a0, sp, 0x140
    jal func_001835B0
    daddu a1, s4, zero
    addiu a0, sp, 0x280
    jal func_001F9300
    addiu a1, sp, 0x140
    lw a0, 0x114(s4)
    abs.s $f20, $f0
    addiu a1, sp, 0x2BC
    addiu a2, sp, 0x2B8
    jal func_00167510
    addiu a3, zero, 0x5C
    beql v0, zero, L00171468
    lwc1 $f1, -0x5154(gp)
    jal func_00167660
    lw a0, 0x2BC(sp)
    lwc1 $f1, 0x2B8(sp)
    mul.s $f1, $f1, $f0
L00171468:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    c.lt.s $f20, $f0
    bc1t L00171484
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00171484:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00171504
    sw v0, 0x14C(sp)
    lw a1, 0x2A0(sp)
    daddu a0, s4, zero
    jal func_0018F640
    daddu s3, zero, zero
    bnel v0, zero, L001714B8
    daddu a3, s3, zero
    daddiu s3, zero, 0x1
    daddu a3, s3, zero
L001714B8:
    daddu a0, s4, zero
    daddu a1, s0, zero
    addiu a2, sp, 0x280
    jal func_00186060
    daddu t0, zero, zero
    beqz v0, L00171504
    nop
    sw zero, 0x0(s1)
    lui v0, 0x3F80
    sw v0, 0x4(s1)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw zero, 0x8(s1)
    addiu v0, zero, 0x1
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x29C(sp)
    b L001717F8
    sw v1, 0x28C(sp)
L00171504:
    daddu a0, s4, zero
L00171508:
    jal func_00182E50
    nop
    beql v0, zero, L00171574
    daddu a0, s4, zero
    lw t9, 0x0(s4)
    lw t9, 0x7C(t9)
    jalr ra, t9
    daddu a0, s4, zero
    beqz v0, L00171570
    nop
    daddu a0, s2, zero
    addiu a1, sp, 0x270
    addiu a2, sp, 0x260
    daddu a3, s1, zero
    jal func_00171840
    daddu t0, s0, zero
    beqz v0, L00171570
    nop
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x29C(sp)
    b L001717F8
    sw v1, 0x28C(sp)
L00171570:
    daddu a0, s4, zero
L00171574:
    jal func_00182E50
    nop
    bnez v0, L001717DC
    nop
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x234(sp)
    sw v1, 0x23C(sp)
    addiu a0, sp, 0x130
    sw v1, 0x24C(sp)
    daddu a1, s4, zero
    sb zero, 0x220(sp)
    sw zero, 0x230(sp)
    sw zero, 0x238(sp)
    sw zero, 0x240(sp)
    sw zero, 0x244(sp)
    jal func_0016E680
    sw zero, 0x248(sp)
    daddu a0, s5, zero
    addiu a1, sp, 0x220
    mov.s $f12, $f21
    addiu a2, sp, 0x130
    jal func_00211A00
    daddu a3, zero, zero
    lbu v0, 0x220(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L001717CC
    sw v1, 0x13C(sp)
    addiu a0, sp, 0x120
    jal func_001835B0
    daddu a1, s4, zero
    addiu a0, sp, 0x230
    jal func_001F9300
    addiu a1, sp, 0x120
    lw a0, 0x114(s4)
    abs.s $f20, $f0
    addiu a1, sp, 0x2B4
    addiu a2, sp, 0x2B0
    jal func_00167510
    addiu a3, zero, 0x5C
    beql v0, zero, L00171634
    lwc1 $f1, -0x5154(gp)
    jal func_00167660
    lw a0, 0x2B4(sp)
    lwc1 $f1, 0x2B0(sp)
    mul.s $f1, $f1, $f0
L00171634:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    c.lt.s $f20, $f0
    bc1t L00171650
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00171650:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L001717CC
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x110
    jal func_0016DE60
    daddu a1, s4, zero
    addiu a0, sp, 0x100
    jal func_0016E6F0
    daddu a1, s4, zero
    addiu a0, sp, 0xF0
    jal func_001F93C0
    addiu a1, sp, 0x100
    lui v0, 0x3F00
    addiu a0, sp, 0xE0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x110
    jal func_000ED300
    addiu a2, sp, 0xE0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    jal func_0016FF70
    sw v0, 0x11C(sp)
    lui v0, 0x3F80
    addiu a0, sp, 0xA0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    lw t0, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    daddu a0, s4, zero
    sw v0, 0x8C(sp)
    addiu a1, sp, 0x280
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x270
    sw v0, 0xAC(sp)
    addiu a3, sp, 0x260
    jal func_00182E80
    sw v0, 0xBC(sp)
    andi v0, v0, 0xFF
    beqz v0, L001717CC
    nop
    lw a1, 0x2A0(sp)
    daddu a0, s4, zero
    jal func_0018F640
    daddu s2, zero, zero
    bnel v0, zero, L00171778
    daddu a0, s4, zero
    daddiu s2, zero, 0x1
    daddu a0, s4, zero
L00171778:
    daddu a1, s0, zero
    daddu a3, s2, zero
    addiu a2, sp, 0x230
    jal func_00186060
    daddu t0, zero, zero
    beqz v0, L001717CC
    nop
    sw zero, 0x0(s1)
    lui v0, 0x3F80
    sw v0, 0x4(s1)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw zero, 0x8(s1)
    addiu v0, zero, 0x1
    sw v1, 0x24C(sp)
    sw v1, 0x23C(sp)
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x29C(sp)
    b L001717F8
    sw v1, 0x28C(sp)
L001717CC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x24C(sp)
    sw v0, 0x23C(sp)
L001717DC:
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x28C(sp)
L001717F8:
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
    addiu sp, sp, 0x2C0
}
#pragma schedule on

