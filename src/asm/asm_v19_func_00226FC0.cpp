/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00226AB0(void);
extern "C" void func_002359F0(void);
#pragma schedule off
extern "C" asm void func_00226FC0(void) {
    addiu sp, sp, -0x120
    sd ra, 0xB0(sp)
    sq fp, 0xA0(sp)
    sq s7, 0x90(sp)
    sq s6, 0x80(sp)
    daddu s7, a2, zero
    sq s5, 0x70(sp)
    daddu s6, a1, zero
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    sll a0, t0, 6
    sq s0, 0x20(sp)
    daddu s2, t1, zero
    swc1 $f22, 0x18(sp)
    lw fp, 0x120(sp)
    swc1 $f21, 0x14(sp)
    daddu s1, t2, zero
    swc1 $f20, 0x10(sp)
    daddu s0, t3, zero
    lw a1, 0x0(a1)
    lw v1, 0x0(a2)
    addu s5, a1, a0
    bltz a3, L00227038
    addu s4, v1, a0
    mtc1 a3, $f0
    b L00227054
    cvt.s.w $f1, $f0
L00227038:
    srl a0, a3, 1
    andi v1, a3, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00227054:
    lw v1, 0x0(fp)
    bltzl v1, L0022706C
    srl a0, v1, 1
    mtc1 v1, $f0
    b L00227084
    cvt.s.w $f0, $f0
L0022706C:
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00227084:
    nop
    nop
    sll v1, a3, 6
    addu v1, a1, v1
    addiu a0, zero, 0x1
    lw v1, 0x0(v1)
    bne v1, a0, L00227124
    div.s $f21, $f1, $f0
    lw v1, 0x0(s5)
    bnel v1, a0, L00227128
    lw s4, 0x8(fp)
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x11C(sp)
    lw v0, 0x130(sp)
    addiu a2, s5, 0x10
    addiu a3, s4, 0x10
    daddu t1, s0, zero
    daddu t2, s1, zero
    daddu a1, s2, zero
    sd v0, 0x0(sp)
    mov.s $f12, $f21
    lbu t3, 0x128(sp)
    lw a0, 0x0(s3)
    jal func_00226AB0
    addiu t0, sp, 0x110
    lw v0, 0x0(s3)
    daddu a1, s2, zero
    addiu a0, sp, 0xD0
    addiu a2, sp, 0x110
    addiu v0, v0, 0x2C
    jal func_000DB420
    sw v0, 0x0(s3)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    b L002272D8
    sw v1, 0x11C(sp)
L00227124:
    lw s4, 0x8(fp)
L00227128:
    b L002272CC
    daddu s5, zero, zero
L00227130:
    bltz v0, L00227144
    lwc1 $f20, 0x4(fp)
    mtc1 v0, $f0
    b L00227160
    cvt.s.w $f0, $f0
L00227144:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00227160:
    bltz s4, L00227174
    mul.s $f1, $f20, $f0
    mtc1 s4, $f0
    b L00227190
    cvt.s.w $f0, $f0
L00227174:
    srl v1, s4, 1
    andi v0, s4, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00227190:
    nop
    nop
    div.s $f0, $f1, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x100
    sw v0, 0x10C(sp)
    jal func_001F94C0
    add.s $f22, $f21, $f0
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
    daddu a0, s6, zero
    addiu a1, sp, 0x100
    jal func_002359F0
    mov.s $f12, $f22
    mov.s $f12, $f22
    daddu a0, s7, zero
    jal func_002359F0
    addiu a1, sp, 0xF0
    bltzl s5, L00227210
    srl v1, s5, 1
    mtc1 s5, $f0
    b L00227228
    cvt.s.w $f0, $f0
L00227210:
    andi v0, s5, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00227228:
    bltz s4, L0022723C
    mul.s $f1, $f20, $f0
    mtc1 s4, $f0
    b L00227258
    cvt.s.w $f0, $f0
L0022723C:
    srl v1, s4, 1
    andi v0, s4, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00227258:
    nop
    nop
    div.s $f0, $f1, $f0
    lw v0, 0x130(sp)
    daddu a1, s2, zero
    addiu a2, sp, 0x100
    addiu a3, sp, 0xF0
    addiu t0, sp, 0xE0
    sd v0, 0x0(sp)
    daddu t1, s0, zero
    lw a0, 0x0(s3)
    daddu t2, s1, zero
    lbu t3, 0x128(sp)
    jal func_00226AB0
    add.s $f12, $f21, $f0
    lw v0, 0x0(s3)
    addiu a0, sp, 0xC0
    daddu a1, s2, zero
    addiu a2, sp, 0xE0
    addiu v0, v0, 0x2C
    jal func_000DB420
    sw v0, 0x0(s3)
    lui v1, 0x85
    addiu s5, s5, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    sw v1, 0x10C(sp)
L002272CC:
    sltu v1, s5, s4
    bnel v1, zero, L00227130
    addiu v0, s5, 0x1
L002272D8:
    ld ra, 0xB0(sp)
    lwc1 $f22, 0x18(sp)
    lq fp, 0xA0(sp)
    lwc1 $f21, 0x14(sp)
    lq s7, 0x90(sp)
    lwc1 $f20, 0x10(sp)
    lq s6, 0x80(sp)
    lq s5, 0x70(sp)
    lq s4, 0x60(sp)
    lq s3, 0x50(sp)
    lq s2, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

