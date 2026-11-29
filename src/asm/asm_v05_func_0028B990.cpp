/* ASM FALLBACK: C attempts reached 176/195 words (mode register a2 vs a0 did not reproduce); asmgen output, one unnamed COP1 word written as sqrt.s $f22, $f0 */
#include "common.h"
extern "C" void func_0028F7D0(void);
extern "C" void func_0028F7E0(void);
extern "C" void func_0067A730(void);
extern "C" void func_00688688(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_0028B990(void) {
    addiu sp, sp, -0x80
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw s0, 0x4(a2)
    mov.s $f21, $f12
    lw v1, 0x0(s0)
    slti at, v1, 0x2
    beqz at, L0028B9EC
    mov.s $f20, $f13
    b L0028BC6C
    swc1 $f21, 0x0(s4)
L0028B9EC:
    addiu v1, zero, 0x1
    beql s3, v1, L0028BA10
    lw v1, 0x58(s0)
    addiu v1, zero, 0x2
    beq s3, v1, L0028BA0C
    nop
    b L0028BC6C
    swc1 $f21, 0x0(s4)
L0028BA0C:
    lw v1, 0x58(s0)
L0028BA10:
    andi v1, v1, 0x2
    beql v1, zero, L0028BC18
    addiu v0, zero, 0x1
    lui v1, 0x3F80
    lw a2, 0x5C(s0)
    mtc1 v1, $f2
    addiu v1, zero, 0x3
    bne a2, v1, L0028BA5C
    nop
    addiu v1, zero, 0x1
    bnel s3, v1, L0028BA50
    lwc1 $f0, 0x4(s1)
    lwc1 $f0, 0x0(s1)
    add.s $f0, $f21, $f0
    b L0028BC64
    swc1 $f0, 0x7C(sp)
L0028BA50:
    add.s $f0, $f21, $f0
    b L0028BC64
    swc1 $f0, 0x7C(sp)
L0028BA5C:
    bnel a2, zero, L0028BB64
    addiu a1, zero, 0x1
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0xC(s0)
    jal func_00688688
    sub.s $f12, $f1, $f0
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lw v0, 0x4(s2)
    mov.s $f20, $f0
    lwc1 $f1, 0x18(v0)
    lwc1 $f0, 0x10(v0)
    jal func_00688688
    sub.s $f12, $f1, $f0
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lw s0, 0x4(s2)
    jal func_0028F7D0
    mov.s $f23, $f0
    jal func_0028F7E0
    mov.s $f22, $f0
    lw a0, 0x50(s0)
    mul.s $f2, $f22, $f0
    lw v1, 0x54(s0)
    addiu v0, zero, 0x1
    mult v1, a0, v1
    mul.s $f0, $f20, $f23
    mtc1 v1, $f1
    nop
    cvt.s.w $f1, $f1
    div.s $f0, $f1, $f0
    nop
    div.s $f0, $f2, $f0
    nop
    nop
    sqrt.s $f22, $f0
    nop
    nop
    bne s3, v0, L0028BB44
    nop
    jal func_0028F7D0
    lw s0, 0x4(s2)
    lwc1 $f1, 0x50(s0)
    cvt.s.w $f1, $f1
    div.s $f1, $f1, $f20
    nop
    div.s $f0, $f0, $f1
    nop
    nop
    div.s $f2, $f22, $f0
    nop
    nop
    b L0028BB60
    nop
L0028BB44:
    jal func_0028F7E0
    lw s0, 0x4(s2)
    lwc1 $f1, 0x54(s0)
    cvt.s.w $f1, $f1
    div.s $f1, $f1, $f23
    div.s $f0, $f0, $f1
    div.s $f2, $f22, $f0
L0028BB60:
    addiu a1, zero, 0x1
L0028BB64:
    bnel s3, a1, L0028BBBC
    lw v1, 0x5C(s0)
    lw a0, 0x5C(s0)
    addiu v1, zero, 0x2
    bnel a0, v1, L0028BBA4
    lwc1 $f1, 0x0(s1)
    jal func_0028F7E0
    nop
    lw v0, 0x0(s2)
    lwc1 $f1, 0x40(v0)
    jal func_0028F7D0
    mul.s $f20, $f1, $f0
    nop
    nop
    div.s $f2, $f20, $f0
    lwc1 $f1, 0x0(s1)
L0028BBA4:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f21, $f2
    b L0028BC64
    swc1 $f0, 0x7C(sp)
L0028BBBC:
    lui a0, 0x3F80
    mtc1 a0, $f2
    bnel v1, a1, L0028BC00
    lwc1 $f1, 0x4(s1)
    jal func_0028F7D0
    nop
    lw v0, 0x0(s2)
    lwc1 $f1, 0x40(v0)
    div.s $f20, $f0, $f1
    nop
    nop
    jal func_0028F7E0
    nop
    nop
    nop
    div.s $f2, $f20, $f0
    lwc1 $f1, 0x4(s1)
L0028BC00:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f21, $f2
    b L0028BC64
    swc1 $f0, 0x7C(sp)
L0028BC18:
    bne s3, v0, L0028BC44
    nop
    jal func_0028F7D0
    nop
    nop
    nop
    div.s $f1, $f20, $f0
    lwc1 $f0, 0x0(s1)
    add.s $f0, $f0, $f1
    b L0028BC64
    swc1 $f0, 0x7C(sp)
L0028BC44:
    jal func_0028F7E0
    nop
    nop
    nop
    div.s $f1, $f20, $f0
    lwc1 $f0, 0x4(s1)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x7C(sp)
L0028BC64:
    lw v1, 0x7C(sp)
    sw v1, 0x0(s4)
L0028BC6C:
    ld ra, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s4, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

