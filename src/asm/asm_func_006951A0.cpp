/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001832D0(void);
extern "C" void func_001859B0(void);
extern "C" void func_00188860(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F9760(void);
extern "C" void func_006959A0(void);
#pragma schedule off
extern "C" asm void func_006951A0(void) {
    addiu sp, sp, -0x100
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lwc1 $f1, 0xA0(s1)
    lwc1 $f0, 0xA4(s1)
    c.lt.s $f1, $f0
    bc1t L00695474
    daddu s0, v0, zero
    addiu a0, sp, 0xD0
    jal func_0016DE60
    daddu a1, s0, zero
    lbu v0, 0xE1(s1)
    beql v0, zero, L00695368
    daddu a0, s1, zero
    lwc1 $f21, 0xA4(s1)
    jal func_00164080
    daddu a0, s1, zero
    lwc1 $f20, 0xA8(s1)
    c.le.s $f21, $f20
    bc1f L006952B8
    sub.s $f22, $f0, $f21
    jal func_00164080
    daddu a0, s1, zero
    c.lt.s $f20, $f0
    bc1fl L006952BC
    lbu v0, 0xE0(s1)
    lwc1 $f0, 0xA4(s1)
    daddu a0, s1, zero
    jal func_00164080
    sub.s $f20, $f20, $f0
    lwc1 $f1, 0xA8(s1)
    addiu a0, sp, 0xB0
    mov.s $f12, $f20
    addiu a1, s1, 0xB0
    jal func_0016F6D0
    sub.s $f20, $f0, $f1
    addiu a0, sp, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xB0
    mov.s $f12, $f20
    jal func_0016F6D0
    sw v0, 0xBC(sp)
    addiu a0, sp, 0xD0
    jal func_001F92F0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xC0
    mov.s $f12, $f22
    jal func_0016F6D0
    sw v0, 0xAC(sp)
    addiu a0, sp, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    b L00695448
    sb zero, 0xE0(s1)
L006952B8:
    lbu v0, 0xE0(s1)
L006952BC:
    beql v0, zero, L00695318
    addiu a0, sp, 0x60
    addiu a0, sp, 0x80
    addiu a1, s1, 0xB0
    jal func_0016F6D0
    mov.s $f12, $f22
    addiu a0, sp, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xC0
    mov.s $f12, $f22
    jal func_0016F6D0
    sw v0, 0x8C(sp)
    addiu a0, sp, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00695448
    sw v0, 0x7C(sp)
L00695318:
    addiu a1, s1, 0xB0
    jal func_0016F6D0
    mov.s $f12, $f22
    addiu a0, sp, 0xD0
    jal func_001F92F0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xC0
    mov.s $f12, $f22
    jal func_0016F6D0
    sw v0, 0x6C(sp)
    addiu a0, sp, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00695448
    sw v0, 0x5C(sp)
L00695368:
    jal func_00164080
    nop
    lwc1 $f1, 0xA4(s1)
    addiu a0, sp, 0x40
    addiu a1, s1, 0xD0
    jal func_0016F6D0
    sub.s $f12, $f0, $f1
    addiu a0, sp, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x40
    lui v0, 0x8B
    lui v1, 0x85
    lwc1 $f0, 0x40C0(v0)
    addiu v1, v1, -0x5D40
    mtc1 zero, $f1
    nop
    c.eq.s $f0, $f1
    bc1f L006953DC
    sw v1, 0x4C(sp)
    lui v0, 0x8B
    lwc1 $f0, 0x40C4(v0)
    c.eq.s $f0, $f1
    bc1f L006953DC
    nop
    lui v0, 0x8B
    lwc1 $f0, 0x40C8(v0)
    c.eq.s $f0, $f1
    bc1t L006953EC
    nop
L006953DC:
    lui a1, 0x8B
    daddu a0, s0, zero
    jal func_00188860
    addiu a1, a1, 0x40C0
L006953EC:
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xD0
    jal func_001F9760
    sw v0, 0xCC(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0xC0
    lwc1 $f1, 0xC4(sp)
    lwc1 $f0, -0x7CE4(gp)
    abs.s $f1, $f1
    c.lt.s $f1, $f0
    bc1fl L00695434
    daddu a0, s1, zero
    daddu a0, s0, zero
    jal func_001859B0
    addiu a1, sp, 0xC0
    daddu a0, s1, zero
L00695434:
    jal func_006959A0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L00695448:
    daddu a0, s0, zero
    jal func_0016DE50
    addiu a1, sp, 0xD0
    lui a1, 0x7C
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L006954F4
    sw v0, 0xDC(sp)
L00695474:
    lw a1, -0x568C(gp)
    jal func_000DCC90
    addiu a0, sp, 0xF0
    daddu a1, s1, zero
    addiu a0, sp, 0xE8
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xF0
    lw s0, 0xEC(sp)
    beql s0, zero, L006954E4
    addiu a0, sp, 0xF0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L006954E0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L006954E0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L006954E0:
    addiu a0, sp, 0xF0
L006954E4:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00695504
    ld ra, 0x30(sp)
L006954F4:
    jal func_00164080
    daddu a0, s1, zero
    swc1 $f0, 0xA4(s1)
    ld ra, 0x30(sp)
L00695504:
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

