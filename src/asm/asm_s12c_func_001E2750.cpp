/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00167510(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void func_001E8710(void);
extern "C" void func_001E9900(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_001E2750(void) {
    addiu sp, sp, -0x1B0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw s2, -0x4D98(gp)
    daddu s0, a1, zero
    jal func_00193BA0
    addiu a0, sp, 0x150
    dsll32 s2, s2, 0
    addiu a0, sp, 0xA0
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0xA0
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L001E27C8
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L001E27C8:
    addiu a0, sp, 0xA0
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0xA0(sp)
    addiu a0, sp, 0x160
    jal func_00193BA0
    sq v0, 0x150(sp)
    dsll32 s2, s0, 0
    addiu a0, sp, 0x90
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x90
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L001E2838
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L001E2838:
    addiu a0, sp, 0x90
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x90(sp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x150
    jal func_001E8710
    sq v0, 0x160(sp)
    beql v0, zero, L001E28AC
    lw s2, -0x4D94(gp)
    lw a0, 0x114(s1)
    addiu a1, sp, 0x1A0
    addiu a2, sp, 0x19C
    jal func_00167510
    addiu a3, zero, 0x64
    beql v0, zero, L001E28A4
    lw v0, -0x502C(gp)
    jal func_001E9900
    lw a0, 0x1A0(sp)
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    lwc1 $f0, 0x19C(sp)
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
L001E28A4:
    b L001E2B20
    ld ra, 0x30(sp)
L001E28AC:
    jal func_00193BA0
    addiu a0, sp, 0x130
    dsll32 s2, s2, 0
    addiu a0, sp, 0x80
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x80
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L001E2904
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L001E2904:
    addiu a0, sp, 0x80
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x80(sp)
    addiu a0, sp, 0x140
    jal func_00193BA0
    sq v0, 0x130(sp)
    dsll32 s2, s0, 0
    addiu a0, sp, 0x70
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x70
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L001E2974
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L001E2974:
    addiu a0, sp, 0x70
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x70(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x130
    jal func_001E8710
    sq v0, 0x140(sp)
    beql v0, zero, L001E29E8
    lw s2, -0x4D90(gp)
    lw a0, 0x114(s1)
    addiu a1, sp, 0x18C
    addiu a2, sp, 0x188
    jal func_00167510
    addiu a3, zero, 0x65
    beql v0, zero, L001E29E0
    lw v0, -0x502C(gp)
    jal func_001E9900
    lw a0, 0x18C(sp)
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    lwc1 $f0, 0x188(sp)
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
L001E29E0:
    b L001E2B1C
    nop
L001E29E8:
    jal func_00193BA0
    addiu a0, sp, 0x110
    dsll32 s2, s2, 0
    addiu a0, sp, 0x60
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x60
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L001E2A40
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
L001E2A40:
    addiu a0, sp, 0x60
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x60(sp)
    addiu a0, sp, 0x120
    jal func_00193BA0
    sq v0, 0x110(sp)
    dsll32 s0, s0, 0
    addiu a0, sp, 0x50
    jal func_00193BA0
    dsra32 s0, s0, 0
    jal func_00193B70
    addiu a0, sp, 0x50
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L001E2AB0
    dsll32 a1, s0, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s0, 0
L001E2AB0:
    addiu a0, sp, 0x50
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x50(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x110
    jal func_001E8710
    sq v0, 0x120(sp)
    beql v0, zero, L001E2B1C
    daddu v0, zero, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0x178
    addiu a2, sp, 0x174
    jal func_00167510
    addiu a3, zero, 0x66
    beql v0, zero, L001E2B1C
    lw v0, -0x502C(gp)
    jal func_001E9900
    lw a0, 0x178(sp)
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    lwc1 $f0, 0x174(sp)
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
L001E2B1C:
    ld ra, 0x30(sp)
L001E2B20:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1B0
}
#pragma schedule on

