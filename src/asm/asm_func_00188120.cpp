/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001835D0(void);
extern "C" void func_00190210(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00201E90(void);
#pragma schedule off
extern "C" asm void func_00188120(void) {
    addiu sp, sp, -0x300
    addiu a3, zero, 0x5F
    sd ra, 0x20(sp)
    addiu a1, sp, 0x2FC
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    swc1 $f12, 0x320(a0)
    lw a0, 0x114(a0)
    jal func_00167510
    addiu a2, sp, 0x2F8
    beql v0, zero, L00188164
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x2FC(sp)
    lwc1 $f1, 0x2F8(sp)
    mul.s $f1, $f1, $f0
L00188164:
    lwc1 $f0, -0x7EF8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2E0
    sw v0, 0x2EC(sp)
    jal func_001F94C0
    sub.s $f20, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0x2C0
    jal func_00190210
    daddu a1, s0, zero
    addiu a0, sp, 0x2B0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x2C0
    jal func_001F9310
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0x290
    jal func_0016DE60
    daddu a1, s0, zero
    lwc1 $f12, -0x7EF8(gp)
    addiu a0, sp, 0x250
    jal func_0016F6D0
    addiu a1, sp, 0x2B0
    addiu a0, sp, 0x280
    addiu a1, sp, 0x290
    jal func_000ED300
    addiu a2, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x240
    addiu a1, sp, 0x2C0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x230
    addiu a1, sp, 0x280
    jal func_000ED300
    addiu a2, sp, 0x240
    addiu a0, sp, 0x220
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x230
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x210
    mtc1 v0, $f12
    sw v1, 0x22C(sp)
    sw v1, 0x23C(sp)
    addiu a1, sp, 0x2B0
    jal func_0016F6D0
    sw v1, 0x24C(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x210
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v0, 0x85
    lw t1, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2E0
    sw v0, 0x1FC(sp)
    addiu a2, sp, 0x2D0
    sw v0, 0x20C(sp)
    addiu a3, sp, 0x270
    sw v0, 0x21C(sp)
    lw a0, 0x478(s0)
    jal func_00201E90
    addiu t0, sp, 0x260
    beql v0, zero, L00188330
    addiu a0, sp, 0x1C0
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0x1E0
    lwc1 $f1, 0x320(s0)
    c.lt.s $f0, $f1
    bc1t L001882F0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001882F0:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L0018832C
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0x1D0
    lui v0, 0x85
    swc1 $f0, 0x320(s0)
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
L0018832C:
    addiu a0, sp, 0x1C0
L00188330:
    jal func_0016FF70
    addiu a1, sp, 0x2C0
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1C0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x280
    jal func_000ED300
    addiu a2, sp, 0x1B0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x180
    mtc1 v0, $f12
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    addiu a1, sp, 0x2B0
    sw v1, 0x1BC(sp)
    jal func_0016F6D0
    sw v1, 0x1CC(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x180
    addiu a0, sp, 0x160
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    lw t1, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2E0
    sw v0, 0x16C(sp)
    addiu a2, sp, 0x2D0
    sw v0, 0x17C(sp)
    addiu a3, sp, 0x270
    sw v0, 0x18C(sp)
    lw a0, 0x478(s0)
    jal func_00201E90
    addiu t0, sp, 0x260
    beql v0, zero, L00188458
    addiu a0, sp, 0x130
    addiu a0, sp, 0x150
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0x150
    lwc1 $f1, 0x320(s0)
    c.lt.s $f0, $f1
    bc1t L00188418
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00188418:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00188454
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0x140
    lui v0, 0x85
    swc1 $f0, 0x320(s0)
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
L00188454:
    addiu a0, sp, 0x130
L00188458:
    addiu a1, sp, 0x2A0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x120
    addiu a1, sp, 0x280
    jal func_000ED300
    addiu a2, sp, 0x130
    addiu a0, sp, 0x110
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x100
    mtc1 v0, $f12
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
    addiu a1, sp, 0x2B0
    jal func_0016F6D0
    sw v1, 0x13C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    lw t1, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2E0
    sw v0, 0xEC(sp)
    addiu a2, sp, 0x2D0
    sw v0, 0xFC(sp)
    addiu a3, sp, 0x270
    sw v0, 0x10C(sp)
    lw a0, 0x478(s0)
    jal func_00201E90
    addiu t0, sp, 0x260
    beql v0, zero, L00188570
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0xD0
    lwc1 $f1, 0x320(s0)
    c.lt.s $f0, $f1
    bc1t L00188530
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00188530:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L0018856C
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0xC0
    lui v0, 0x85
    swc1 $f0, 0x320(s0)
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L0018856C:
    addiu a0, sp, 0xB0
L00188570:
    jal func_0016FF70
    addiu a1, sp, 0x2A0
    mov.s $f12, $f20
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x280
    jal func_000ED300
    addiu a2, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x70
    mtc1 v0, $f12
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    addiu a1, sp, 0x2B0
    sw v1, 0xAC(sp)
    jal func_0016F6D0
    sw v1, 0xBC(sp)
    addiu a0, sp, 0x60
    addiu a1, sp, 0x270
    jal func_000ED300
    addiu a2, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    lw t1, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2E0
    sw v0, 0x5C(sp)
    addiu a2, sp, 0x2D0
    sw v0, 0x6C(sp)
    addiu a3, sp, 0x270
    sw v0, 0x7C(sp)
    lw a0, 0x478(s0)
    jal func_00201E90
    addiu t0, sp, 0x260
    beqz v0, L00188694
    nop
    addiu a0, sp, 0x40
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0x40
    lwc1 $f1, 0x320(s0)
    c.lt.s $f0, $f1
    bc1t L00188658
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00188658:
    andi a0, v1, 0xFF
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz a0, L00188694
    sw v1, 0x4C(sp)
    addiu a0, sp, 0x30
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x2E0
    jal func_001F93A0
    addiu a0, sp, 0x30
    lui v1, 0x85
    swc1 $f0, 0x320(s0)
    addiu v1, v1, -0x5D40
    sw v1, 0x3C(sp)
L00188694:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
    sw v1, 0x27C(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x2AC(sp)
    sw v1, 0x2BC(sp)
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    ld ra, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on

