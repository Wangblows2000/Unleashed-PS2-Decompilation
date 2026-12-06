/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D61D0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D91A0(void);
extern "C" void func_000E8590(void);
extern "C" void func_000E8710(void);
extern "C" void func_000E9A80(void);
extern "C" void func_000EA220(void);
extern "C" void func_000EA2A0(void);
extern "C" void func_000EA350(void);
extern "C" void func_000F1CC0(void);
extern "C" void func_001EC990(void);
extern "C" void func_001ECE10(void);
extern "C" void func_001ED930(void);
extern "C" void func_001EE070(void);
extern "C" void func_001FF310(void);
extern "C" void func_00222DC0(void);
extern "C" void func_002A67A0(void);
extern "C" void func_0033CE50(void);
extern "C" void SharedPtr_ConstructFromRawPtr_B(void);
extern "C" void func_0033EE20(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365170(void);
extern "C" void func_00365180(void);
extern "C" void func_00365470(void);
extern "C" void func_0036BAB0(void);
extern "C" void CsdDisp_Construct(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E620(void);
extern "C" void func_0040E640(void);
#pragma schedule off
extern "C" asm void MAdventure_vfunc00(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    addiu a0, zero, 0x6
    sq s1, 0x10(sp)
    jal func_000D61D0
    sq s0, 0x0(sp)
    daddu a0, s4, zero
    jal func_000D91A0
    addiu a1, zero, 0x1E
    lui v1, 0x88
    lui v0, 0x88
    lw v1, -0x3CCC(v1)
    addiu a0, zero, 0x410
    jal func_000D6BD0
    sw v1, -0x3CD4(v0)
    beql v0, zero, L0033E8B8
    sw v0, 0x38(s4)
    daddu a0, v0, zero
    jal func_0033CE50
    daddu a1, s4, zero
    sw v0, 0x38(s4)
L0033E8B8:
    addiu a0, zero, 0x14
    lui v0, 0x88
    lw v1, -0x3CCC(v0)
    lui v0, 0x88
    jal func_000D6BD0
    sw v1, -0x3CD4(v0)
    beql v0, zero, L0033E8F0
    sw v0, 0x3C(s4)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
    sw zero, 0xC(v0)
    sw zero, 0x10(v0)
    sw v0, 0x3C(s4)
L0033E8F0:
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L0033E90C
    daddu a1, v0, zero
    jal func_00222DC0
    daddu a0, v0, zero
    daddu a1, v0, zero
L0033E90C:
    addiu a0, sp, 0xA0
    lw v0, 0x3C(s4)
    jal func_0033EE20
    addiu s0, v0, 0x8
    daddu a1, s0, zero
    jal func_000EA350
    addiu a0, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000E8710
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beqz v0, L0033E954
    daddu s0, v0, zero
    daddu a0, s0, zero
    addiu a1, sp, 0xBC
    jal func_000F1CC0
    addiu a2, sp, 0xB8
L0033E954:
    daddu a1, s0, zero
    lw s0, 0x3C(s4)
    jal SharedPtr_ConstructFromRawPtr_B
    addiu a0, sp, 0x98
    daddu a1, s0, zero
    jal func_000EA220
    addiu a0, sp, 0x98
    addiu a0, sp, 0x98
    jal func_000E8590
    addiu a1, zero, -0x1
    addiu a0, zero, 0x54
    daddu s0, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    beqz v0, L0033EAAC
    daddu s2, v0, zero
    lw s0, 0x3C(s4)
    addiu a0, zero, 0x10
    jal func_000D6BD0
    addiu s1, sp, 0x80
    beql v0, zero, L0033E9B8
    daddu a1, v0, zero
    jal func_000EA2A0
    daddu a0, v0, zero
    daddu a1, v0, zero
L0033E9B8:
    jal SharedPtr_ConstructFromRawPtr_B
    daddu a0, s1, zero
    jal func_000D6BD0
    addiu a0, zero, 0x10
    beql v0, zero, L0033E9DC
    addiu a0, s1, 0x8
    jal func_00222DC0
    daddu a0, v0, zero
    addiu a0, s1, 0x8
L0033E9DC:
    jal func_0033EE20
    daddu a1, v0, zero
    lw v1, 0x0(s0)
    addiu s3, zero, 0x1
    lw v0, 0x84(sp)
    sw v1, 0x80(sp)
    lw s0, 0x4(s0)
    beq s0, v0, L0033EA64
    addiu s5, sp, 0x80
    beql s0, zero, L0033EA18
    lw s1, 0x4(s5)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0x4(s5)
L0033EA18:
    beql s1, zero, L0033EA64
    sw s0, 0x4(s5)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0033EA60
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0033EA60
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0033EA60:
    sw s0, 0x4(s5)
L0033EA64:
    lw v1, 0x3C(s4)
    lw v0, 0x8(v1)
    sw v0, 0xA8(sp)
    lw v0, 0xC(v1)
    beqz v0, L0033EA8C
    sw v0, 0xAC(sp)
    lw v1, 0xAC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0033EA8C:
    daddu a0, s5, zero
    addiu a1, sp, 0xA8
    jal func_000E9A80
    addiu s0, zero, 0x1
    daddu a0, s2, zero
    jal CsdDisp_Construct
    daddu a1, v0, zero
    daddu s2, v0, zero
L0033EAAC:
    beqz s3, L0033EB4C
    nop
    lw s1, 0x8C(sp)
    beql s1, zero, L0033EB04
    lw s1, 0x84(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0033EB00
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0033EB00
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0033EB00:
    lw s1, 0x84(sp)
L0033EB04:
    beqz s1, L0033EB4C
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0033EB4C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0033EB4C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0033EB4C:
    beql s0, zero, L0033EBA4
    lw v1, 0x3C(s4)
    lw s0, 0xAC(sp)
    beqz s0, L0033EBA0
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0033EBA0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0033EBA0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0033EBA0:
    lw v1, 0x3C(s4)
L0033EBA4:
    daddu v0, zero, zero
    lw a0, 0x10(v1)
    beqz a0, L0033EBC4
    sw v0, 0x10(v1)
    lw t9, 0x1C(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0033EBC4:
    lw v0, 0x3C(s4)
    lw a0, 0x10(v0)
    beqz a0, L0033EBE4
    sw s2, 0x10(v0)
    lw t9, 0x1C(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0033EBE4:
    lw a0, -0x5028(gp)
    jal func_001ED930
    daddu a1, s2, zero
    jal func_0040E580
    nop
    jal func_0040E620
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beq v0, v1, L0033EC3C
    nop
    addiu v1, zero, 0x1
    beq v0, v1, L0033EC20
    nop
    b L0033EC58
    nop
L0033EC20:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0xA
    b L0033EC68
    nop
L0033EC3C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0xB
    b L0033EC68
    nop
L0033EC58:
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
L0033EC68:
    jal func_0040E580
    nop
    jal func_0040E640
    daddu a0, v0, zero
    bnel v0, zero, L0033EC94
    lw a0, -0x5028(gp)
    jal func_00364F90
    nop
    jal func_00365170
    daddu a0, v0, zero
    lw a0, -0x5028(gp)
L0033EC94:
    jal func_001EE070
    nop
    jal func_00364F90
    nop
    jal func_0036BAB0
    daddu a0, v0, zero
    jal func_001FF310
    nop
    jal func_002A67A0
    nop
    lwc1 $f0, -0x7690(gp)
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    addiu a1, zero, 0x400
    addiu a2, sp, 0x70
    sw zero, 0x70(sp)
    swc1 $f0, 0x74(sp)
    jal func_001ECE10
    sw zero, 0x78(sp)
    lui v1, 0x85
    lw a0, -0x5028(gp)
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_001EC990
    sw v1, 0x7C(sp)
    daddu a0, s4, zero
    jal func_000D91A0
    addiu a1, zero, 0x1E
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on
/* MAdventure_vfunc00 was func_0033E850 (address 0x0033E850); evidence: analysis/naming/names.csv */
