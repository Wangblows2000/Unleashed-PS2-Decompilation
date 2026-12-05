/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E580(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001859B0(void);
extern "C" void func_00187B60(void);
extern "C" void func_001DC820(void);
extern "C" void func_001E4D40(void);
extern "C" void func_001E4EA0(void);
extern "C" void func_001E4FD0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_00237630(void);
extern "C" void func_002383A0(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238B10(void);
extern "C" void func_00238EC0(void);
extern "C" void func_00238FC0(void);
#pragma schedule off
extern "C" asm void func_001DC8B0(void) {
    addiu sp, sp, -0x140
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a3, zero
    sq s6, 0x60(sp)
    daddu s7, a2, zero
    sq s5, 0x50(sp)
    daddu s6, a1, zero
    sq s4, 0x40(sp)
    daddu s5, t2, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    lw v0, 0x0(a1)
    sw v0, 0xE18(a0)
    lw s3, 0x4(a1)
    lw v0, 0xE1C(a0)
    beq s3, v0, L001DC970
    daddu s0, t1, zero
    beql s3, zero, L001DC924
    lw s4, 0xE1C(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s4, 0xE1C(s2)
L001DC924:
    beql s4, zero, L001DC970
    sw s3, 0xE1C(s2)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DC96C
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DC96C
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001DC96C:
    sw s3, 0xE1C(s2)
L001DC970:
    lw a1, 0x0(s6)
    addiu a0, sp, 0x138
    jal func_00237630
    daddu a2, s7, zero
    lw v0, 0x138(sp)
    sw v0, 0xE20(s2)
    lw s3, 0x13C(sp)
    lw v0, 0xE24(s2)
    beql s3, v0, L001DCA00
    lw s3, 0x13C(sp)
    beql s3, zero, L001DC9B0
    lw s4, 0xE24(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s4, 0xE24(s2)
L001DC9B0:
    beql s4, zero, L001DC9FC
    sw s3, 0xE24(s2)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DC9F8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DC9F8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001DC9F8:
    sw s3, 0xE24(s2)
L001DC9FC:
    lw s3, 0x13C(sp)
L001DCA00:
    beql s3, zero, L001DCA4C
    lw a1, 0x0(s6)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001DCA48
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001DCA48
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001DCA48:
    lw a1, 0x0(s6)
L001DCA4C:
    addiu a0, sp, 0x130
    jal func_00237630
    daddu a2, fp, zero
    lw v0, 0x130(sp)
    sw v0, 0xE28(s2)
    lw s3, 0x134(sp)
    lw v0, 0xE2C(s2)
    beql s3, v0, L001DCAD8
    lw s3, 0x134(sp)
    beql s3, zero, L001DCA88
    lw s4, 0xE2C(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s4, 0xE2C(s2)
L001DCA88:
    beql s4, zero, L001DCAD4
    sw s3, 0xE2C(s2)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DCAD0
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001DCAD0
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001DCAD0:
    sw s3, 0xE2C(s2)
L001DCAD4:
    lw s3, 0x134(sp)
L001DCAD8:
    beql s3, zero, L001DCB24
    sw s7, 0xE30(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001DCB20
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001DCB20
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001DCB20:
    sw s7, 0xE30(s2)
L001DCB24:
    addiu a0, s2, 0xE40
    daddu a1, s1, zero
    jal func_001FA490
    sw fp, 0xE34(s2)
    lbu v0, 0x0(s0)
    sb v0, 0xE80(s2)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0xE84(s2)
    lbu v0, 0x8(s0)
    sb v0, 0xE88(s2)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0xE8C(s2)
    lbu v0, 0x10(s0)
    sb v0, 0xE90(s2)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0xE94(s2)
    sw s5, 0xE98(s2)
    lw a0, 0xE20(s2)
    jal func_00238EC0
    daddu a1, s1, zero
    lw a0, 0xE20(s2)
    jal func_00238FC0
    daddu a1, s5, zero
    lw a0, 0xE28(s2)
    jal func_00238EC0
    daddu a1, s1, zero
    lw a0, 0xE28(s2)
    jal func_00238FC0
    daddu a1, s5, zero
    lw a1, -0x6E58(gp)
    jal func_000DCC90
    addiu a0, sp, 0x120
    daddu a0, s2, zero
    jal func_0016E580
    addiu a1, sp, 0x120
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_001DC820
    daddu a1, s2, zero
    lw s1, 0x11C(sp)
    beqz s1, L001DCC14
    lw s3, 0x118(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DCC14
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DCC14
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DCC14:
    addiu a0, sp, 0xD0
    jal func_0016DE60
    daddu a1, s2, zero
    lui v0, 0x3F80
    daddu a0, s3, zero
    mtc1 v0, $f12
    jal func_00238B10
    addiu a1, sp, 0xD0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    mov.s $f12, $f0
    jal func_002384D0
    sw v0, 0xDC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x10C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    daddu a0, s3, zero
    addiu a1, sp, 0x100
    addiu a2, sp, 0xF0
    jal func_002383A0
    addiu a3, sp, 0xE0
    daddu a0, s2, zero
    jal func_0016DE50
    addiu a1, sp, 0x100
    addiu a0, sp, 0xC0
    addiu a1, s2, 0x250
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xB0
    sw v1, 0xCC(sp)
    daddu a1, s2, zero
    jal func_00183250
    sb v0, 0x240(s2)
    addiu a0, sp, 0xB0
    jal func_001F9300
    addiu a1, sp, 0xE0
    abs.s $f1, $f0
    lwc1 $f0, 0x14(s0)
    c.lt.s $f1, $f0
    bc1t L001DCCFC
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001DCCFC:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L001DCD38
    sw v0, 0xBC(sp)
    lwc1 $f12, 0x14(s0)
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    daddu a0, s2, zero
    jal func_001832D0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
L001DCD38:
    daddu a0, s2, zero
    jal func_001859B0
    addiu a1, sp, 0xE0
    jal func_00187B60
    daddu a0, s2, zero
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x7
    jal func_001E4FD0
    daddu a0, s2, zero
    addiu a1, zero, 0x2
    beql v0, a1, L001DCD80
    daddu a0, s2, zero
    jal func_001E4EA0
    daddu a0, s2, zero
    daddu a0, s2, zero
L001DCD80:
    jal func_001E4D40
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    sw v1, 0x10C(sp)
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

