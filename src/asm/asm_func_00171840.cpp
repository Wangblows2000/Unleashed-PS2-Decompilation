/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E610(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00178640(void);
extern "C" void func_001835B0(void);
extern "C" void func_00185FF0(void);
extern "C" void func_00186060(void);
extern "C" void func_00186460(void);
extern "C" void func_001904B0(void);
extern "C" void func_00190510(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_00171840(void) {
    addiu sp, sp, -0x1F0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a2, zero
    sq s4, 0x50(sp)
    daddu s5, a1, zero
    sq s3, 0x40(sp)
    daddu s4, a3, zero
    sq s2, 0x30(sp)
    daddu s3, t0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x170
    daddu a1, s0, zero
    daddu s2, zero, zero
    jal func_0016E610
    daddu s1, zero, zero
    addiu a0, sp, 0x1A0
    jal func_001F93C0
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    lwc1 $f12, -0x7D28(gp)
    jal func_0016F6D0
    sw v0, 0x17C(sp)
    addiu a0, sp, 0x190
    daddu a1, s5, zero
    jal func_000ED300
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    lwc1 $f12, -0x7D28(gp)
    jal func_0016F6D0
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x180
    daddu a1, s6, zero
    jal func_000ED300
    addiu a2, sp, 0x150
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x190
    jal func_00190510
    addiu a3, sp, 0x180
    andi v0, v0, 0xFF
    beql v0, zero, L00171A90
    addiu a0, sp, 0x120
    lw a1, 0x1D0(sp)
    jal func_001904B0
    daddu a0, s0, zero
    beql v0, zero, L001719BC
    addiu a0, sp, 0x140
    addiu a3, zero, 0x1
    daddu a0, s0, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x1B0
    jal func_00186060
    daddu t0, a3, zero
    beqz v0, L00171A8C
    nop
    sw zero, 0x0(s4)
    lui v0, 0x3F80
    sw v0, 0x4(s4)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw zero, 0x8(s4)
    addiu v0, zero, 0x1
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1CC(sp)
    b L00171DA4
    sw v1, 0x1BC(sp)
L001719BC:
    jal func_001835B0
    daddu a1, s0, zero
    addiu a0, sp, 0x1B0
    jal func_001F9300
    addiu a1, sp, 0x140
    lw a0, 0x114(s0)
    abs.s $f20, $f0
    addiu a1, sp, 0x1EC
    addiu a2, sp, 0x1E8
    jal func_00167510
    addiu a3, zero, 0x5C
    beql v0, zero, L00171A00
    lwc1 $f1, -0x5154(gp)
    jal func_00167660
    lw a0, 0x1EC(sp)
    lwc1 $f1, 0x1E8(sp)
    mul.s $f1, $f1, $f0
L00171A00:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    c.lt.s $f20, $f0
    bc1t L00171A1C
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00171A1C:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00171A8C
    sw v0, 0x14C(sp)
    addiu a1, sp, 0x1B0
    daddu a0, s0, zero
    daddu a2, s3, zero
    daddu a3, a1, zero
    jal func_00186460
    daddu t0, zero, zero
    beqz v0, L00171A8C
    nop
    sw zero, 0x0(s4)
    lui v0, 0x3F80
    sw v0, 0x4(s4)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x1C0
    addiu a2, sp, 0x190
    jal func_000ED2F0
    sw zero, 0x8(s4)
    jal func_001F93A0
    addiu a0, sp, 0x130
    lui v0, 0x85
    daddiu s1, zero, 0x1
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    sw v0, 0x13C(sp)
L00171A8C:
    addiu a0, sp, 0x120
L00171A90:
    jal func_0016FF70
    addiu a1, sp, 0x1A0
    lwc1 $f12, -0x7D28(gp)
    addiu a0, sp, 0x110
    jal func_0016F6D0
    addiu a1, sp, 0x120
    daddu a1, s5, zero
    addiu a0, sp, 0x100
    jal func_000ED300
    addiu a2, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x190
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    jal func_0016FF70
    sw v0, 0x12C(sp)
    lwc1 $f12, -0x7D28(gp)
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    daddu a1, s6, zero
    addiu a0, sp, 0xC0
    jal func_000ED300
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x190
    sw v0, 0xCC(sp)
    addiu a3, sp, 0x180
    sw v0, 0xDC(sp)
    jal func_00190510
    sw v0, 0xEC(sp)
    andi v0, v0, 0xFF
    beqz v0, L00171C8C
    nop
    lw a1, 0x1D0(sp)
    jal func_001904B0
    daddu a0, s0, zero
    beql v0, zero, L00171BBC
    addiu a0, sp, 0xA0
    addiu a3, zero, 0x1
    daddu a1, s3, zero
    daddu a0, s0, zero
    addiu a2, sp, 0x1B0
    jal func_00186060
    daddu t0, a3, zero
    beqz v0, L00171C8C
    nop
    sw zero, 0x0(s4)
    lui v0, 0x3F80
    sw v0, 0x4(s4)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw zero, 0x8(s4)
    addiu v0, zero, 0x1
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1CC(sp)
    b L00171DA4
    sw v1, 0x1BC(sp)
L00171BBC:
    jal func_001835B0
    daddu a1, s0, zero
    addiu a0, sp, 0x1B0
    jal func_001F9300
    addiu a1, sp, 0xA0
    lw a0, 0x114(s0)
    abs.s $f20, $f0
    addiu a1, sp, 0x1E4
    addiu a2, sp, 0x1E0
    jal func_00167510
    addiu a3, zero, 0x5C
    beql v0, zero, L00171C00
    lwc1 $f1, -0x5154(gp)
    jal func_00167660
    lw a0, 0x1E4(sp)
    lwc1 $f1, 0x1E0(sp)
    mul.s $f1, $f1, $f0
L00171C00:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    c.lt.s $f20, $f0
    bc1t L00171C1C
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00171C1C:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00171C8C
    sw v0, 0xAC(sp)
    addiu a1, sp, 0x1B0
    daddu a2, s3, zero
    daddu a0, s0, zero
    daddu t0, zero, zero
    jal func_00186460
    daddu a3, a1, zero
    beqz v0, L00171C8C
    nop
    sw zero, 0x0(s4)
    lui v0, 0x3F80
    sw v0, 0x4(s4)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x1C0
    addiu a2, sp, 0x190
    jal func_000ED2F0
    sw zero, 0x8(s4)
    jal func_001F93A0
    addiu a0, sp, 0x90
    lui v0, 0x85
    daddiu s2, zero, 0x1
    addiu v0, v0, -0x5D40
    mov.s $f22, $f0
    sw v0, 0x9C(sp)
L00171C8C:
    beqz s2, L00171D00
    nop
    beqz s1, L00171D00
    nop
    c.lt.s $f21, $f22
    bc1fl L00171CC8
    addiu a0, s0, 0x120
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x7
    daddu a0, s0, zero
    jal func_00185FF0
    addiu a1, zero, 0x1
    b L00171CDC
    nop
L00171CC8:
    jal func_00178640
    addiu a1, zero, 0x8
    daddu a0, s0, zero
    jal func_00185FF0
    daddu a1, zero, zero
L00171CDC:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1CC(sp)
    b L00171DA4
    sw v1, 0x1BC(sp)
L00171D00:
    beqz s2, L00171D44
    nop
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x8
    daddu a0, s0, zero
    jal func_00185FF0
    daddu a1, zero, zero
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1CC(sp)
    b L00171DA4
    sw v1, 0x1BC(sp)
L00171D44:
    beql s1, zero, L00171D88
    lui v1, 0x85
    addiu a0, s0, 0x120
    jal func_00178640
    addiu a1, zero, 0x7
    daddu a0, s0, zero
    jal func_00185FF0
    addiu a1, zero, 0x1
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1CC(sp)
    b L00171DA4
    sw v1, 0x1BC(sp)
L00171D88:
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1CC(sp)
    sw v1, 0x1BC(sp)
L00171DA4:
    ld ra, 0x80(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

