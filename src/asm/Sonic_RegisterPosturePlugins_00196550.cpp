/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000E9D30(void);
extern "C" void List_InsertPtr(void);
extern "C" void func_00168BD0(void);
extern "C" void CSonicPosturePluginForwardAutoRunQuickStep_SharedCountConstruct(void);
extern "C" void func_00197280(void);
extern "C" void func_001972B0(void);
extern "C" void func_00386F60(void);
extern "C" void CSonicPosturePluginForwardAutoRunQuickStep_Construct(void);
#pragma schedule off
extern "C" asm void Sonic_RegisterPosturePlugins(void) {
    addiu sp, sp, -0x120
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_001972B0
    sq s0, 0x0(sp)
    addiu a0, zero, 0xC
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196658
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L001965B8
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x3700
    addiu v1, v1, -0x3720
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, -0x4610
    sw v0, 0x0(s1)
L001965B8:
    addiu a0, zero, 0x20
    sw s1, 0x88(sp)
    addiu s0, sp, 0x88
    jal func_000D6BD0
    sw zero, 0x8C(sp)
    beql v0, zero, L00196600
    sw v0, 0x8C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3740
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x8C(sp)
L00196600:
    bnel v0, zero, L00196634
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xB0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xB0(sp)
    addiu a0, s0, 0x4
L00196634:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72F0(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x88
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L00196658:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xF8
    sw v0, 0xF4(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xF4
    addiu a3, sp, 0x11C
    jal List_InsertPtr
    sw s2, 0x11C(sp)
    beql s0, zero, L001966D8
    addiu a0, zero, 0xC
    lw s0, 0x8C(sp)
    beqz s0, L001966D4
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001966D4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001966D4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001966D4:
    addiu a0, zero, 0xC
L001966D8:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L001967C4
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L00196724
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x3700
    addiu v1, v1, -0x3720
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, -0x45F0
    sw v0, 0x0(s1)
L00196724:
    addiu a0, zero, 0x20
    sw s1, 0x80(sp)
    addiu s0, sp, 0x80
    jal func_000D6BD0
    sw zero, 0x84(sp)
    beql v0, zero, L0019676C
    sw v0, 0x84(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3760
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x84(sp)
L0019676C:
    bnel v0, zero, L001967A0
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xAC
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xAC(sp)
    addiu a0, s0, 0x4
L001967A0:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72EC(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x80
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L001967C4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xF0
    sw v0, 0xEC(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xEC
    addiu a3, sp, 0x118
    jal List_InsertPtr
    sw s2, 0x118(sp)
    beql s0, zero, L00196844
    addiu a0, zero, 0xC
    lw s0, 0x84(sp)
    beqz s0, L00196840
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196840
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196840
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00196840:
    addiu a0, zero, 0xC
L00196844:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196930
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x70
    beqz v0, L00196890
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x3700
    addiu v1, v1, -0x3720
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0xEA0
    sw v0, 0x0(s1)
L00196890:
    addiu a0, zero, 0x20
    sw s1, 0x78(sp)
    addiu s0, sp, 0x78
    jal func_000D6BD0
    sw zero, 0x7C(sp)
    beql v0, zero, L001968D8
    sw v0, 0x7C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3780
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x7C(sp)
L001968D8:
    bnel v0, zero, L0019690C
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA8(sp)
    addiu a0, s0, 0x4
L0019690C:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72DC(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x78
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L00196930:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xE8
    sw v0, 0xE4(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xE4
    addiu a3, sp, 0x114
    jal List_InsertPtr
    sw s2, 0x114(sp)
    beql s0, zero, L001969B0
    addiu a0, zero, 0xC
    lw s0, 0x7C(sp)
    beqz s0, L001969AC
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001969AC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001969AC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001969AC:
    addiu a0, zero, 0xC
L001969B0:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196A9C
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x18
    beqz v0, L001969FC
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x3700
    addiu v1, v1, -0x3720
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, -0x45D0
    sw v0, 0x0(s1)
L001969FC:
    addiu a0, zero, 0x20
    sw s1, 0x70(sp)
    addiu s0, sp, 0x70
    jal func_000D6BD0
    sw zero, 0x74(sp)
    beql v0, zero, L00196A44
    sw v0, 0x74(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x37A0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x74(sp)
L00196A44:
    bnel v0, zero, L00196A78
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xA4
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA4(sp)
    addiu a0, s0, 0x4
L00196A78:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72E8(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x70
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L00196A9C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xE0
    sw v0, 0xDC(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xDC
    addiu a3, sp, 0x110
    jal List_InsertPtr
    sw s2, 0x110(sp)
    beql s0, zero, L00196B1C
    addiu a0, zero, 0xC
    lw s0, 0x74(sp)
    beqz s0, L00196B18
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196B18
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196B18
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00196B18:
    addiu a0, zero, 0xC
L00196B1C:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196C08
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x1C
    beqz v0, L00196B68
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x3700
    addiu v1, v1, -0x3720
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x3690
    sw v0, 0x0(s1)
L00196B68:
    addiu a0, zero, 0x20
    sw s1, 0x68(sp)
    addiu s0, sp, 0x68
    jal func_000D6BD0
    sw zero, 0x6C(sp)
    beql v0, zero, L00196BB0
    sw v0, 0x6C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x37C0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x6C(sp)
L00196BB0:
    bnel v0, zero, L00196BE4
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA0(sp)
    addiu a0, s0, 0x4
L00196BE4:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72E4(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x68
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L00196C08:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xD8
    sw v0, 0xD4(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xD4
    addiu a3, sp, 0x10C
    jal List_InsertPtr
    sw s2, 0x10C(sp)
    beql s0, zero, L00196C88
    addiu a0, zero, 0xC
    lw s0, 0x6C(sp)
    beqz s0, L00196C84
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196C84
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196C84
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00196C84:
    addiu a0, zero, 0xC
L00196C88:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196D54
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L00196CB4
    daddu s1, v0, zero
    jal func_00386F60
    daddu a0, s1, zero
    daddu s1, v0, zero
L00196CB4:
    addiu a0, zero, 0x20
    sw s1, 0x60(sp)
    addiu s0, sp, 0x60
    jal func_000D6BD0
    sw zero, 0x64(sp)
    beql v0, zero, L00196CFC
    sw v0, 0x64(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x37E0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x64(sp)
L00196CFC:
    bnel v0, zero, L00196D30
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x9C
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x9C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x9C(sp)
    addiu a0, s0, 0x4
L00196D30:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72E0(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x60
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L00196D54:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xD0
    sw v0, 0xCC(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xCC
    addiu a3, sp, 0x108
    jal List_InsertPtr
    sw s2, 0x108(sp)
    beql s0, zero, L00196DD4
    addiu a0, zero, 0xC
    lw s0, 0x64(sp)
    beqz s0, L00196DD0
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196DD0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196DD0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00196DD0:
    addiu a0, zero, 0xC
L00196DD4:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196EC0
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L00196E20
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x3700
    addiu v1, v1, -0x3720
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x6050
    sw v0, 0x0(s1)
L00196E20:
    addiu a0, zero, 0x20
    sw s1, 0x58(sp)
    addiu s0, sp, 0x58
    jal func_000D6BD0
    sw zero, 0x5C(sp)
    beql v0, zero, L00196E68
    sw v0, 0x5C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3800
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x5C(sp)
L00196E68:
    bnel v0, zero, L00196E9C
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x98(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x98(sp)
    addiu a0, s0, 0x4
L00196E9C:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x72D8(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x58
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L00196EC0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xC8
    sw v0, 0xC4(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xC4
    addiu a3, sp, 0x104
    jal List_InsertPtr
    sw s2, 0x104(sp)
    beql s0, zero, L00196F40
    addiu a0, zero, 0xC
    lw s0, 0x5C(sp)
    beqz s0, L00196F3C
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196F3C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00196F3C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00196F3C:
    addiu a0, zero, 0xC
L00196F40:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L00196FA4
    daddu s1, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x50
    beqz v0, L00196F6C
    daddu s0, v0, zero
    jal CSonicPosturePluginForwardAutoRunQuickStep_Construct
    daddu a0, s0, zero
    daddu s0, v0, zero
L00196F6C:
    addiu a0, sp, 0x54
    daddu a1, s0, zero
    jal CSonicPosturePluginForwardAutoRunQuickStep_SharedCountConstruct
    sw s0, 0x50(sp)
    addiu a0, sp, 0x54
    daddu a1, s0, zero
    jal func_000E9D30
    daddu a2, s0, zero
    lw a1, -0x72D4(gp)
    daddu a0, s1, zero
    addiu a2, sp, 0x50
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s1, v0, zero
L00196FA4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xC0
    sw v0, 0xBC(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xBC
    addiu a3, sp, 0x100
    jal List_InsertPtr
    sw s1, 0x100(sp)
    beql s0, zero, L00197024
    addiu a0, zero, 0xC
    lw s0, 0x54(sp)
    beqz s0, L00197020
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00197020
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00197020
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00197020:
    addiu a0, zero, 0xC
L00197024:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L001970F0
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L00197050
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    daddu s1, v0, zero
L00197050:
    addiu a0, zero, 0x20
    sw s1, 0x48(sp)
    addiu s0, sp, 0x48
    jal func_000D6BD0
    sw zero, 0x4C(sp)
    beql v0, zero, L00197098
    sw v0, 0x4C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3820
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x4C(sp)
L00197098:
    bnel v0, zero, L001970CC
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x94
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x94(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x94(sp)
    addiu a0, s0, 0x4
L001970CC:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    daddu a0, s2, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x48
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L001970F0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x174
    addiu a0, sp, 0xB8
    sw v0, 0xB4(sp)
    addiu a1, a1, 0x170
    addiu a2, sp, 0xB4
    addiu a3, sp, 0xFC
    jal List_InsertPtr
    sw s2, 0xFC(sp)
    beql s0, zero, L00197170
    addiu v1, zero, 0x1
    lw s0, 0x4C(sp)
    beqz s0, L0019716C
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0019716C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0019716C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019716C:
    addiu v1, zero, 0x1
L00197170:
    sb v1, -0x5108(gp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on
/* Sonic_RegisterPosturePlugins was func_00196550 (address 0x00196550); evidence: analysis/naming/names.csv */
