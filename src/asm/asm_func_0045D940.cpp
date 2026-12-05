/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DA1A0(void);
extern "C" void func_000DA330(void);
extern "C" void func_000DAC00(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FDA10(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C4C60(void);
extern "C" void func_00345A40(void);
extern "C" void func_00457AE0(void);
extern "C" void func_00459E10(void);
extern "C" void func_0045D460(void);
extern "C" void func_00505020(void);
extern "C" void func_00539F80(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_0045D940(void) {
    addiu sp, sp, -0x160
    addiu v0, zero, 0xB8D
    sd ra, 0x40(sp)
    addiu a1, zero, 0x1
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x108(a0)
    addiu s0, v1, 0x100
    lhu v1, 0x100(v1)
    beq v1, v0, L0045E138
    daddu s2, a0, zero
    addiu v0, zero, 0xB6D
    beql v1, v0, L0045DDE0
    dsll32 v0, a1, 24
    addiu v0, zero, 0xB55
    beql v1, v0, L0045DBB0
    dsll32 v0, a1, 24
    addiu v0, zero, 0xB4B
    beql v1, v0, L0045DADC
    dsll32 v0, a1, 24
    addiu v0, zero, 0xB3B
    beql v1, v0, L0045D9EC
    dsll32 v0, a1, 24
    beqz v1, L0045D9B4
    nop
    b L0045E150
    sh zero, 0x0(s0)
L0045D9B4:
    jal func_00459E10
    nop
    lw v0, 0x108(s2)
    addiu a1, zero, 0x12A0
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x58
    b L0045DA04
    lw v0, 0x108(s2)
L0045D9E0:
    daddu a1, zero, zero
    sh v0, 0x0(s0)
    dsll32 v0, a1, 24
L0045D9EC:
    dsra32 v0, v0, 24
    bnez v0, L0045DA00
    nop
    b L0045E154
    addiu v0, zero, 0x1
L0045DA00:
    lw v0, 0x108(s2)
L0045DA04:
    jal func_000FD610
    addiu a0, v0, 0x58
    beql v0, zero, L0045DA34
    daddu v0, zero, zero
    lw v0, 0x108(s2)
    jal func_000FD720
    addiu a0, v0, 0x58
    beqz v0, L0045DA30
    nop
    b L0045DA34
    daddiu v0, zero, 0x1
L0045DA30:
    daddu v0, zero, zero
L0045DA34:
    beql v0, zero, L0045D9E0
    addiu v0, zero, 0xB3B
    jal func_00457AE0
    daddu a0, s2, zero
    lwc1 $f20, 0x18(s2)
    lui a1, 0x76
    lwc1 $f0, 0x8(s2)
    lui a0, 0x76
    lui v1, 0x76
    lui v0, 0x76
    daddu s1, zero, zero
    swc1 $f0, 0x18(s2)
    lwc1 $f0, 0x5A40(a1)
    lwc1 $f2, 0x5A44(a0)
    lwc1 $f1, 0x5A48(v1)
    swc1 $f0, 0x150(sp)
    swc1 $f2, 0x154(sp)
    lwc1 $f0, 0x5A4C(v0)
    swc1 $f1, 0x158(sp)
    swc1 $f0, 0x15C(sp)
    sll v0, s1, 2
L0045DA88:
    addu v0, v0, sp
    lw a1, 0x150(v0)
    jal func_0045D460
    daddu a0, s2, zero
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x4
    bnel v0, zero, L0045DA88
    sll v0, s1, 2
    swc1 $f20, 0x18(s2)
    addiu a1, zero, 0x129F
    lw v0, 0x108(s2)
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0xB0
    b L0045DAF4
    lw v0, 0x108(s2)
L0045DAD0:
    daddu a1, zero, zero
    sh v0, 0x0(s0)
    dsll32 v0, a1, 24
L0045DADC:
    dsra32 v0, v0, 24
    bnez v0, L0045DAF0
    nop
    b L0045E154
    addiu v0, zero, 0x1
L0045DAF0:
    lw v0, 0x108(s2)
L0045DAF4:
    jal func_000FD610
    addiu a0, v0, 0xB0
    beql v0, zero, L0045DB24
    daddu v0, zero, zero
    lw v0, 0x108(s2)
    jal func_000FD720
    addiu a0, v0, 0xB0
    beqz v0, L0045DB20
    nop
    b L0045DB24
    daddiu v0, zero, 0x1
L0045DB20:
    daddu v0, zero, zero
L0045DB24:
    beql v0, zero, L0045DAD0
    addiu v0, zero, 0xB4B
    lw v0, 0x108(s2)
    lw a1, 0xCC(v0)
    jal func_000DA1A0
    addiu a0, s2, 0x98
    b L0045DB68
    daddu s1, zero, zero
L0045DB44:
    daddu a1, s1, zero
    jal func_000FDA10
    addiu a0, v0, 0xB0
    lw a2, 0x14(v0)
    addiu a0, s2, 0x98
    daddu a1, s1, zero
    jal func_000DA330
    daddu a3, zero, zero
    addiu s1, s1, 0x1
L0045DB68:
    lw v0, 0x9C(s2)
    sltu v0, s1, v0
    bnel v0, zero, L0045DB44
    lw v0, 0x108(s2)
    jal func_000DAC00
    addiu a0, s2, 0x98
    lw v0, 0x108(s2)
    addiu a1, zero, 0x1D
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    addiu a0, v0, 0x2C
    b L0045DBC8
    lw v0, 0x108(s2)
L0045DBA4:
    daddu a1, zero, zero
    sh v0, 0x0(s0)
    dsll32 v0, a1, 24
L0045DBB0:
    dsra32 v0, v0, 24
    bnez v0, L0045DBC4
    nop
    b L0045E154
    addiu v0, zero, 0x1
L0045DBC4:
    lw v0, 0x108(s2)
L0045DBC8:
    jal func_000FD610
    addiu a0, v0, 0x2C
    beql v0, zero, L0045DBF8
    daddu v0, zero, zero
    lw v0, 0x108(s2)
    jal func_000FD720
    addiu a0, v0, 0x2C
    beqz v0, L0045DBF4
    nop
    b L0045DBF8
    daddiu v0, zero, 0x1
L0045DBF4:
    daddu v0, zero, zero
L0045DBF8:
    beql v0, zero, L0045DBA4
    addiu v0, zero, 0xB55
    lw v0, 0x108(s2)
    lw a0, 0xF8(v0)
    jal func_00345A40
    addiu a1, v0, 0x2C
    lw a0, 0x108(s2)
    addiu a1, zero, 0x1273
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L0045DDF8
    lw a0, 0x108(s2)
L0045DC30:
    beqz v1, L0045DC54
    addiu v0, zero, 0x78
L0045DC38:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0045DC38
    nop
L0045DC54:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, 0x59A0(v0)
    ld a0, 0x5998(v1)
    lui v0, 0x76
    sd a0, 0xD0(sp)
    lwc1 $f2, 0x59A8(v0)
    lui v1, 0x76
    swc1 $f0, 0xD8(sp)
    daddu a0, s2, zero
    lwc1 $f1, 0x59AC(v1)
    lui v0, 0x76
    lwc1 $f0, 0x59B0(v0)
    swc1 $f2, 0xDC(sp)
    lui v1, 0x76
    swc1 $f1, 0xE0(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59B8(v0)
    swc1 $f0, 0xE4(sp)
    lui v0, 0x76
    lwc1 $f0, 0x59BC(v0)
    swc1 $f1, 0xE8(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59C0(v0)
    swc1 $f0, 0xEC(sp)
    lwc1 $f0, 0x59C8(v1)
    swc1 $f1, 0xF0(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59CC(v0)
    swc1 $f0, 0xF4(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59D0(v1)
    swc1 $f1, 0xF8(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59D8(v0)
    swc1 $f0, 0xFC(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59DC(v1)
    swc1 $f1, 0x100(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59E0(v0)
    swc1 $f0, 0x104(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59E8(v1)
    swc1 $f1, 0x108(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59EC(v0)
    swc1 $f0, 0x10C(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59F0(v1)
    swc1 $f1, 0x110(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59F8(v0)
    swc1 $f0, 0x114(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59FC(v1)
    swc1 $f1, 0x118(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A00(v0)
    swc1 $f0, 0x11C(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A08(v1)
    swc1 $f1, 0x120(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A0C(v0)
    swc1 $f0, 0x124(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A10(v1)
    swc1 $f1, 0x128(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A18(v0)
    swc1 $f0, 0x12C(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A1C(v1)
    swc1 $f1, 0x130(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A20(v0)
    swc1 $f0, 0x134(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A28(v1)
    swc1 $f1, 0x138(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A2C(v0)
    swc1 $f0, 0x13C(sp)
    lui v0, 0x76
    lwc1 $f0, 0x5A30(v0)
    swc1 $f1, 0x140(sp)
    swc1 $f0, 0x144(sp)
    lw v1, 0x7C(s2)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0xD0
    addiu v0, zero, 0xB6D
    daddu a1, zero, zero
    sh v0, 0x0(s0)
    dsll32 v0, a1, 24
L0045DDE0:
    dsra32 v0, v0, 24
    bnez v0, L0045DDF4
    nop
    b L0045E154
    addiu v0, zero, 0x1
L0045DDF4:
    lw a0, 0x108(s2)
L0045DDF8:
    jal func_000FD610
    nop
    beql v0, zero, L0045DE24
    daddu v0, zero, zero
    jal func_000FD720
    lw a0, 0x108(s2)
    beqz v0, L0045DE20
    nop
    b L0045DE24
    daddiu v0, zero, 0x1
L0045DE20:
    daddu v0, zero, zero
L0045DE24:
    beql v0, zero, L0045DC30
    addiu v1, sp, 0xD0
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045DE84
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045DE74
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045DE74:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0045DE84:
    lw a0, 0xC(v0)
    jal func_00505020
    addiu a1, zero, 0x3
    lw a0, 0x108(s2)
    jal func_000FDA10
    daddu a1, zero, zero
    lw s1, 0x14(v0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045DEF8
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045DEE8
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045DEE8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0045DEF8:
    daddu a2, s1, zero
    lw a0, 0x4(v0)
    jal func_002C4C60
    addiu a1, zero, 0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0045DF60
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0045DF50
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0045DF50:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0045DF60:
    addiu a1, zero, 0x47
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lbu a0, 0x4(s2)
    addiu v0, zero, -0x2
    daddiu v1, zero, 0x1
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4(s2)
    addiu v1, sp, 0x50
L0045DF8C:
    beqz v1, L0045DFB0
    addiu v0, zero, 0x78
L0045DF94:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0045DF94
    nop
L0045DFB0:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, 0x59A0(v0)
    ld a0, 0x5998(v1)
    lui v0, 0x76
    sd a0, 0x50(sp)
    lwc1 $f2, 0x59A8(v0)
    lui v1, 0x76
    swc1 $f0, 0x58(sp)
    daddu a0, s2, zero
    lwc1 $f1, 0x59AC(v1)
    lui v0, 0x76
    lwc1 $f0, 0x59B0(v0)
    swc1 $f2, 0x5C(sp)
    lui v1, 0x76
    swc1 $f1, 0x60(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59B8(v0)
    swc1 $f0, 0x64(sp)
    lui v0, 0x76
    lwc1 $f0, 0x59BC(v0)
    swc1 $f1, 0x68(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59C0(v0)
    swc1 $f0, 0x6C(sp)
    lwc1 $f0, 0x59C8(v1)
    swc1 $f1, 0x70(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59CC(v0)
    swc1 $f0, 0x74(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59D0(v1)
    swc1 $f1, 0x78(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59D8(v0)
    swc1 $f0, 0x7C(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59DC(v1)
    swc1 $f1, 0x80(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59E0(v0)
    swc1 $f0, 0x84(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59E8(v1)
    swc1 $f1, 0x88(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59EC(v0)
    swc1 $f0, 0x8C(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59F0(v1)
    swc1 $f1, 0x90(sp)
    lui v0, 0x76
    lwc1 $f1, 0x59F8(v0)
    swc1 $f0, 0x94(sp)
    lui v1, 0x76
    lwc1 $f0, 0x59FC(v1)
    swc1 $f1, 0x98(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A00(v0)
    swc1 $f0, 0x9C(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A08(v1)
    swc1 $f1, 0xA0(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A0C(v0)
    swc1 $f0, 0xA4(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A10(v1)
    swc1 $f1, 0xA8(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A18(v0)
    swc1 $f0, 0xAC(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A1C(v1)
    swc1 $f1, 0xB0(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A20(v0)
    swc1 $f0, 0xB4(sp)
    lui v1, 0x76
    lwc1 $f0, 0x5A28(v1)
    swc1 $f1, 0xB8(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5A2C(v0)
    swc1 $f0, 0xBC(sp)
    lui v0, 0x76
    lwc1 $f0, 0x5A30(v0)
    swc1 $f1, 0xC0(sp)
    swc1 $f0, 0xC4(sp)
    lw v1, 0x7C(s2)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x50
    addiu v0, zero, 0xB8D
    daddu a1, zero, zero
    sh v0, 0x0(s0)
L0045E138:
    dsll32 v0, a1, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0045DF8C
    addiu v1, sp, 0x50
    b L0045E154
    addiu v0, zero, 0x1
L0045E150:
    addiu v0, zero, 0x3
L0045E154:
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

