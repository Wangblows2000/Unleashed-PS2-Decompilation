/* ASM FALLBACK: C attempts did not reproduce the original (out-param slots and branch-likely layout) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E2C0(void);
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
extern "C" asm void func_00360A50(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    jal func_00360EB0
    daddu a0, s3, zero
    jal func_00182E50
    daddu a0, s2, zero
    beql v0, zero, L00360BC4
    lbu v0, 0x78(s3)
    jal func_001871F0
    daddu a0, s2, zero
    jal func_00185C20
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0xAC(t9)
    jalr ra, t9
    addiu a1, zero, 0x3
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0xF
    beql v0, zero, L00360AFC
    daddu a0, s2, zero
    lui a1, 0x7F
    addiu a0, sp, 0xA8
    jal func_000DCC90
    addiu a1, a1, -0x52C0
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s2, zero
L00360AFC:
    jal func_001856C0
    addiu a1, zero, 0xF
    lui a1, 0x7F
    andi s1, v0, 0xFF
    addiu a0, sp, 0x98
    jal func_000DCC90
    addiu a1, a1, -0x52B0
    addiu a0, s3, 0x28
    jal func_001761D0
    addiu a1, sp, 0x98
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00360B58
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s1, 0x4(v0)
    lw a0, 0x0(s0)
L00360B58:
    beqz a0, L00360B70
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00360B70:
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    lw t9, 0x0(s3)
    lw t9, 0x38(t9)
    jalr ra, t9
    daddu a0, s3, zero
    bnel v0, zero, L00360CE8
    ld ra, 0x50(sp)
    lw a1, -0x6468(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s2, zero
    jal func_0016E760
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00360CE4
    nop
    lbu v0, 0x78(s3)
L00360BC4:
    bnel v0, zero, L00360CD4
    lw t9, 0x0(s2)
    lwc1 $f1, 0x68(s3)
    lwc1 $f0, 0x74(s3)
    c.lt.s $f1, $f0
    bc1tl L00360BFC
    addiu a0, sp, 0x70
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    addiu a0, sp, 0x70
L00360BFC:
    jal func_00183250
    daddu a1, s2, zero
    addiu a0, sp, 0x60
    jal func_001835D0
    daddu a1, s2, zero
    addiu a0, sp, 0x70
    jal func_001F9300
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a1, sp, 0xB8
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0xB4
    sw v0, 0x6C(sp)
    mov.s $f20, $f0
    sw v0, 0x7C(sp)
    lw a0, 0x114(s2)
    jal func_00167510
    addiu a3, zero, 0x1C
    beql v0, zero, L00360C64
    lwc1 $f0, -0x4BC0(gp)
    jal func_00167660
    lw a0, 0xB8(sp)
    lwc1 $f1, 0xB4(sp)
    b L00360C64
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x4BC0(gp)
L00360C64:
    c.lt.s $f20, $f0
    bc1f L00360CE4
    nop
    jal func_00189340
    daddu a0, s2, zero
    beqz v0, L00360CE4
    nop
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    lbu v0, 0x79(s3)
    beql v0, zero, L00360CBC
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_0016E2C0
    addiu a1, zero, 0x89
    b L00360CC8
    addiu v1, zero, 0x1
    daddu a0, s2, zero
L00360CBC:
    jal func_0016E2C0
    addiu a1, zero, 0x86
    addiu v1, zero, 0x1
L00360CC8:
    b L00360CE4
    sb v1, 0x78(s3)
    lw t9, 0x0(s2)
L00360CD4:
    daddu a1, s3, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00360CE4:
    ld ra, 0x50(sp)
L00360CE8:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

