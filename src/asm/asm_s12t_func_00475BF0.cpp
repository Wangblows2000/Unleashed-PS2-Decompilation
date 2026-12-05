/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void func_002C5C30(void);
extern "C" void func_0039CCF0(void);
extern "C" void func_00517E30(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_00475BF0(void) {
    addiu sp, sp, -0x160
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    addiu a0, sp, 0x120
    lui a1, 0x7C
    sq s0, 0x0(sp)
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x11C(sp)
    lbu v1, 0x56C(s2)
    addiu v0, zero, 0x2
    beql v1, v0, L00475E64
    lw v0, 0x374(s2)
    addiu v0, zero, 0x1
    beql v1, v0, L00475D60
    lw v0, 0x374(s2)
    beql v1, zero, L00475C5C
    lw v0, 0x374(s2)
    b L00476058
    lui v0, 0x80
L00475C5C:
    beql v0, zero, L00475CA4
    addiu a1, s2, 0xC0
    lui a0, 0x80
    lui a1, 0x80
    addiu a0, a0, -0x26E8
    jal func_00681890
    addiu a1, a1, -0x25D8
    beqz v0, L00475CA0
    nop
    lw a0, 0x374(s2)
    lui a1, 0x80
    addiu a1, a1, -0x26E8
    addiu a2, sp, 0x120
    jal func_0039CCF0
    addiu a3, s2, 0xC0
    bnel v0, zero, L00475CB0
    addiu a0, sp, 0x100
L00475CA0:
    addiu a1, s2, 0xC0
L00475CA4:
    jal func_001FA490
    addiu a0, sp, 0x120
    addiu a0, sp, 0x100
L00475CB0:
    jal func_001F9D00
    addiu a1, sp, 0x120
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x80
    lui a0, 0x85
    sll v1, s1, 3
    addiu v0, v0, -0x2640
    addu v0, v0, v1
    addiu a0, a0, -0x5D40
    lw s0, 0x0(v0)
    sw a0, 0xFC(sp)
    sw a0, 0x10C(sp)
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beql v0, zero, L00475D00
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L00475D00:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x8C(sp)
    addiu v0, zero, 0x7
    bnel s1, v0, L00475D40
    daddu a0, s0, zero
    daddu a0, s0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00475D50
    nop
L00475D40:
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L00475D50:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L004760DC
    sw v1, 0x8C(sp)
L00475D60:
    beql v0, zero, L00475DA8
    addiu a1, s2, 0xC0
    lui a0, 0x80
    lui a1, 0x80
    addiu a0, a0, -0x26E8
    jal func_00681890
    addiu a1, a1, -0x25D8
    beqz v0, L00475DA4
    nop
    lw a0, 0x374(s2)
    lui a1, 0x80
    addiu a1, a1, -0x26E8
    addiu a2, sp, 0x120
    jal func_0039CCF0
    addiu a3, s2, 0xC0
    bnel v0, zero, L00475DB4
    addiu a0, sp, 0xE0
L00475DA4:
    addiu a1, s2, 0xC0
L00475DA8:
    jal func_001FA490
    addiu a0, sp, 0x120
    addiu a0, sp, 0xE0
L00475DB4:
    jal func_001F9D00
    addiu a1, sp, 0x120
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x80
    lui a0, 0x85
    sll v1, s1, 3
    addiu v0, v0, -0x2640
    addu v0, v0, v1
    addiu a0, a0, -0x5D40
    lw s0, 0x0(v0)
    sw a0, 0xDC(sp)
    sw a0, 0xEC(sp)
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beql v0, zero, L00475E04
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L00475E04:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x7C(sp)
    addiu v0, zero, 0x7
    bnel s1, v0, L00475E44
    daddu a0, s0, zero
    daddu a0, s0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00475E54
    nop
L00475E44:
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L00475E54:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L004760DC
    sw v1, 0x7C(sp)
L00475E64:
    beql v0, zero, L00475EAC
    addiu a0, sp, 0x120
    lui a0, 0x80
    lui a1, 0x80
    addiu a0, a0, -0x26D8
    jal func_00681890
    addiu a1, a1, -0x25D8
    beqz v0, L00475EA8
    nop
    lw a0, 0x374(s2)
    lui a1, 0x80
    addiu a1, a1, -0x26D8
    addiu a2, sp, 0x120
    jal func_0039CCF0
    addiu a3, s2, 0xC0
    bnel v0, zero, L00475EB8
    addiu a0, sp, 0xC0
L00475EA8:
    addiu a0, sp, 0x120
L00475EAC:
    jal func_001FA490
    addiu a1, s2, 0xC0
    addiu a0, sp, 0xC0
L00475EB8:
    jal func_001F9D00
    addiu a1, sp, 0x120
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x80
    lui a0, 0x85
    sll v1, s1, 3
    addiu v0, v0, -0x2640
    addu v0, v0, v1
    addiu a0, a0, -0x5D40
    lw s0, 0x0(v0)
    sw a0, 0xBC(sp)
    sw a0, 0xCC(sp)
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beql v0, zero, L00475F08
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L00475F08:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x6C(sp)
    addiu v0, zero, 0x7
    bnel s1, v0, L00475F48
    daddu a0, s0, zero
    daddu a0, s0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00475F58
    nop
L00475F48:
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L00475F58:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    lw v0, 0x374(s2)
    beql v0, zero, L00475FB0
    addiu a1, s2, 0xC0
    lui a0, 0x80
    lui a1, 0x80
    addiu a0, a0, -0x26E8
    jal func_00681890
    addiu a1, a1, -0x25D8
    beqz v0, L00475FAC
    nop
    lw a0, 0x374(s2)
    lui a1, 0x80
    addiu a1, a1, -0x26E8
    addiu a2, sp, 0x120
    jal func_0039CCF0
    addiu a3, s2, 0xC0
    bnel v0, zero, L00475FBC
    addiu a0, sp, 0xA0
L00475FAC:
    addiu a1, s2, 0xC0
L00475FB0:
    jal func_001FA490
    addiu a0, sp, 0x120
    addiu a0, sp, 0xA0
L00475FBC:
    jal func_001F9D00
    addiu a1, sp, 0x120
    addiu a0, sp, 0x90
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v1, 0x85
    lw v0, -0x5208(gp)
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    lw v0, 0x0(v0)
    beql v0, zero, L00475FF8
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L00475FF8:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x5C(sp)
    addiu v0, zero, 0x7
    bnel s1, v0, L00476038
    daddu a0, s0, zero
    daddu a0, s0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00476048
    nop
L00476038:
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L00476048:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L004760DC
    sw v1, 0x5C(sp)
L00476058:
    sll v1, s1, 3
    addiu v0, v0, -0x2640
    addu v1, v0, v1
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beqz v0, L0047607C
    lw s0, 0x0(v1)
    b L00476080
    lw v0, 0x0(v0)
L0047607C:
    daddu v0, zero, zero
L00476080:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x4C(sp)
    addiu v0, zero, 0x7
    bnel s1, v0, L004760C0
    daddu a0, s0, zero
    daddu a0, s0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L004760D0
    nop
L004760C0:
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L004760D0:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
L004760DC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x11C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

