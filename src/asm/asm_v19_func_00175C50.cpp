/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_001761D0(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001835D0(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00185C20(void);
extern "C" void func_001871F0(void);
extern "C" void func_00189340(void);
extern "C" void func_001F9300(void);
extern "C" void func_00360EB0(void);
#pragma schedule off
extern "C" asm void func_00175C50(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    jal func_00360EB0
    daddu a0, s1, zero
    lwc1 $f1, 0x68(s1)
    lwc1 $f0, -0x7DE0(gp)
    c.lt.s $f1, $f0
    bc1tl L00175E24
    lwc1 $f1, 0x68(s1)
    jal func_00182E50
    daddu a0, s0, zero
    beqz v0, L00175E20
    nop
    jal func_001871F0
    daddu a0, s0, zero
    jal func_00185C20
    daddu a0, s0, zero
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0xAC(t9)
    jalr ra, t9
    addiu a1, zero, 0x3
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0xF
    beql v0, zero, L00175D08
    daddu a0, s0, zero
    lui a1, 0x7B
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu a1, a1, -0x1928
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s0, zero
L00175D08:
    jal func_001856C0
    addiu a1, zero, 0xF
    lui a1, 0x7B
    andi s2, v0, 0xFF
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, -0x1918
    addiu a0, s1, 0x28
    jal func_001761D0
    addiu a1, sp, 0x90
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00175D64
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s2, 0x4(v0)
    lw a0, 0x0(s0)
L00175D64:
    beqz a0, L00175D7C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00175D7C:
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lw t9, 0x0(s1)
    lw t9, 0x38(t9)
    jalr ra, t9
    daddu a0, s1, zero
    bnel v0, zero, L00175F94
    ld ra, 0x30(sp)
    lw a1, -0x7428(gp)
    jal func_000DCC90
    addiu a0, sp, 0x80
    daddu a1, s1, zero
    addiu a0, sp, 0x78
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x80
    lw s0, 0x7C(sp)
    beql s0, zero, L00175E10
    addiu a0, sp, 0x80
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00175E0C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00175E0C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00175E0C:
    addiu a0, sp, 0x80
L00175E10:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00175F90
    nop
L00175E20:
    lwc1 $f1, 0x68(s1)
L00175E24:
    lwc1 $f0, 0x74(s1)
    c.lt.s $f1, $f0
    bc1tl L00175E5C
    lwc1 $f1, 0x68(s1)
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x47
    lwc1 $f1, 0x68(s1)
L00175E5C:
    lwc1 $f0, 0x74(s1)
    c.lt.s $f1, $f0
    bc1tl L00175E9C
    lwc1 $f1, 0x68(s1)
    jal func_00189340
    daddu a0, s0, zero
    beqz v0, L00175E98
    nop
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a1, s1, zero
    bnez v0, L00175F90
    nop
L00175E98:
    lwc1 $f1, 0x68(s1)
L00175E9C:
    lui v1, 0x3F00
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L00175F90
    nop
    addiu a0, sp, 0x50
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x40
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x40
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L00175EF0
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00175EF0:
    andi a0, v1, 0xFF
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    beqz a0, L00175F90
    sw v1, 0x5C(sp)
    jal func_00189340
    daddu a0, s0, zero
    beqz v0, L00175F90
    nop
    lw a1, -0x7424(gp)
    jal func_000DCC90
    addiu a0, sp, 0x68
    daddu a1, s1, zero
    addiu a0, sp, 0x60
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x68
    lw s0, 0x64(sp)
    beql s0, zero, L00175F88
    addiu a0, sp, 0x68
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00175F84
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00175F84
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00175F84:
    addiu a0, sp, 0x68
L00175F88:
    jal func_000D2760
    addiu a1, zero, -0x1
L00175F90:
    ld ra, 0x30(sp)
L00175F94:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

