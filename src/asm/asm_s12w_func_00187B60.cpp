/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_00188090(void);
extern "C" void func_001880A0(void);
extern "C" void func_001880B0(void);
extern "C" void func_001880D0(void);
extern "C" void func_00188120(void);
extern "C" void func_0018AE20(void);
extern "C" void func_0018B640(void);
extern "C" void func_0018BD00(void);
extern "C" void func_0018F5B0(void);
extern "C" void func_0018FD90(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00201E90(void);
extern "C" void func_00201EA0(void);
#pragma schedule off
extern "C" asm void func_00187B60(void) {
    addiu sp, sp, -0x230
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s1, a0, zero
    sq s0, 0x10(sp)
    addiu a0, sp, 0x210
    daddu a1, s1, zero
    jal func_001835D0
    swc1 $f20, 0x0(sp)
    lbu v0, 0x240(s1)
    beql v0, zero, L00187BC4
    lui v0, 0x85
    mtc1 zero, $f12
    jal func_001880A0
    daddu a0, s1, zero
    addiu a0, sp, 0x130
    jal func_001835B0
    daddu a1, s1, zero
    daddu a0, s1, zero
    jal func_001880D0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00187DF0
    sw v0, 0x13C(sp)
L00187BC4:
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    addiu a0, sp, 0x1E0
    jal func_0016FF70
    addiu a1, sp, 0x210
    addiu a0, sp, 0x120
    jal func_0016DE60
    daddu a1, s1, zero
    lui v0, 0x3F00
    addiu a0, sp, 0x110
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x210
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x120
    jal func_000ED300
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu a1, sp, 0x22C
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x228
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    lw a0, 0x114(s1)
    jal func_00167510
    addiu a3, zero, 0x21
    beql v0, zero, L00187C60
    lwc1 $f20, -0x5124(gp)
    jal func_00167660
    lw a0, 0x22C(sp)
    lwc1 $f1, 0x228(sp)
    mul.s $f20, $f1, $f0
L00187C60:
    addiu a0, sp, 0x100
    addiu a1, sp, 0x1E0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x1D0
    jal func_000ED300
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    daddu s0, zero, zero
    sw v0, 0x10C(sp)
    jal func_001F94C0
    sw v0, 0x19C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    lw a0, 0x478(s1)
    addiu a1, sp, 0x190
    lw t0, -0x4FC4(gp)
    addiu a2, sp, 0x1D0
    jal func_00201EA0
    addiu a3, sp, 0x1C0
    beqz v0, L00187D34
    nop
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x200
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    sw v0, 0xFC(sp)
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    jal func_0018BD00
    sw v0, 0xEC(sp)
    beqz v0, L00187D34
    nop
    lw a1, 0x1B0(sp)
    jal func_0018F5B0
    daddu a0, s1, zero
    beqz v0, L00187D34
    nop
    daddiu s0, zero, 0x1
L00187D34:
    beql s0, zero, L00187D90
    mov.s $f12, $f20
    addiu a0, sp, 0x200
    jal func_001F94F0
    addiu a1, sp, 0x1D0
    lui v0, 0x3F00
    daddu a0, s1, zero
    mtc1 v0, $f1
    jal func_001880A0
    sub.s $f12, $f0, $f1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    jal func_001F9760
    sw v0, 0xDC(sp)
    daddu a0, s1, zero
    jal func_001880D0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00187DCC
    sw v0, 0xDC(sp)
L00187D90:
    jal func_001880A0
    daddu a0, s1, zero
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    sw v0, 0xCC(sp)
    lui v0, 0x3F80
    sw zero, 0xC0(sp)
    sw v0, 0xC4(sp)
    jal func_001880D0
    sw zero, 0xC8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L00187DCC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
L00187DF0:
    lw a0, 0x114(s1)
    addiu a1, sp, 0x224
    addiu a2, sp, 0x220
    jal func_00167510
    addiu a3, zero, 0x22
    beql v0, zero, L00187E1C
    lwc1 $f20, -0x5124(gp)
    jal func_00167660
    lw a0, 0x224(sp)
    lwc1 $f1, 0x220(sp)
    mul.s $f20, $f1, $f0
L00187E1C:
    lbu v0, 0x240(s1)
    beqz v0, L00187E50
    nop
    lwc1 $f1, 0x264(s1)
    lwc1 $f0, -0x7DC0(gp)
    c.lt.s $f1, $f0
    bc1f L00187E50
    nop
    mov.s $f12, $f20
    jal func_00188120
    daddu a0, s1, zero
    b L00187F68
    lbu v1, 0x240(s1)
L00187E50:
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    jal func_001F9760
    sw v0, 0x16C(sp)
    addiu a0, sp, 0xB0
    jal func_0016DE60
    daddu a1, s1, zero
    lwc1 $f12, -0x7EF8(gp)
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0x210
    addiu a0, sp, 0x150
    addiu a1, sp, 0xB0
    jal func_000ED300
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    sw v0, 0xAC(sp)
    mov.s $f12, $f20
    jal func_0016F6D0
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal func_000ED300
    addiu a2, sp, 0x90
    lui v0, 0x85
    lw t1, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x170
    lw a0, 0x478(s1)
    addiu a3, sp, 0x150
    jal func_00201E90
    addiu t0, sp, 0x140
    beql v0, zero, L00187F40
    mov.s $f12, $f20
    addiu a0, sp, 0x180
    jal func_001F94F0
    addiu a1, sp, 0x150
    lwc1 $f1, -0x7EF8(gp)
    daddu a0, s1, zero
    jal func_00188120
    add.s $f12, $f1, $f0
    b L00187F48
    nop
L00187F40:
    jal func_00188120
    daddu a0, s1, zero
L00187F48:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    lbu v1, 0x240(s1)
L00187F68:
    beql v1, zero, L00187F7C
    daddu a0, s1, zero
    addiu v1, zero, 0x1
    b L0018806C
    sb v1, 0x284(s1)
L00187F7C:
    jal func_0018FD90
    nop
    bnez v0, L0018806C
    nop
    lbu v1, 0x284(s1)
    beqz v1, L0018806C
    nop
    jal func_00188090
    daddu a0, s1, zero
    mov.s $f20, $f0
    jal func_0018B640
    daddu a0, s1, zero
    c.lt.s $f20, $f0
    bc1fl L0018806C
    sb zero, 0x284(s1)
    addiu a0, sp, 0x80
    jal func_001880B0
    daddu a1, s1, zero
    addiu a0, sp, 0x70
    addiu a1, s1, 0x290
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    jal func_0018AE20
    sw v0, 0x8C(sp)
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L00188068
    addiu v1, zero, 0x1
    addiu a0, sp, 0x60
    jal func_001880B0
    daddu a1, s1, zero
    addiu a0, sp, 0x50
    jal func_001880B0
    daddu a1, s1, zero
    addiu a0, s1, 0x130
    jal func_001F9300
    addiu a1, sp, 0x60
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L00188038
    mov.s $f12, $f0
L00188038:
    addiu a0, sp, 0x40
    jal func_0016F6E0
    addiu a1, sp, 0x50
    addiu a0, s1, 0x130
    jal func_001F92F0
    addiu a1, sp, 0x40
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    addiu v1, zero, 0x1
L00188068:
    sb v1, 0x284(s1)
L0018806C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x21C(sp)
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

