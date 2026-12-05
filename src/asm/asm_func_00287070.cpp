/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000FEA60(void);
extern "C" void func_00280F70(void);
extern "C" void func_00282810(void);
extern "C" void func_00282BD0(void);
extern "C" void func_002864C0(void);
extern "C" void func_00286520(void);
extern "C" void func_002884B0(void);
extern "C" void func_002896A0(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_00287070(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0xC(a0)
    beqz v1, L002875C8
    mov.s $f20, $f12
    lui v1, 0x76
    lui v0, 0x76
    ld v1, -0x1D30(v1)
    lwc1 $f0, -0x1D28(v0)
    sd v1, 0xA0(sp)
    swc1 $f0, 0xA8(sp)
    lw s0, 0x1C(s4)
    b L002870E4
    addiu s1, s4, 0x18
L002870C4:
    daddu a1, s4, zero
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    jal func_0053A030
    addiu t9, sp, 0xA0
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    lw s0, 0x4(v0)
L002870E4:
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    bnel v0, s1, L002870C4
    dsll32 v0, s0, 0
    lw v0, 0x4C(s4)
    b L00287158
    sw v0, 0xEC(sp)
L00287100:
    jal func_002864C0
    addiu a0, v1, 0x10
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    daddu a1, s4, zero
    bnel v0, zero, L00287150
    addiu a0, sp, 0xEC
    lw s0, 0xEC(sp)
    jal func_000FEA60
    addiu a0, sp, 0xEC
    dsll32 v0, s0, 0
    addiu a0, s4, 0x40
    dsra32 v0, v0, 0
    addiu a1, sp, 0xD4
    jal func_002884B0
    sw v0, 0xD4(sp)
    b L0028715C
    lw v1, 0xEC(sp)
L00287150:
    jal func_000FEA60
    nop
L00287158:
    lw v1, 0xEC(sp)
L0028715C:
    addiu v0, s4, 0x44
    bne v1, v0, L00287100
    nop
    lwc1 $f1, 0x90(s4)
    lwc1 $f0, 0xA0(s4)
    c.lt.s $f1, $f0
    bc1tl L00287274
    lwc1 $f1, 0x90(s4)
    lwc1 $f1, 0x98(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L00287270
    nop
    lw t9, 0xB4(s4)
    addiu a0, s4, 0xB4
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a1, s4, zero
    lui v1, 0x76
    lui v0, 0x76
    ld v1, -0x1D20(v1)
    lwc1 $f0, -0x1D18(v0)
    sd v1, 0x90(sp)
    swc1 $f0, 0x98(sp)
    lw s0, 0x1C(s4)
    b L002871EC
    addiu s1, s4, 0x18
L002871CC:
    daddu a1, s4, zero
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    jal func_0053A030
    addiu t9, sp, 0x90
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    lw s0, 0x4(v0)
L002871EC:
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    bnel v0, s1, L002871CC
    dsll32 v0, s0, 0
    lw v0, 0x2C(s4)
    b L00287260
    sw v0, 0xE8(sp)
L00287208:
    jal func_002864C0
    addiu a0, v1, 0x10
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    daddu a1, s4, zero
    bnel v0, zero, L00287258
    addiu a0, sp, 0xE8
    lw s0, 0xE8(sp)
    jal func_000FEA60
    addiu a0, sp, 0xE8
    dsll32 v0, s0, 0
    addiu a0, s4, 0x20
    dsra32 v0, v0, 0
    addiu a1, sp, 0xCC
    jal func_002884B0
    sw v0, 0xCC(sp)
    b L00287264
    lw v1, 0xE8(sp)
L00287258:
    jal func_000FEA60
    nop
L00287260:
    lw v1, 0xE8(sp)
L00287264:
    addiu v0, s4, 0x24
    bne v1, v0, L00287208
    nop
L00287270:
    lwc1 $f1, 0x90(s4)
L00287274:
    lwc1 $f0, 0x9C(s4)
    c.le.s $f1, $f0
    bc1fl L0028737C
    lw v1, 0x84(s4)
    lwc1 $f1, 0x98(s4)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L00287378
    nop
    lw t9, 0xB4(s4)
    addiu a0, s4, 0xB4
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a1, s4, zero
    lui v1, 0x76
    lui v0, 0x76
    ld v1, -0x1D10(v1)
    lwc1 $f0, -0x1D08(v0)
    sd v1, 0x80(sp)
    swc1 $f0, 0x88(sp)
    lw s0, 0x1C(s4)
    b L002872F4
    addiu s1, s4, 0x18
L002872D4:
    daddu a1, s4, zero
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    jal func_0053A030
    addiu t9, sp, 0x80
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    lw s0, 0x4(v0)
L002872F4:
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    bnel v0, s1, L002872D4
    dsll32 v0, s0, 0
    lw v0, 0x3C(s4)
    b L00287368
    sw v0, 0xE4(sp)
L00287310:
    jal func_002864C0
    addiu a0, v1, 0x10
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    daddu a1, s4, zero
    bnel v0, zero, L00287360
    addiu a0, sp, 0xE4
    lw s0, 0xE4(sp)
    jal func_000FEA60
    addiu a0, sp, 0xE4
    dsll32 v0, s0, 0
    addiu a0, s4, 0x30
    dsra32 v0, v0, 0
    addiu a1, sp, 0xC4
    jal func_002884B0
    sw v0, 0xC4(sp)
    b L0028736C
    lw v1, 0xE4(sp)
L00287360:
    jal func_000FEA60
    nop
L00287368:
    lw v1, 0xE4(sp)
L0028736C:
    addiu v0, s4, 0x34
    bne v1, v0, L00287310
    nop
L00287378:
    lw v1, 0x84(s4)
L0028737C:
    daddu s3, zero, zero
    beqz v1, L002873A0
    daddu s2, zero, zero
    lw v0, 0xC(s4)
    lw v0, 0x0(v0)
    slti v0, v0, 0x3
    bnez v0, L002873A0
    lw s3, 0xC(v1)
    lw s2, 0x10(v1)
L002873A0:
    addiu a0, s4, 0xA4
    jal func_00286520
    daddu s1, zero, zero
    beql v0, zero, L002873C8
    lw a0, 0xAC(s4)
    jal func_002864C0
    addiu a0, s4, 0xA4
    lw v0, 0x34(v0)
    b L002873E0
    lw s1, 0xC(v0)
L002873C8:
    beql a0, zero, L002873E4
    lw v0, 0x88(s4)
    jal func_00280F70
    nop
    lw v0, 0xAC(s4)
    lw s1, 0xC(v0)
L002873E0:
    lw v0, 0x88(s4)
L002873E4:
    beqz v0, L002873F0
    daddu s0, zero, zero
    lw s0, 0xC(v0)
L002873F0:
    lw v0, 0xE0(s4)
    b L00287414
    sw v0, 0xE0(sp)
L002873FC:
    jal func_002864C0
    addiu a0, v1, 0x14
    jal func_00282BD0
    daddu a0, v0, zero
    jal func_000FEA60
    addiu a0, sp, 0xE0
L00287414:
    lw v1, 0xE0(sp)
    addiu v0, s4, 0xD8
    bne v1, v0, L002873FC
    nop
    lw v0, 0x8C(s4)
    lwc1 $f12, 0x94(s4)
    lw a1, 0xC(s4)
    daddu a2, s3, zero
    daddu a3, s2, zero
    daddu t0, s0, zero
    lw a0, 0xC(v0)
    jal func_002896A0
    daddu t1, s1, zero
    lui a0, 0x76
    lui v1, 0x76
    ld a0, -0x1D00(a0)
    lwc1 $f0, -0x1CF8(v1)
    sd a0, 0x70(sp)
    swc1 $f0, 0x78(sp)
    lw s0, 0x1C(s4)
    b L0028748C
    addiu s1, s4, 0x18
L0028746C:
    daddu a1, s4, zero
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    jal func_0053A030
    addiu t9, sp, 0x70
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    lw s0, 0x4(v1)
L0028748C:
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    bnel v1, s1, L0028746C
    dsll32 v0, s0, 0
    lw v1, 0x5C(s4)
    b L00287500
    sw v1, 0xDC(sp)
L002874A8:
    jal func_002864C0
    addiu a0, a0, 0x10
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    daddu a1, s4, zero
    bnel v0, zero, L002874F8
    addiu a0, sp, 0xDC
    lw s0, 0xDC(sp)
    jal func_000FEA60
    addiu a0, sp, 0xDC
    dsll32 v0, s0, 0
    addiu a0, s4, 0x50
    dsra32 v0, v0, 0
    addiu a1, sp, 0xBC
    jal func_002884B0
    sw v0, 0xBC(sp)
    b L00287504
    lw a0, 0xDC(sp)
L002874F8:
    jal func_000FEA60
    nop
L00287500:
    lw a0, 0xDC(sp)
L00287504:
    addiu v1, s4, 0x54
    bne a0, v1, L002874A8
    nop
    lw v1, 0xB0(s4)
    bnel v1, zero, L0028757C
    lw v1, 0xE0(s4)
    lwc1 $f1, 0x94(s4)
    mtc1 zero, $f0
    nop
    swc1 $f1, 0x90(s4)
    lw v1, 0xC(s4)
    lwc1 $f1, 0x94(s4)
    lwc1 $f3, 0x98(s4)
    lwc1 $f2, 0x8(v1)
    adda.s $f0, $f1
    mul.s $f0, $f3, $f2
    madd.s $f0, $f20, $f0
    swc1 $f0, 0x94(s4)
    lwc1 $f0, 0xA0(s4)
    lwc1 $f1, 0x94(s4)
    c.le.s $f1, $f0
    bc1tl L00287568
    lwc1 $f0, 0x9C(s4)
    b L00287578
    swc1 $f0, 0x94(s4)
L00287568:
    c.lt.s $f1, $f0
    bc1f L00287578
    nop
    swc1 $f0, 0x94(s4)
L00287578:
    lw v1, 0xE0(s4)
L0028757C:
    b L002875B8
    sw v1, 0xE0(sp)
L00287584:
    jal func_002864C0
    addiu a0, a0, 0x14
    lw v0, 0x14(v0)
    beql v0, zero, L002875B0
    addiu a0, sp, 0xE0
    lw v0, 0xE0(sp)
    jal func_002864C0
    addiu a0, v0, 0x14
    jal func_00282810
    daddu a0, v0, zero
    addiu a0, sp, 0xE0
L002875B0:
    jal func_000FEA60
    nop
L002875B8:
    lw a0, 0xE0(sp)
    addiu v1, s4, 0xD8
    bne a0, v1, L00287584
    nop
L002875C8:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

