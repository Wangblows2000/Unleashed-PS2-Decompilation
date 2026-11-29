/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_00175BB0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E80(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00211A00(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_00321D80(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00175BB0
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    jal func_0016E550
    daddu a0, s2, zero
    daddu s1, v0, zero
    jal func_0017F480
    daddu a0, s2, zero
    mov.s $f20, $f0
    daddu a1, s4, zero
    jal func_001F93C0
    addiu a0, sp, 0x1A0
    lui v0, 0x3F80
    addiu a0, sp, 0xD0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x190
    addiu a1, sp, 0xD0
    jal func_0016F6F0
    mov.s $f12, $f20
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    daddu a0, s1, zero
    mov.s $f12, $f20
    sw v1, 0x15C(sp)
    sw v0, 0x154(sp)
    addiu a1, sp, 0x140
    sw v1, 0x16C(sp)
    addiu a2, sp, 0x190
    daddu a3, zero, zero
    sb zero, 0x140(sp)
    sw zero, 0x150(sp)
    sw zero, 0x158(sp)
    sw zero, 0x160(sp)
    sw zero, 0x164(sp)
    jal func_00211A00
    sw zero, 0x168(sp)
    lbu v0, 0x140(sp)
    beql v0, zero, L00321E88
    addiu a0, sp, 0x130
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x180
    addiu a2, sp, 0x150
    jal func_000DB420
    daddiu s0, zero, 0x1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00321F78
    sw v0, 0xCC(sp)
L00321E88:
    jal func_0016DE60
    daddu a1, s2, zero
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal func_000ED2F0
    addiu a2, sp, 0xB0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xA0
    sw v1, 0xBC(sp)
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x130
    jal func_000ED300
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    jal func_001F94C0
    sw v0, 0xEC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xFC(sp)
    lw t0, -0x4FC4(gp)
    daddu a0, s2, zero
    addiu a1, sp, 0xE0
    addiu a2, sp, 0x120
    jal func_00182E80
    addiu a3, sp, 0x110
    beqz v0, L00321F5C
    nop
    addiu a0, sp, 0x90
    addiu a1, sp, 0xE0
    jal func_001F93C0
    daddiu s0, zero, 0x1
    addiu a0, sp, 0x80
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
L00321F5C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
L00321F78:
    beqz s0, L00322010
    nop
    daddu a1, s3, zero
    jal func_001F93C0
    addiu a0, sp, 0x70
    addiu a0, sp, 0x180
    jal func_001F9300
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu a1, sp, 0x1BC
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x1B8
    sw v0, 0x7C(sp)
    mov.s $f20, $f0
    lw a0, 0x114(s2)
    jal func_00167510
    addiu a3, zero, 0x3D
    beql v0, zero, L00321FD4
    lwc1 $f1, -0x4C44(gp)
    jal func_00167660
    lw a0, 0x1BC(sp)
    lwc1 $f1, 0x1B8(sp)
    mul.s $f1, $f1, $f0
L00321FD4:
    lwc1 $f0, -0x7E84(gp)
    jal func_0067AFC8
    mul.s $f12, $f0, $f1
    c.le.s $f20, $f0
    bc1t L00322010
    nop
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    b L00322030
    sw v1, 0x1AC(sp)
L00322010:
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
L00322030:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

