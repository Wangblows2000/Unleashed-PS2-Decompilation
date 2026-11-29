/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00178630(void);
extern "C" void func_0017F480(void);
extern "C" void func_00183250(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_001856C0(void);
extern "C" void func_001D81D0(void);
extern "C" void func_001D8920(void);
extern "C" void func_001D8930(void);
extern "C" void func_001D8950(void);
extern "C" void func_001DC800(void);
extern "C" void func_001DC810(void);
extern "C" void func_001E5890(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001E70F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9B80(void);
extern "C" void func_001FA490(void);
extern "C" void func_002419C0(void);
extern "C" void func_00241BD0(void);
extern "C" void func_00241C40(void);
extern "C" void func_00241D30(void);
extern "C" void func_00242230(void);
extern "C" void func_00242760(void);
#pragma schedule off
extern "C" asm void func_002412F0(void) {
    addiu sp, sp, -0x1F0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_00241BD0
    daddu a0, s2, zero
    bnel v0, zero, L0024132C
    daddu a0, s1, zero
    b L002419A0
    addiu v0, zero, 0x1
L0024132C:
    jal func_001D8920
    nop
    daddu s0, v0, zero
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x2A
    beql v0, zero, L00241354
    daddu a0, s1, zero
    b L002419A0
    addiu v0, zero, 0x1
L00241354:
    jal func_001D8930
    sb zero, 0x61(s2)
    beql v0, zero, L00241374
    lw t9, 0x0(s0)
    jal func_001D8950
    daddu a0, s1, zero
    sb v0, 0x61(s2)
    lw t9, 0x0(s0)
L00241374:
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    lw t9, 0x0(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    srl a2, v0, 1
    daddu a0, s2, zero
    daddu a1, s0, zero
    addiu a3, sp, 0x1D0
    addiu t0, sp, 0x1C0
    jal func_002419C0
    addiu t1, sp, 0x1B0
    lw t9, 0x0(s0)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s0, zero
    mov.s $f12, $f0
    jal func_001DC810
    daddu a0, s1, zero
    addiu a0, sp, 0xF0
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0xE0
    jal func_00183250
    daddu a1, s1, zero
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0xF0
    jal func_000ED300
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal func_00183250
    sw v0, 0xFC(sp)
    jal func_001F93A0
    addiu a0, sp, 0xC0
    mov.s $f20, $f0
    jal func_0017F480
    daddu a0, s1, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    mtc1 zero, $f1
    nop
    adda.s $f1, $f12
    madd.s $f0, $f20, $f0
    c.le.s $f12, $f0
    bc1tl L0024149C
    mov.s $f12, $f0
L0024149C:
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x18(t9)
    jalr ra, t9
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    lw t9, 0x0(s0)
    lw t9, 0x28(t9)
    jalr ra, t9
    daddu a0, s0, zero
    mov.s $f12, $f0
    jal func_001DC800
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x19C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    lw t9, 0x0(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    srl a2, v0, 1
    daddu a0, s2, zero
    daddu a1, s0, zero
    addiu a3, sp, 0x190
    addiu t0, sp, 0x180
    jal func_002419C0
    addiu t1, sp, 0x170
    addiu a0, sp, 0x160
    addiu a1, sp, 0x170
    jal func_001F9310
    addiu a2, sp, 0x180
    addiu a0, sp, 0x120
    addiu a1, sp, 0x170
    addiu a2, sp, 0x180
    jal func_001F9B80
    addiu a3, sp, 0x160
    jal func_001D8930
    daddu a0, s1, zero
    bnel v0, zero, L002415DC
    daddu a0, s1, zero
    addiu a0, sp, 0xB0
    jal func_00183720
    daddu a1, s1, zero
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x170
    jal func_001F9300
    addiu a1, sp, 0xA0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L002415B0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002415B0:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    beqz v1, L002415D8
    sw v0, 0xBC(sp)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x170
L002415D8:
    daddu a0, s1, zero
L002415DC:
    jal func_001D8930
    nop
    beql v0, zero, L00241604
    addiu a0, s1, 0x120
    lwc1 $f12, -0x7DA4(gp)
    daddu a0, s2, zero
    daddu a1, s0, zero
    jal func_00241D30
    addiu a2, zero, 0x1
    addiu a0, s1, 0x120
L00241604:
    jal func_00178630
    addiu a1, zero, 0x10
    beql v0, zero, L0024162C
    daddu a0, s2, zero
    lwc1 $f12, -0x7D58(gp)
    daddu a0, s2, zero
    daddu a1, s0, zero
    jal func_00241D30
    daddu a2, zero, zero
    daddu a0, s2, zero
L0024162C:
    jal func_00242230
    daddu a1, s0, zero
    lbu v0, 0x60(s2)
    beql v0, zero, L00241660
    daddu a0, s1, zero
    addiu a0, sp, 0x60
    jal func_001FA490
    addiu a1, sp, 0x120
    daddu a0, s2, zero
    daddu a1, s0, zero
    jal func_00242760
    addiu a2, sp, 0x60
    daddu a0, s1, zero
L00241660:
    jal func_001D8930
    nop
    beql v0, zero, L00241748
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00241C40
    daddu a0, s2, zero
    beql v0, zero, L002416C4
    daddu a0, s1, zero
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    b L002419A0
    sw v1, 0x1DC(sp)
L002416C4:
    jal func_00184230
    nop
    lw a0, 0x114(s1)
    mov.s $f20, $f0
    addiu a1, sp, 0x1EC
    addiu a2, sp, 0x1E8
    jal func_00167510
    addiu a3, zero, 0x12E
    beql v0, zero, L002416FC
    lwc1 $f0, -0x4EB8(gp)
    jal func_00167660
    lw a0, 0x1EC(sp)
    lwc1 $f1, 0x1E8(sp)
    mul.s $f0, $f1, $f0
L002416FC:
    c.le.s $f20, $f0
    bc1fl L00241968
    addiu a0, s2, 0x20
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    b L002419A0
    sw v1, 0x1DC(sp)
L00241748:
    jal func_001E6A50
    nop
    beql v0, zero, L002417D8
    lw t9, 0x0(s0)
    daddu a1, s0, zero
    jal func_00241C40
    daddu a0, s2, zero
    beqz v0, L00241964
    nop
    jal func_001E6A50
    daddu a0, s1, zero
    beql v0, zero, L002417AC
    lui v0, 0x41A0
    lui v0, 0x41A0
    mtc1 v0, $f12
    jal func_001E70F0
    daddu a0, s1, zero
    bnez v0, L00241964
    nop
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s1, zero
    b L00241964
    nop
L002417AC:
    mtc1 v0, $f12
    jal func_001D81D0
    daddu a0, s1, zero
    bnez v0, L00241964
    nop
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s1, zero
    b L00241964
    nop
L002417D8:
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, s0, zero
    lw t9, 0x0(s0)
    mov.s $f20, $f0
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    bltzl v0, L0024180C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00241824
    cvt.s.w $f0, $f0
L0024180C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00241824:
    mul.s $f20, $f20, $f0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x170
    jal func_001F9310
    addiu a2, sp, 0x180
    addiu a0, sp, 0x50
    addiu a1, sp, 0x1A0
    jal func_000ED2F0
    addiu a2, sp, 0x190
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    abs.s $f1, $f0
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f0, $f0, $f20
    c.le.s $f1, $f0
    bc1tl L002418C4
    addiu a0, sp, 0x100
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x11C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    b L002419A0
    sw v1, 0x1DC(sp)
L002418C4:
    jal func_001835D0
    daddu a1, s1, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0x1E4
    addiu a2, sp, 0x1E0
    jal func_00167510
    addiu a3, zero, 0x1
    beql v0, zero, L002418F8
    lwc1 $f20, -0x4EB8(gp)
    jal func_00167660
    lw a0, 0x1E4(sp)
    lwc1 $f1, 0x1E0(sp)
    mul.s $f20, $f1, $f0
L002418F8:
    addiu a0, sp, 0x100
    jal func_001F9300
    addiu a1, sp, 0x180
    c.lt.s $f0, $f20
    bc1fl L00241958
    lui v0, 0x85
    lui v0, 0x3E80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s1, zero
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    b L002419A0
    sw v1, 0x1DC(sp)
L00241958:
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
L00241964:
    addiu a0, s2, 0x20
L00241968:
    jal func_001FA490
    addiu a1, sp, 0x120
    addiu v0, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sb v0, 0x60(s2)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
L002419A0:
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

