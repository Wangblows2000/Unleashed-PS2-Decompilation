/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_0028F7D0(void);
extern "C" void func_0028F7E0(void);
extern "C" void func_0067A730(void);
extern "C" void func_00688688(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_0028BCD0(void) {
    addiu sp, sp, -0x60
    lui v1, 0x3F80
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a2, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sw v1, 0x0(a0)
    sw v1, 0x0(a1)
    lw v1, 0x0(a3)
    slti v1, v1, 0x2
    bnez v1, L0028BF10
    daddu s0, a3, zero
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, 0xC(s0)
    jal func_00688688
    sub.s $f12, $f1, $f0
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    mov.s $f21, $f0
    lwc1 $f1, 0x18(s0)
    lwc1 $f0, 0x10(s0)
    jal func_00688688
    sub.s $f12, $f1, $f0
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lw v1, 0x58(s0)
    andi v1, v1, 0x4
    beqz v1, L0028BED0
    mov.s $f20, $f0
    lw v1, 0x0(s0)
    slti v1, v1, 0x3
    bnez v1, L0028BD84
    lw a0, 0x5C(s0)
    lw a0, 0x70(s0)
L0028BD84:
    addiu v1, zero, 0x3
    beql a0, v1, L0028BF14
    ld ra, 0x50(sp)
    addiu v1, zero, 0x2
    beq a0, v1, L0028BEA0
    nop
    addiu v1, zero, 0x1
    beq a0, v1, L0028BE60
    nop
    beqz a0, L0028BDB8
    nop
    b L0028BF10
    nop
L0028BDB8:
    jal func_0028F7D0
    nop
    jal func_0028F7E0
    mov.s $f22, $f0
    lw v1, 0x50(s0)
    mul.s $f2, $f22, $f0
    lw v0, 0x54(s0)
    mult v0, v1, v0
    mul.s $f0, $f21, $f20
    mtc1 v0, $f1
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
    jal func_0028F7D0
    nop
    lwc1 $f1, 0x50(s0)
    cvt.s.w $f1, $f1
    div.s $f1, $f1, $f21
    div.s $f0, $f0, $f1
    nop
    div.s $f0, $f22, $f0
    nop
    nop
    jal func_0028F7E0
    swc1 $f0, 0x0(s3)
    lwc1 $f1, 0x54(s0)
    cvt.s.w $f1, $f1
    div.s $f1, $f1, $f20
    div.s $f0, $f0, $f1
    nop
    div.s $f0, $f22, $f0
    nop
    nop
    b L0028BF10
    swc1 $f0, 0x0(s2)
L0028BE60:
    jal func_0028F7D0
    nop
    lwc1 $f1, 0x40(s1)
    nop
    div.s $f20, $f0, $f1
    nop
    nop
    jal func_0028F7E0
    nop
    nop
    nop
    div.s $f0, $f20, $f0
    nop
    nop
    b L0028BF10
    swc1 $f0, 0x0(s2)
L0028BEA0:
    jal func_0028F7E0
    nop
    lwc1 $f1, 0x40(s1)
    jal func_0028F7D0
    mul.s $f20, $f1, $f0
    nop
    nop
    div.s $f0, $f20, $f0
    nop
    nop
    b L0028BF10
    swc1 $f0, 0x0(s3)
L0028BED0:
    jal func_0028F7D0
    nop
    lwc1 $f1, 0x50(s0)
    cvt.s.w $f1, $f1
    div.s $f0, $f1, $f0
    nop
    div.s $f0, $f0, $f21
    nop
    nop
    jal func_0028F7E0
    swc1 $f0, 0x0(s3)
    lwc1 $f1, 0x54(s0)
    cvt.s.w $f1, $f1
    div.s $f0, $f1, $f0
    div.s $f0, $f0, $f20
    swc1 $f0, 0x0(s2)
L0028BF10:
    ld ra, 0x50(sp)
L0028BF14:
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

