/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA090(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFB20(void);
extern "C" void func_002AFBD0(void);
extern "C" void func_003F7DD0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00114360(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, t0, zero
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a3, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, t1, zero
    beqz s3, L001146FC
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0x180
    jal func_001FA490
    daddu a1, s2, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x140
    mtc1 v0, $f20
    jal func_001FA0A0
    daddu s6, zero, zero
    lw v1, 0x8(s4)
    bgezl v1, L001146DC
    lw t9, 0x60(s4)
    lui s0, 0x7B
    daddu s7, zero, zero
    addiu s0, s0, -0x6000
    b L00114450
    daddu a1, zero, zero
    lw a0, 0x8(s0)
L001143F0:
    lw v1, 0x4(s4)
    bnel a0, v1, L0011444C
    addiu a1, a1, 0x1
    lw v1, 0x14(s0)
    beqz v1, L0011445C
    addiu s7, zero, 0x1
    sw v1, 0xC(s4)
    lwc1 $f12, 0x18(s0)
    lui v1, 0x3F80
    lw a0, 0x1C(s0)
    mtc1 v1, $f0
    nop
    c.eq.s $f0, $f12
    bc1t L0011443C
    sw a0, 0x10(s4)
    addiu a0, sp, 0x140
    mov.s $f13, $f12
    jal func_001FA090
    mov.s $f14, $f12
L0011443C:
    lwc1 $f20, 0x24(s0)
    b L0011445C
    lw s6, 0x20(s0)
    addiu a1, a1, 0x1
L0011444C:
    addiu s0, s0, 0x28
L00114450:
    slti v1, a1, 0x20
    bnel v1, zero, L001143F0
    lw a0, 0x8(s0)
L0011445C:
    lw a0, 0x4(s4)
    addiu v1, zero, 0x22
    beql a0, v1, L001145A0
    addiu v1, zero, 0x1
    addiu v1, zero, 0x21
    beql a0, v1, L00114574
    addiu v1, zero, 0x1
    addiu v1, zero, 0x20
    beql a0, v1, L00114548
    addiu v1, zero, 0x1
    addiu v1, zero, 0x1F
    beql a0, v1, L0011451C
    addiu v1, zero, 0x1
    addiu v1, zero, 0x5
    beql a0, v1, L001144EC
    addiu v1, zero, 0x1
    addiu v1, zero, 0x2
    beql a0, v1, L001144B4
    addiu a0, sp, 0xF0
    b L001145C8
    nop
    addiu a0, sp, 0xF0
L001144B4:
    jal func_001F9D00
    addiu a1, sp, 0x180
    lwc1 $f1, 0xF4(sp)
    addiu a0, sp, 0x180
    lwc1 $f0, -0x7510(gp)
    addiu a1, sp, 0xF0
    add.s $f0, $f1, $f0
    jal func_001F9D70
    swc1 $f0, 0xF4(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L001145C8
    sw v1, 0xFC(sp)
    addiu v1, zero, 0x1
L001144EC:
    bnel s3, v1, L00114784
    ld ra, 0xA0(sp)
    daddu a0, s5, zero
    daddu a1, s2, zero
    jal func_003F7DD0
    daddu a2, fp, zero
    lui v1, 0x7FFF
    ori v1, v1, 0xFFFF
    sw v1, 0x8(s4)
    b L00114780
    nop
    addiu v1, zero, 0x1
L0011451C:
    bne s3, v1, L00114780
    nop
    daddu a1, s1, zero
    jal func_001FA490
    addiu a0, sp, 0x100
    lui v1, 0x7FFF
    ori v1, v1, 0xFFFF
    sw v1, 0x8(s4)
    b L00114780
    nop
    addiu v1, zero, 0x1
L00114548:
    bne s3, v1, L00114780
    nop
    daddu a1, s1, zero
    jal func_001FA490
    addiu a0, sp, 0x100
    lui v1, 0x7FFF
    ori v1, v1, 0xFFFF
    sw v1, 0x8(s4)
    b L00114780
    nop
    addiu v1, zero, 0x1
L00114574:
    bne s3, v1, L00114780
    nop
    daddu a1, s1, zero
    jal func_001FA490
    addiu a0, sp, 0x100
    lui v1, 0x7FFF
    ori v1, v1, 0xFFFF
    sw v1, 0x8(s4)
    b L00114780
    nop
    addiu v1, zero, 0x1
L001145A0:
    bne s3, v1, L00114780
    nop
    daddu a1, s1, zero
    jal func_001FA490
    addiu a0, sp, 0x100
    lui v1, 0x7FFF
    ori v1, v1, 0xFFFF
    sw v1, 0x8(s4)
    b L00114780
    nop
L001145C8:
    beqz s7, L00114780
    nop
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x180
    jal func_001FA500
    addiu a2, sp, 0x140
    addiu a0, sp, 0x180
    jal func_001FA490
    addiu a1, sp, 0xB0
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00114644
    lw v0, 0x10(s4)
    lb v0, -0x5284(gp)
    bnez v0, L00114634
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x450
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00114634:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw v0, 0x10(s4)
L00114644:
    daddu a3, s5, zero
    lw a0, -0x4D3C(gp)
    addiu a2, sp, 0x180
    lw a1, 0xC(s4)
    jal func_002AF780
    sltu t0, zero, v0
    beqz s6, L00114780
    sw v0, 0x8(s4)
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L001146BC
    lw a1, 0x8(s4)
    lb v0, -0x5284(gp)
    bnez v0, L001146AC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x450
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L001146AC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x8(s4)
L001146BC:
    mov.s $f12, $f20
    lw a0, -0x4D3C(gp)
    daddu a2, zero, zero
    jal func_002AFB20
    addiu a3, zero, 0x2
    b L00114780
    nop
    lw t9, 0x60(s4)
L001146DC:
    lwc1 $f12, -0x75C8(gp)
    daddu a1, s2, zero
    daddu a2, s5, zero
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
    b L00114780
    nop
L001146FC:
    lw a0, 0x8(s4)
    bltzl a0, L0011477C
    addiu v1, zero, -0x1
    lui v1, 0x7FFF
    ori v1, v1, 0xFFFF
    beq a0, v1, L00114778
    nop
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00114770
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00114760
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x450
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00114760:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00114770:
    jal func_002AFBD0
    lw a1, 0x8(s4)
L00114778:
    addiu v1, zero, -0x1
L0011477C:
    sw v1, 0x8(s4)
L00114780:
    ld ra, 0xA0(sp)
L00114784:
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

