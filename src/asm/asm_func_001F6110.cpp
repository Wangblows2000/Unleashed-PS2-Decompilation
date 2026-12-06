/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_001856C0(void);
extern "C" void func_00188FA0(void);
extern "C" void func_001D8910(void);
extern "C" void func_001D8920(void);
extern "C" void func_001DC7F0(void);
extern "C" void func_001F6B60(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_001F6110(void) {
    addiu sp, sp, -0x550
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    sb zero, 0x5C(a0)
    swc1 $f12, 0x70(a0)
    jal func_00170A40
    sw zero, 0x74(a0)
    daddu s0, v0, zero
    addiu a0, sp, 0x520
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x52C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x51C(sp)
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    addiu a1, sp, 0x520
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a2, sp, 0x510
    jal func_001D8910
    daddu a0, s0, zero
    beql v0, zero, L001F636C
    addiu a0, sp, 0x340
    lui v0, 0x85
    addiu a0, sp, 0x500
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x50C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4EC(sp)
    jal func_001D8920
    daddu a0, s0, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x500
    addiu a3, sp, 0x4F0
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x4E0
    addiu a0, sp, 0x4D0
    addiu a1, sp, 0x4E0
    jal func_001F9310
    addiu a2, sp, 0x4F0
    addiu a0, sp, 0x3E0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x3D0
    addiu a1, sp, 0x4F0
    jal func_000DB420
    addiu a2, sp, 0x3E0
    lui v0, 0x85
    addiu a0, sp, 0x3C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4F0
    sw v0, 0x3DC(sp)
    addiu a2, sp, 0x4D0
    jal func_001F9310
    sw v0, 0x3EC(sp)
    addiu a0, sp, 0x3B0
    addiu a1, sp, 0x4E0
    jal func_000DB420
    addiu a2, sp, 0x3C0
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4E0
    sw v0, 0x3BC(sp)
    jal func_001F93C0
    sw v0, 0x3CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x3AC(sp)
    jal func_00183250
    sw v0, 0x4DC(sp)
    addiu a0, sp, 0x4C0
    jal func_001F93C0
    addiu a1, sp, 0x390
    lui v0, 0x85
    addiu a0, sp, 0x4E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4C0
    jal func_001F9300
    sw v0, 0x39C(sp)
    lwc1 $f12, -0x7D8C(gp)
    jal func_0067AFC8
    mov.s $f20, $f0
    abs.s $f1, $f20
    c.lt.s $f1, $f0
    bc1fl L001F62FC
    daddu a0, s0, zero
    addiu a0, sp, 0x380
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0x370
    addiu a1, s2, 0x60
    jal func_000DB420
    addiu a2, sp, 0x380
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x37C(sp)
    b L001F6350
    sw v0, 0x38C(sp)
L001F62FC:
    jal func_00184230
    nop
    mov.s $f12, $f0
    addiu a0, sp, 0x360
    jal func_0016F6D0
    addiu a1, sp, 0x4E0
    addiu a0, sp, 0x350
    addiu a1, s2, 0x60
    jal func_000DB420
    addiu a2, sp, 0x360
    mtc1 zero, $f0
    lui v0, 0x85
    c.lt.s $f20, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0x35C(sp)
    bc1f L001F6350
    sw v0, 0x36C(sp)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, s2, 0x60
L001F6350:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4CC(sp)
    sw v0, 0x4EC(sp)
    sw v0, 0x4FC(sp)
    b L001F6394
    sw v0, 0x50C(sp)
L001F636C:
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0x330
    addiu a1, s2, 0x60
    jal func_000DB420
    addiu a2, sp, 0x340
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
L001F6394:
    lui v0, 0x85
    addiu a0, sp, 0x4B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4BC(sp)
    beql s1, zero, L001F63D0
    addiu a0, sp, 0x310
    addiu a0, sp, 0x320
    addiu a1, sp, 0x4B0
    jal func_000DB420
    addiu a2, sp, 0x520
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L001F63F8
    sw v0, 0x32C(sp)
L001F63D0:
    jal func_0016FF70
    addiu a1, sp, 0x520
    addiu a0, sp, 0x300
    addiu a1, sp, 0x4B0
    jal func_000DB420
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x30C(sp)
    sw v0, 0x31C(sp)
L001F63F8:
    addiu a0, sp, 0x2F0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x4A0
    addiu a1, sp, 0x2F0
    jal func_001F9310
    addiu a2, sp, 0x4B0
    lui v0, 0x85
    addiu a0, sp, 0x4A0
    addiu v0, v0, -0x5D40
    jal Vec3_Normalize
    sw v0, 0x2FC(sp)
    addiu a0, sp, 0x2E0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x4A0
    jal func_001F9310
    addiu a2, sp, 0x2E0
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x4B0
    jal func_000DB420
    addiu a2, sp, 0x2D0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
    jal func_001D8910
    sw v0, 0x4AC(sp)
    bnel v0, zero, L001F651C
    addiu v1, zero, 0x1
    addiu a0, sp, 0x2B0
    jal func_00183720
    daddu a1, s0, zero
    lw a0, 0x114(s0)
    addiu a1, sp, 0x54C
    addiu a2, sp, 0x548
    jal func_00167510
    addiu a3, zero, 0xA6
    beql v0, zero, L001F64B4
    lwc1 $f12, -0x4FF4(gp)
    jal func_00167660
    lw a0, 0x54C(sp)
    lwc1 $f1, 0x548(sp)
    mul.s $f12, $f1, $f0
L001F64B4:
    addiu a0, sp, 0x2A0
    jal func_0016F6D0
    addiu a1, sp, 0x4B0
    addiu a0, sp, 0x490
    addiu a1, sp, 0x2B0
    jal func_000ED300
    addiu a2, sp, 0x2A0
    lui v0, 0x85
    addiu a0, sp, 0x490
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
    jal Vec3_Normalize
    sw v0, 0x2BC(sp)
    jal func_00184230
    daddu a0, s0, zero
    mov.s $f12, $f0
    jal func_001F94D0
    addiu a0, sp, 0x490
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, sp, 0x490
    lui v1, 0x85
    sb zero, 0x78(s2)
    addiu v1, v1, -0x5D40
    b L001F6ABC
    sw v1, 0x49C(sp)
L001F651C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sb v1, 0x78(s2)
    addiu a0, sp, 0x480
    jal func_001F94C0
    sw v0, 0x48C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x470
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x47C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x460
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x46C(sp)
    jal func_001D8920
    daddu a0, s0, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x480
    addiu a3, sp, 0x470
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x460
    addiu a0, sp, 0x450
    addiu a1, sp, 0x470
    jal func_001F9310
    addiu a2, sp, 0x460
    addiu a0, sp, 0x290
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x280
    addiu a1, sp, 0x470
    jal func_000DB420
    addiu a2, sp, 0x290
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x470
    sw v0, 0x28C(sp)
    addiu a2, sp, 0x450
    jal func_001F9310
    sw v0, 0x29C(sp)
    addiu a0, sp, 0x260
    addiu a1, sp, 0x460
    jal func_000DB420
    addiu a2, sp, 0x270
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    sw v0, 0x26C(sp)
    jal func_001F93C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    sw v0, 0x25C(sp)
    jal func_001F9310
    addiu a2, sp, 0x470
    addiu a0, sp, 0x230
    addiu a1, sp, 0x450
    jal func_000DB420
    addiu a2, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0x440
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x23C(sp)
    jal func_0016DE60
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x430
    daddu a1, s0, zero
    addiu a2, sp, 0x440
    addiu a3, sp, 0x4B0
    jal func_001DC7F0
    addiu t0, zero, 0x1
    addiu a0, sp, 0x220
    addiu a1, sp, 0x430
    jal func_000ED2F0
    addiu a2, sp, 0x440
    addiu a0, sp, 0x220
    jal func_001F9300
    addiu a1, sp, 0x450
    mov.s $f12, $f0
    addiu a0, sp, 0x210
    jal func_0016F6E0
    addiu a1, sp, 0x450
    addiu a0, sp, 0x200
    addiu a1, sp, 0x440
    jal func_000ED300
    addiu a2, sp, 0x210
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x430
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x430
    sw v0, 0x1FC(sp)
    addiu a2, sp, 0x440
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
    jal func_000ED2F0
    sw v0, 0x22C(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1E0
    lui v0, 0x85
    addiu a1, sp, 0x544
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x540
    sw v0, 0x1EC(sp)
    mov.s $f20, $f0
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0xA7
    beql v0, zero, L001F6714
    lwc1 $f0, -0x4FF4(gp)
    jal func_00167660
    lw a0, 0x544(sp)
    lwc1 $f1, 0x540(sp)
    mul.s $f0, $f1, $f0
L001F6714:
    c.lt.s $f20, $f0
    bc1fl L001F67C0
    addiu a0, sp, 0x170
    addiu a0, sp, 0x1D0
    daddu a1, s0, zero
    addiu a2, sp, 0x440
    addiu a3, sp, 0x4B0
    jal func_001DC7F0
    addiu t0, zero, 0x2
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x430
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x430
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x440
    jal func_000ED2F0
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x1B0
    jal func_001F9300
    addiu a1, sp, 0x450
    mov.s $f12, $f0
    addiu a0, sp, 0x1A0
    jal func_0016F6E0
    addiu a1, sp, 0x450
    addiu a0, sp, 0x190
    addiu a1, sp, 0x440
    jal func_000ED300
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, sp, 0x430
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x170
L001F67C0:
    addiu a1, sp, 0x430
    jal func_000ED2F0
    addiu a2, sp, 0x440
    jal func_001F93A0
    addiu a0, sp, 0x170
    lui v0, 0x85
    addiu a1, sp, 0x53C
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x538
    sw v0, 0x17C(sp)
    mov.s $f20, $f0
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0xA8
    beql v0, zero, L001F6810
    lwc1 $f0, -0x4FF4(gp)
    jal func_00167660
    lw a0, 0x53C(sp)
    lwc1 $f1, 0x538(sp)
    mul.s $f0, $f1, $f0
L001F6810:
    c.le.s $f20, $f0
    bc1tl L001F68B0
    addiu a0, sp, 0x420
    addiu a0, sp, 0x160
    addiu a1, sp, 0x430
    jal func_000ED2F0
    addiu a2, sp, 0x440
    addiu a0, sp, 0x150
    jal func_001F93C0
    addiu a1, sp, 0x160
    lw a0, 0x114(s0)
    addiu a1, sp, 0x534
    addiu a2, sp, 0x530
    jal func_00167510
    addiu a3, zero, 0xA8
    beql v0, zero, L001F6864
    lwc1 $f12, -0x4FF4(gp)
    jal func_00167660
    lw a0, 0x534(sp)
    lwc1 $f1, 0x530(sp)
    mul.s $f12, $f1, $f0
L001F6864:
    addiu a0, sp, 0x140
    jal func_0016F6D0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x130
    addiu a1, sp, 0x140
    jal func_000ED300
    addiu a2, sp, 0x440
    addiu a0, sp, 0x120
    addiu a1, sp, 0x430
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x420
L001F68B0:
    jal func_00188FA0
    daddu a1, s0, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x2B
    beql v0, zero, L001F68F0
    addiu a0, sp, 0x100
    lui a2, 0x7C
    addiu a0, sp, 0x110
    addiu a1, sp, 0x420
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L001F6970
    sw v0, 0x11C(sp)
L001F68F0:
    daddu a1, s2, zero
    jal func_001F6B60
    addiu a2, sp, 0x420
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x420
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0xFC(sp)
    jal func_001835B0
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xD0
    jal func_001835B0
    daddu a1, s0, zero
    addiu a0, sp, 0xE0
    jal func_001F9300
    addiu a1, sp, 0x420
    mov.s $f12, $f0
    addiu a0, sp, 0xC0
    jal func_0016F6E0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0x420
    jal func_001F92F0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
L001F6970:
    addiu a0, sp, 0x410
    addiu a1, sp, 0x430
    jal func_000ED2F0
    addiu a2, sp, 0x440
    lui v0, 0x4000
    addiu a0, sp, 0xB0
    lwc1 $f20, 0x70(s2)
    mtc1 v0, $f12
    jal func_0016F6E0
    addiu a1, sp, 0x410
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x420
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x90
    addiu a1, sp, 0xA0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x80
    addiu a1, sp, 0xB0
    jal func_000ED2F0
    addiu a2, sp, 0x90
    lui v0, 0x4000
    addiu a0, sp, 0x400
    mtc1 v0, $f0
    addiu a1, sp, 0x80
    jal func_0016F6F0
    mul.s $f12, $f0, $f20
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x60
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F93C0
    sw v0, 0xBC(sp)
    jal func_001F93B0
    addiu a0, s2, 0x60
    mov.s $f20, $f0
    jal func_001F93B0
    addiu a0, sp, 0x400
    sub.s $f1, $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L001F6A30
    mov.s $f0, $f1
L001F6A30:
    nop
    nop
    sqrt.s $f12, $f0
    nop
    addiu a0, sp, 0x60
    jal func_0016F6E0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, s2, 0x80
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a2, s2, 0x80
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x3F0
    sw v0, 0x5C(sp)
    addiu a1, sp, 0x400
    sw v0, 0x6C(sp)
    jal func_000ED300
    sw v0, 0x7C(sp)
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, sp, 0x3F0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x3FC(sp)
    sw v1, 0x40C(sp)
    sw v1, 0x41C(sp)
    sw v1, 0x42C(sp)
    sw v1, 0x43C(sp)
    sw v1, 0x44C(sp)
    sw v1, 0x45C(sp)
    sw v1, 0x46C(sp)
    sw v1, 0x47C(sp)
    sw v1, 0x48C(sp)
L001F6ABC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4BC(sp)
    sw v1, 0x51C(sp)
    sw v1, 0x52C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x550
}
#pragma schedule on

