/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E370(void);
extern "C" void func_0016E450(void);
extern "C" void func_0016E760(void);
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
extern "C" asm void func_003DCCE0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s1, v0, zero
    lbu v0, 0x78(s2)
    beql v0, zero, L003DCD5C
    daddu a0, s2, zero
    jal func_0016E450
    daddu a0, s1, zero
    lui v0, 0x4270
    mtc1 v0, $f1
    nop
    div.s $f2, $f0, $f1
    lwc1 $f1, 0x74(s2)
    lwc1 $f0, -0x7EC0(gp)
    div.s $f12, $f2, $f1
    nop
    nop
    c.lt.s $f12, $f0
    bc1fl L003DCD4C
    daddu a0, s1, zero
    mov.s $f12, $f0
    daddu a0, s1, zero
L003DCD4C:
    jal func_0016E370
    nop
    sb zero, 0x78(s2)
    daddu a0, s2, zero
L003DCD5C:
    jal func_00360EB0
    nop
    jal func_00182E50
    daddu a0, s1, zero
    beql v0, zero, L003DCE8C
    lwc1 $f1, 0x68(s2)
    jal func_001871F0
    daddu a0, s1, zero
    jal func_00185C20
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0xAC(t9)
    jalr ra, t9
    addiu a1, zero, 0x3
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0xF
    beql v0, zero, L003DCDE0
    daddu a0, s1, zero
    lui a1, 0x7F
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu a1, a1, 0x4728
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s1, zero
L003DCDE0:
    jal func_001856C0
    addiu a1, zero, 0xF
    lui a1, 0x7F
    andi s0, v0, 0xFF
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, 0x4738
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x90
    addiu s2, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L003DCE3C
    lw a0, 0x0(s2)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s0, 0x4(v0)
    lw a0, 0x0(s2)
L003DCE3C:
    beqz a0, L003DCE54
    sw v0, 0x0(s2)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L003DCE54:
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x60B4(gp)
    jal func_000DCC90
    addiu a0, sp, 0x80
    daddu a0, s1, zero
    jal func_0016E760
    addiu a1, sp, 0x80
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003DCFBC
    ld ra, 0x30(sp)
L003DCE8C:
    lwc1 $f0, 0x74(s2)
    c.lt.s $f1, $f0
    bc1tl L003DCEC4
    lwc1 $f1, 0x68(s2)
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x47
    lwc1 $f1, 0x68(s2)
L003DCEC4:
    lui v1, 0x3F00
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L003DCFB8
    nop
    addiu a0, sp, 0x50
    jal func_00183250
    daddu a1, s1, zero
    addiu a0, sp, 0x40
    jal func_001835D0
    daddu a1, s1, zero
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x40
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L003DCF18
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L003DCF18:
    andi a0, v1, 0xFF
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    beqz a0, L003DCFB8
    sw v1, 0x5C(sp)
    jal func_00189340
    daddu a0, s1, zero
    beqz v0, L003DCFB8
    nop
    lw a1, -0x60B8(gp)
    jal func_000DCC90
    addiu a0, sp, 0x70
    daddu a1, s2, zero
    addiu a0, sp, 0x68
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x70
    lw s0, 0x6C(sp)
    beql s0, zero, L003DCFB0
    addiu a0, sp, 0x70
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003DCFAC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003DCFAC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003DCFAC:
    addiu a0, sp, 0x70
L003DCFB0:
    jal func_000D2760
    addiu a1, zero, -0x1
L003DCFB8:
    ld ra, 0x30(sp)
L003DCFBC:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

