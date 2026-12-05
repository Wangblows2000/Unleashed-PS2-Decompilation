/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_001640A0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_00170A40(void);
extern "C" void func_001832D0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F94E0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_004A0580(void);
extern "C" void func_005182E0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00497600(void) {
    addiu sp, sp, -0x160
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
    addiu a0, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14C(sp)
    daddu a0, s1, zero
    jal func_001699C0
    addiu a1, sp, 0x140
    lbu v0, 0x1418(s0)
    beqz v0, L004976A8
    nop
    addiu a0, sp, 0x70
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, s0, 0x1420
    lui v0, 0x85
    addiu a1, sp, 0x15C
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x158
    sw v0, 0x7C(sp)
    lw a0, 0x14D8(s0)
    jal func_00167510
    addiu a3, zero, 0x15D
    beql v0, zero, L004976A8
    lwc1 $f20, -0x46FC(gp)
    jal func_00167660
    lw a0, 0x15C(sp)
    lwc1 $f1, 0x158(sp)
    b L004976A8
    mul.s $f20, $f1, $f0
L004976A8:
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x60
    jal func_0016DE60
    daddu a1, s0, zero
    addiu a0, sp, 0x50
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x130
    sw v0, 0x5C(sp)
    addiu a2, s0, 0x13C0
    jal func_000ED2F0
    sw v0, 0x6C(sp)
    lwc1 $f13, 0x128(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x120(sp)
    swc1 $f0, 0x5C(s1)
    lbu v0, 0x1418(s0)
    bnel v0, zero, L00497768
    lwc1 $f21, 0x13F4(s0)
    lwc1 $f24, 0x13F4(s0)
    lwc1 $f23, 0x13FC(s0)
    lwc1 $f21, 0x13F8(s0)
    jal func_001640A0
    daddu a0, s1, zero
    mul.s $f1, $f21, $f0
    daddu a0, s1, zero
    lwc1 $f0, 0x140(sp)
    jal func_001640A0
    mul.s $f22, $f0, $f1
    mul.s $f21, $f23, $f0
    jal func_001640A0
    daddu a0, s1, zero
    mul.s $f15, $f24, $f0
    daddu a0, s0, zero
    lwc1 $f12, 0x64(s1)
    mov.s $f13, $f22
    jal func_004A0580
    mov.s $f14, $f21
    b L00497784
    swc1 $f0, 0x64(s1)
L00497768:
    jal func_001640A0
    daddu a0, s1, zero
    mul.s $f1, $f21, $f0
    lwc1 $f0, 0x140(sp)
    mul.s $f0, $f0, $f1
    sw zero, 0x64(s1)
    mul.s $f0, $f20, $f0
L00497784:
    mtc1 zero, $f4
    lui v0, 0x85
    c.eq.s $f4, $f0
    addiu v0, v0, -0x5D40
    sw zero, 0x110(sp)
    sw v0, 0x11C(sp)
    sw zero, 0x114(sp)
    bc1t L004978A0
    sw zero, 0x118(sp)
    lwc1 $f2, 0x5C(s1)
    lui v0, 0x7C
    lwc1 $f3, 0x3380(v0)
    add.s $f0, $f2, $f0
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    swc1 $f0, 0x5C(s1)
    lui v0, 0x7C
    lwc1 $f0, 0x3380(v0)
    lwc1 $f2, 0x5C(s1)
    mul.s $f0, $f1, $f0
    c.le.s $f2, $f0
    bc1tl L004977F4
    lui v0, 0xC000
    adda.s $f4, $f2
    msub.s $f0, $f1, $f3
    b L00497818
    swc1 $f0, 0x5C(s1)
L004977F4:
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f3
    c.lt.s $f2, $f0
    bc1fl L0049781C
    addiu a0, sp, 0x110
    adda.s $f4, $f2
    madd.s $f0, $f1, $f3
    swc1 $f0, 0x5C(s1)
L00497818:
    addiu a0, sp, 0x110
L0049781C:
    jal func_001F92F0
    addiu a1, s0, 0x13C0
    lui a1, 0x7C
    addiu a0, sp, 0xD0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x7B4C(gp)
    lwc1 $f0, 0x5C(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0xD0
    addiu a0, sp, 0x110
    jal func_001F94E0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0x110
    jal func_001F92E0
    addiu a1, s0, 0x13C0
    addiu a0, sp, 0x110
    jal func_001F92F0
    addiu a1, sp, 0x130
    jal func_001640A0
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x110
    mtc1 v0, $f1
    nop
    div.s $f12, $f1, $f0
    nop
    nop
    jal func_001F94D0
    nop
L004978A0:
    lbu v0, 0x1418(s0)
    bnel v0, zero, L00497904
    lwc1 $f21, 0x13DC(s0)
    lwc1 $f23, 0x13DC(s0)
    lwc1 $f22, 0x13E4(s0)
    lwc1 $f20, 0x13E0(s0)
    jal func_001640A0
    daddu a0, s1, zero
    mul.s $f1, $f20, $f0
    daddu a0, s1, zero
    lwc1 $f0, 0x144(sp)
    jal func_001640A0
    mul.s $f21, $f0, $f1
    mul.s $f20, $f22, $f0
    jal func_001640A0
    daddu a0, s1, zero
    mul.s $f15, $f23, $f0
    daddu a0, s0, zero
    lwc1 $f12, 0x68(s1)
    mov.s $f13, $f21
    jal func_004A0580
    mov.s $f14, $f20
    swc1 $f0, 0x68(s1)
    b L00497920
    mov.s $f21, $f0
L00497904:
    jal func_001640A0
    daddu a0, s1, zero
    mul.s $f1, $f21, $f0
    lwc1 $f0, 0x144(sp)
    mul.s $f0, $f0, $f1
    sw zero, 0x68(s1)
    mul.s $f21, $f20, $f0
L00497920:
    lwc1 $f2, 0x134(sp)
    lwc1 $f3, 0x13F0(s0)
    lwc1 $f0, 0x13E8(s0)
    add.s $f1, $f2, $f21
    add.s $f0, $f0, $f3
    c.le.s $f1, $f0
    bc1t L00497948
    lwc1 $f4, 0x13EC(s0)
    b L0049795C
    sub.s $f21, $f0, $f2
L00497948:
    add.s $f0, $f4, $f3
    c.lt.s $f1, $f0
    bc1fl L00497960
    lwc1 $f20, 0x118(sp)
    sub.s $f21, $f0, $f2
L0049795C:
    lwc1 $f20, 0x118(sp)
L00497960:
    jal func_001640A0
    daddu a0, s1, zero
    nop
    nop
    div.s $f1, $f21, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lw a0, -0x52C4(gp)
    sw v0, 0xCC(sp)
    lwc1 $f0, 0x110(sp)
    swc1 $f20, 0xC8(sp)
    swc1 $f1, 0xC4(sp)
    swc1 $f0, 0xC0(sp)
    lw t9, 0x0(a0)
    lw t9, 0x30(t9)
    jalr ra, t9
    nop
    addiu a1, v0, 0x100
    jal func_005182E0
    addiu a0, sp, 0x80
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, sp, 0xC0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    ld ra, 0x40(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

