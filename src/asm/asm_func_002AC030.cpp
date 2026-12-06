/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_002AC030(void) {
    addiu sp, sp, -0x270
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    daddu s0, a0, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    jal func_001640A0
    daddu a0, s0, zero
    mov.s $f20, $f0
    lui a1, 0x7C
    lwc1 $f0, 0x5C(s0)
    lui v0, 0x3F80
    addiu a0, sp, 0x210
    addiu a1, a1, 0x2DE0
    swc1 $f0, 0x80(s0)
    lwc1 $f0, 0x60(s0)
    swc1 $f0, 0x84(s0)
    lwc1 $f0, 0x64(s0)
    swc1 $f0, 0x88(s0)
    sw zero, 0x8C(s0)
    sw v0, 0x90(s0)
    jal func_001FA490
    sw zero, 0x94(s0)
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x6C(s0)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x210
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x68(s0)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x210
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    sw v0, 0x20C(sp)
    addiu a2, sp, 0x200
    lui v0, 0x3F80
    sw zero, 0x200(sp)
    sw v0, 0x208(sp)
    jal func_001FA590
    sw zero, 0x204(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x200
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    lwc1 $f0, 0x200(sp)
    sw v0, 0x15C(sp)
    mtc1 zero, $f1
    lwc1 $f2, 0x80(s0)
    add.s $f0, $f0, $f2
    swc1 $f0, 0x98(s0)
    lwc1 $f2, 0x84(s0)
    lwc1 $f0, 0x204(sp)
    add.s $f0, $f0, $f2
    swc1 $f0, 0x9C(s0)
    lwc1 $f2, 0x88(s0)
    lwc1 $f0, 0x208(sp)
    add.s $f0, $f0, $f2
    swc1 $f0, 0xA0(s0)
    sw v0, 0x20C(sp)
    lwc1 $f0, 0x74(s0)
    c.lt.s $f1, $f0
    bc1t L002AC174
    nop
    lwc1 $f0, 0x78(s0)
    c.lt.s $f1, $f0
    bc1f L002AC484
    nop
L002AC174:
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    sw v0, 0x13C(sp)
    jal func_000ED2F0
    addiu a2, s0, 0xB0
    lwc1 $f1, -0x6AD0(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L002AC1D8
    mov.s $f0, $f1
L002AC1D8:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002AC1EC
    mov.s $f12, $f0
L002AC1EC:
    addiu a0, sp, 0x110
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, s0, 0xB0
    jal func_001F92E0
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0xB0
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x1F0
    jal func_000ED2F0
    sw v0, 0x12C(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1E0
    lwc1 $f1, -0x6ACC(gp)
    c.lt.s $f1, $f0
    bc1fl L002AC298
    addiu a0, sp, 0xC0
    mov.s $f12, $f0
    addiu a0, sp, 0x100
    jal func_0016F6F0
    addiu a1, sp, 0x1E0
    lwc1 $f12, -0x6ACC(gp)
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xD0
    addiu a1, s0, 0xB0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xC0
L002AC298:
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, s0, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x80
    sw v0, 0xCC(sp)
    sw v0, 0x1EC(sp)
    jal func_00517E30
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x26C
    sw v0, 0xBC(sp)
    jal func_000D7590
    addiu a2, sp, 0x268
    lwc1 $f2, 0x26C(sp)
    lui v0, 0x3BB4
    lwc1 $f1, 0x268(sp)
    mtc1 v0, $f3
    nop
    cvt.s.w $f2, $f2
    cvt.s.w $f1, $f1
    mul.s $f21, $f3, $f2
    lwc1 $f0, 0x68(s0)
    mul.s $f20, $f3, $f1
    jal func_000F28E0
    sub.s $f12, $f21, $f0
    mov.s $f23, $f0
    lwc1 $f0, 0x6C(s0)
    jal func_000F28E0
    sub.s $f12, $f20, $f0
    lwc1 $f1, 0x74(s0)
    mov.s $f22, $f0
    neg.s $f0, $f1
    c.lt.s $f23, $f0
    bc1fl L002AC35C
    lwc1 $f1, 0x74(s0)
    lwc1 $f0, 0x68(s0)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    mov.s $f21, $f0
    lwc1 $f1, 0x74(s0)
L002AC35C:
    c.lt.s $f1, $f23
    bc1fl L002AC37C
    lwc1 $f1, 0x78(s0)
    lwc1 $f0, 0x68(s0)
    jal func_000F28E0
    add.s $f12, $f0, $f1
    mov.s $f21, $f0
    lwc1 $f1, 0x78(s0)
L002AC37C:
    neg.s $f0, $f1
    c.lt.s $f22, $f0
    bc1fl L002AC3A0
    lwc1 $f1, 0x78(s0)
    lwc1 $f0, 0x6C(s0)
    jal func_000F28E0
    sub.s $f12, $f0, $f1
    mov.s $f20, $f0
    lwc1 $f1, 0x78(s0)
L002AC3A0:
    c.lt.s $f1, $f22
    bc1f L002AC3BC
    nop
    lwc1 $f0, 0x6C(s0)
    jal func_000F28E0
    add.s $f12, $f0, $f1
    mov.s $f20, $f0
L002AC3BC:
    lui a1, 0x7C
    addiu a0, sp, 0x190
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f0, -0x7ED8(gp)
    mul.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x190
    lwc1 $f0, -0x7ED8(gp)
    mul.s $f0, $f0, $f21
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    sw v0, 0x18C(sp)
    addiu a2, sp, 0x180
    lui v0, 0x3F80
    sw zero, 0x180(sp)
    sw v0, 0x188(sp)
    jal func_001FA590
    sw zero, 0x184(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    lwc1 $f0, 0x180(sp)
    sw v0, 0xAC(sp)
    lwc1 $f1, 0x80(s0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x98(s0)
    lwc1 $f1, 0x84(s0)
    lwc1 $f0, 0x184(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x9C(s0)
    lwc1 $f1, 0x88(s0)
    lwc1 $f0, 0x188(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xA0(s0)
    sw v0, 0x18C(sp)
    sw v0, 0x1DC(sp)
    sw v0, 0x1FC(sp)
L002AC484:
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x80
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x80
    sw v0, 0x8C(sp)
    jal func_00517E30
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x70
    jal func_001F94F0
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x98
    mov.s $f20, $f0
    sw v0, 0x7C(sp)
    jal func_00517E30
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x80
    jal func_00517E30
    sw v0, 0x5C(sp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x60
    jal func_000ED2F0
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    jal Vec3_Normalize
    sw v0, 0x6C(sp)
    mov.s $f12, $f20
    jal func_001F94D0
    addiu a0, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x80
    jal func_00517E30
    sw v0, 0x4C(sp)
    addiu a0, sp, 0x30
    addiu a1, sp, 0x40
    jal func_000ED300
    addiu a2, sp, 0x160
    addiu a0, sp, 0x258
    jal func_001F97A0
    addiu a1, sp, 0x30
    lwc1 $f0, 0x258(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f0, 0x98(s0)
    lwc1 $f0, 0x25C(sp)
    swc1 $f0, 0x9C(s0)
    lwc1 $f0, 0x260(sp)
    swc1 $f0, 0xA0(s0)
    sw v1, 0x3C(sp)
    sw v1, 0x4C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    ld ra, 0x20(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x10(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x270
}
#pragma schedule on

