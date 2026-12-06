/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00184230(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_00189010(void);
extern "C" void func_00189030(void);
extern "C" void func_00189070(void);
extern "C" void func_0018B670(void);
extern "C" void func_0018BCE0(void);
extern "C" void func_001F9300(void);
extern char D_0084A2C0[];
extern "C" asm void CPlayerSpeedPosturePluginOnWater_vfunc00(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_00184230
    daddu a0, s0, zero
    mov.s $f22, $f0
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beql v0, zero, L_002E0B68
    lw a0, 0x114(s0)
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L_002E0C30
    mov.s $f21, $f20
L_002E0B68:
    addiu a1, sp, 0xCC
    addiu a2, sp, 0xC8
    jal func_00167510
    addiu a3, zero, 0x54
    beql v0, zero, L_002E0B90
    lwc1 $f21, -0x4CCC(gp)
    jal func_00167660
    lw a0, 0xCC(sp)
    lwc1 $f1, 0xC8(sp)
    mul.s $f21, $f1, $f0
L_002E0B90:
    lw a0, 0x114(s0)
    addiu a1, sp, 0xC4
    addiu a2, sp, 0xC0
    jal func_00167510
    addiu a3, zero, 0x55
    beql v0, zero, L_002E0BBC
    lwc1 $f20, -0x4CCC(gp)
    jal func_00167660
    lw a0, 0xC4(sp)
    lwc1 $f1, 0xC0(sp)
    mul.s $f20, $f1, $f0
L_002E0BBC:
    lw a0, 0x114(s0)
    addiu a1, sp, 0xBC
    addiu a2, sp, 0xB8
    jal func_00167510
    addiu a3, zero, 0x54
    beql v0, zero, L_002E0BE8
    lwc1 $f0, -0x4CCC(gp)
    jal func_00167660
    lw a0, 0xBC(sp)
    lwc1 $f1, 0xB8(sp)
    mul.s $f0, $f1, $f0
L_002E0BE8:
    sub.s $f1, $f22, $f21
    lui v0, 0x3F80
    sub.s $f0, $f20, $f0
    div.s $f0, $f1, $f0
    nop
    mtc1 v0, $f20
    nop
    c.lt.s $f20, $f0
    bc1f L_002E0C14
    nop
    mov.s $f0, $f20
L_002E0C14:
    mtc1 zero, $f21
    nop
    c.le.s $f21, $f0
    bc1tl L_002E0C30
    mov.s $f21, $f0
    b L_002E0C30
    nop
L_002E0C30:
    addiu a0, sp, 0x90
    jal func_00183250
    daddu a1, s0, zero
    sub.s $f1, $f20, $f21
    daddu a0, s0, zero
    addiu a1, sp, 0x90
    lwc1 $f0, 0x94(sp)
    mul.s $f0, $f0, $f1
    jal func_001832D0
    swc1 $f0, 0x94(sp)
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    jal func_0018B670
    sw v0, 0x9C(sp)
    mov.s $f21, $f0
    jal func_00189030
    daddu a0, s0, zero
    c.lt.s $f21, $f0
    bc1f L_002E0C88
    nop
    mov.s $f0, $f21
L_002E0C88:
    sub.s $f21, $f21, $f0
    addiu a0, sp, 0x80
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x60
    jal func_00189010
    daddu a1, s0, zero
    addiu a0, sp, 0x70
    jal func_0016FF70
    addiu a1, sp, 0x60
    mtc1 zero, $f0
    lui v0, 0x85
    c.le.s $f21, $f0
    addiu v0, v0, -0x5D40
    bc1t L_002E0CE8
    sw v0, 0x6C(sp)
    addiu a0, sp, 0x80
    jal func_001F9300
    addiu a1, sp, 0x70
    c.lt.s $f0, $f20
    bc1f L_002E0CE8
    nop
    jal func_0018BCE0
    daddu a0, s0, zero
L_002E0CE8:
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x7C(sp)
    jal func_00183250
    sw v0, 0x8C(sp)
    lwc1 $f1, 0x54(sp)
    lui v0, 0xC120
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L_002E0D24
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L_002E0D24:
    andi v1, v0, 0xFF
    la v0, D_0084A2C0
    beqz v1, L_002E0D68
    sw v0, 0x5C(sp)
    lui a1, 0x7D
    addiu a0, sp, 0xA8
    jal func_000DCC90
    addiu a1, a1, -0xA8
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
L_002E0D68:
    daddu a0, s0, zero
    jal func_001856D0
    addiu a1, zero, 0x11
    jal func_00189030
    daddu a0, s0, zero
    swc1 $f0, 0x18(s1)
    addiu a0, sp, 0x40
    jal func_00189010
    daddu a1, s0, zero
    daddu a0, s0, zero
    jal func_00189070
    addiu a1, sp, 0x40
    la v1, D_0084A2C0
    sw v1, 0x4C(sp)
    sw zero, 0x14(s1)
    ld ra, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
/* CPlayerSpeedPosturePluginOnWater_vfunc00 was func_002E0B10 (address 0x002E0B10); evidence: analysis/naming/names.csv */
