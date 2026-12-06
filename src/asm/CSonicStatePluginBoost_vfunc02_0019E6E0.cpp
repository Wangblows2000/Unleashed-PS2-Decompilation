/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E1DB0(void);
extern "C" void func_001659E0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016E820(void);
extern "C" void func_0017F480(void);
extern "C" void func_00184230(void);
extern "C" void func_001856C0(void);
extern "C" void func_0019EB00(void);
extern "C" void CSonicStatePluginBoost_EndBoost(void);
extern "C" void func_0019EEA0(void);
extern "C" void func_001D9D30(void);
extern "C" void func_001D9DF0(void);
extern "C" void func_001D9E40(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CSonicStatePluginBoost_vfunc02(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    lwc1 $f1, 0x20(s2)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L0019E7A4
    daddu s1, v0, zero
    jal func_0017F480
    daddu a0, s1, zero
    lwc1 $f2, 0x20(s2)
    mtc1 zero, $f1
    nop
    sub.s $f0, $f2, $f0
    c.le.s $f0, $f1
    bc1f L0019E7A4
    swc1 $f0, 0x20(s2)
    lw v1, 0xD0(s1)
    lw v0, -0x52B0(gp)
    bnez v0, L0019E798
    lw s0, 0x120(v1)
    lb v0, -0x533C(gp)
    bnez v0, L0019E78C
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1C0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0019E78C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0019E798:
    lw a0, -0x52B0(gp)
    jal func_000E1DB0
    daddu a1, s0, zero
L0019E7A4:
    lbu v0, 0x14(s2)
    beql v0, zero, L0019E844
    lw a0, 0x114(s1)
    jal CSonicStatePluginBoost_EndBoost
    daddu a0, s2, zero
    jal func_0019EB00
    daddu a0, s2, zero
    jal func_0017F480
    daddu a0, s1, zero
    lwc1 $f1, 0x18(s2)
    daddu a0, s1, zero
    add.s $f0, $f1, $f0
    jal func_001D9E40
    swc1 $f0, 0x18(s2)
    lw a0, 0x114(s1)
    addiu a1, sp, 0xBC
    addiu a2, sp, 0xB8
    jal func_00167510
    addiu a3, zero, 0xBF
    beql v0, zero, L0019E808
    lwc1 $f1, -0x50E0(gp)
    jal func_00167660
    lw a0, 0xBC(sp)
    lwc1 $f1, 0xB8(sp)
    mul.s $f1, $f1, $f0
L0019E808:
    lwc1 $f0, 0x18(s2)
    c.le.s $f0, $f1
    bc1tl L0019EA1C
    addiu v0, zero, 0x1
    lwc1 $f1, 0x1C(s2)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1fl L0019EA1C
    daddu v0, zero, zero
    jal func_0019EEA0
    daddu a0, s2, zero
    daddu v0, zero, zero
    b L0019EA1C
    nop
L0019E844:
    addiu a1, sp, 0xB4
    addiu a2, sp, 0xB0
    jal func_00167510
    addiu a3, zero, 0xB0
    beql v0, zero, L0019E86C
    lwc1 $f20, -0x50E0(gp)
    jal func_00167660
    lw a0, 0xB4(sp)
    lwc1 $f1, 0xB0(sp)
    mul.s $f20, $f1, $f0
L0019E86C:
    jal func_0017F480
    daddu a0, s1, zero
    mul.s $f12, $f20, $f0
    jal func_001D9D30
    daddu a0, s1, zero
    jal func_001D9DF0
    daddu a0, s1, zero
    beql v0, zero, L0019E8A4
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    daddu a0, s2, zero
    jal func_0019EEA0
    sb v0, 0x14(s2)
    daddu a0, s1, zero
L0019E8A4:
    jal func_001856C0
    addiu a1, zero, 0x53
    bnel v0, zero, L0019E908
    daddu a0, s1, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0xAC
    addiu a2, sp, 0xA8
    jal func_00167510
    addiu a3, zero, 0xBE
    beql v0, zero, L0019E8E0
    lwc1 $f20, -0x50E0(gp)
    jal func_00167660
    lw a0, 0xAC(sp)
    lwc1 $f1, 0xA8(sp)
    mul.s $f20, $f1, $f0
L0019E8E0:
    jal func_00184230
    daddu a0, s1, zero
    c.lt.s $f0, $f20
    bc1f L0019E904
    nop
    addiu v0, zero, 0x1
    daddu a0, s2, zero
    jal func_0019EEA0
    sb v0, 0x14(s2)
L0019E904:
    daddu a0, s1, zero
L0019E908:
    jal func_001856C0
    addiu a1, zero, 0x53
    bnel v0, zero, L0019E9F8
    daddu a0, s1, zero
    jal func_0016E820
    daddu a0, s1, zero
    lw a1, -0x723C(gp)
    daddu s0, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x98
    daddu a0, s0, zero
    jal func_001659E0
    addiu a1, sp, 0x98
    andi s3, v0, 0xFF
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    bnel s3, zero, L0019E9E8
    addiu v0, zero, 0x1
    lw a1, -0x7230(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s0, zero
    jal func_001659E0
    addiu a1, sp, 0x88
    andi s3, v0, 0xFF
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    bnez s3, L0019E9E4
    nop
    lw a1, -0x7234(gp)
    jal func_000DCC90
    addiu a0, sp, 0x78
    daddu a0, s0, zero
    jal func_001659E0
    addiu a1, sp, 0x78
    andi s3, v0, 0xFF
    addiu a0, sp, 0x78
    jal func_000D2760
    addiu a1, zero, -0x1
    bnez s3, L0019E9E4
    nop
    lw a1, -0x7238(gp)
    jal func_000DCC90
    addiu a0, sp, 0x68
    daddu a0, s0, zero
    jal func_001659E0
    addiu a1, sp, 0x68
    andi s0, v0, 0xFF
    addiu a0, sp, 0x68
    jal func_000D2760
    addiu a1, zero, -0x1
    beqz s0, L0019E9F4
    nop
L0019E9E4:
    addiu v0, zero, 0x1
L0019E9E8:
    daddu a0, s2, zero
    jal func_0019EEA0
    sb v0, 0x14(s2)
L0019E9F4:
    daddu a0, s1, zero
L0019E9F8:
    jal func_001856C0
    addiu a1, zero, 0x15
    beqz v0, L0019EA18
    nop
    jal func_0019EEA0
    daddu a0, s2, zero
    b L0019EA1C
    daddu v0, zero, zero
L0019EA18:
    addiu v0, zero, 0x1
L0019EA1C:
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on
/* CSonicStatePluginBoost_vfunc02 was func_0019E6E0 (address 0x0019E6E0); evidence: analysis/naming/names.csv */
