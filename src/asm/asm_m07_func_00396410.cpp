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
extern "C" asm void func_00396410(void) {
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
    beql v0, zero, L00396584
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
    beql v0, zero, L003964BC
    daddu a0, s2, zero
    lui a1, 0x7F
    addiu a0, sp, 0xA8
    jal func_000DCC90
    addiu a1, a1, -0x9E0
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s2, zero
L003964BC:
    jal func_001856C0
    addiu a1, zero, 0xF
    lui a1, 0x7F
    andi s1, v0, 0xFF
    addiu a0, sp, 0x98
    jal func_000DCC90
    addiu a1, a1, -0x9D0
    addiu a0, s3, 0x28
    jal func_001761D0
    addiu a1, sp, 0x98
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00396518
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    sb s1, 0x4(v0)
    lw a0, 0x0(s0)
L00396518:
    beqz a0, L00396530
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00396530:
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    lw t9, 0x0(s3)
    lw t9, 0x38(t9)
    jalr ra, t9
    daddu a0, s3, zero
    bnel v0, zero, L00396698
    ld ra, 0x50(sp)
    lw a1, -0x63B0(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s2, zero
    jal func_0016E760
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    b L00396694
    nop
    lbu v0, 0x78(s3)
L00396584:
    bnel v0, zero, L00396684
    lw t9, 0x0(s2)
    lwc1 $f1, 0x68(s3)
    lwc1 $f0, 0x74(s3)
    c.lt.s $f1, $f0
    bc1tl L003965BC
    addiu a0, sp, 0x70
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    addiu a0, sp, 0x70
L003965BC:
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
    beql v0, zero, L00396624
    lwc1 $f0, -0x4B48(gp)
    jal func_00167660
    lw a0, 0xB8(sp)
    lwc1 $f1, 0xB4(sp)
    b L00396624
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x4B48(gp)
L00396624:
    c.lt.s $f20, $f0
    bc1f L00396694
    nop
    jal func_00189340
    daddu a0, s2, zero
    beqz v0, L00396694
    nop
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    daddu a0, s2, zero
    jal func_0016E2C0
    addiu a1, zero, 0x5
    addiu v0, zero, 0x1
    daddu a0, s2, zero
    sb v0, 0x78(s3)
    jal func_001856E0
    addiu a1, zero, 0x47
    b L00396694
    nop
    lw t9, 0x0(s2)
L00396684:
    daddu a1, s3, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00396694:
    ld ra, 0x50(sp)
L00396698:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

