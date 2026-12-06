/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218A70(void);
extern "C" void func_002190B0(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_003B2060(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DB70(void);
extern "C" void func_00681890(void);
extern "C" asm void func_003AE770(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal LoadNcpFilesFromArchive
    lw a0, 0xC(a0)
    lui v0, 0x88
    lw v0, -0x83C(v0)
    bnel v0, zero, L_003AE7C4
    lw a0, 0xC(s1)
    lw a0, 0xC(s1)
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0xCB8
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s1, 0x1C4
    b L_003AE7E0
    addiu a0, s1, 0x1C4
L_003AE7C4:
    lui a1, 0x7F
    jal func_00222FE0
    addiu a1, a1, 0xCC8
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s1, 0x1C4
    addiu a0, s1, 0x1C4
L_003AE7E0:
    jal func_00216F00
    nop
    jal func_00217140
    addiu a0, s1, 0x1C4
    jal func_00217220
    addiu a0, s1, 0x1C4
    lui v0, 0x88
    lw v0, -0x83C(v0)
    beqz v0, L_003AE8F0
    nop
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    beqz v0, L_003AE8F0
    nop
    lui a1, 0x76
    addiu a0, sp, 0x40
    addiu a1, a1, 0x1770
    addiu v1, zero, 0x5
L_003AE838:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L_003AE838
    nop
    b L_003AE8D8
    daddu s0, zero, zero
L_003AE85C:
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    lui a2, 0x7F
    dsra32 v0, v0, 24
    addiu a0, s1, 0x1C4
    addiu a3, v0, -0x1
    daddu a1, s2, zero
    jal func_00218A70
    addiu a2, a2, 0xCD8
    lui a1, 0x7F
    daddu a0, s2, zero
    jal func_00681890
    addiu a1, a1, 0xC88
    bnel v0, zero, L_003AE8D8
    addiu s0, s0, 0x1
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    lui a2, 0x7F
    dsra32 v0, v0, 24
    daddu a1, s2, zero
    addiu a3, v0, -0x1
    addiu a0, s1, 0x1C4
    jal func_00218A70
    addiu a2, a2, 0xCE8
    addiu s0, s0, 0x1
L_003AE8D8:
    sll v0, s0, 2
    addu v0, v0, sp
    addiu v0, v0, 0x40
    lw s2, 0x0(v0)
    bnez s2, L_003AE85C
    nop
L_003AE8F0:
    lui v0, 0x88
    lw v0, -0x83C(v0)
    bnel v0, zero, L_003AE9F4
    daddu a0, s1, zero
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x68
    addiu a1, s1, 0x1C4
    addiu a2, a2, 0xCF8
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    jal func_002178B0
    addiu a1, a1, 0xCF8
    daddu s0, zero, zero
L_003AE94C:
    lui a1, 0x7F
    addiu a0, sp, 0x70
    jal func_000DCC90
    addiu a1, a1, 0xD08
    addiu v0, s0, 0x31
    addiu a0, sp, 0x70
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L_003AE984
    addiu a2, sp, 0x71
    lw a2, 0x78(sp)
L_003AE984:
    lui a3, 0x7F
    addiu a0, sp, 0x60
    addiu a1, s1, 0x1C4
    addiu a3, a3, -0x58
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L_003AE9C8
    addiu a1, sp, 0x71
    lw a1, 0x78(sp)
L_003AE9C8:
    jal func_002178B0
    addiu a0, s1, 0x1C4
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
    sltiu v1, s0, 0x3
    bnez v1, L_003AE94C
    nop
    b L_003AEA10
    ld ra, 0x30(sp)
L_003AE9F4:
    jal func_003B2060
    nop
    lwc1 $f12, -0x6308(gp)
    lwc1 $f13, -0x6304(gp)
    jal func_002190B0
    addiu a0, s1, 0x1C4
    ld ra, 0x30(sp)
L_003AEA10:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
