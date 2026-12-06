/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_00219E90(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317400(void);
extern "C" void func_00317410(void);
extern "C" void func_003432D0(void);
extern "C" void func_00348710(void);
extern "C" void func_00348BB0(void);
extern "C" void func_00348E40(void);
extern "C" void func_003E43A0(void);
extern "C" void func_003E43E0(void);
extern "C" void func_00420340(void);
extern "C" void func_00420460(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_00681230(void);
extern "C" asm void func_003DE680(void) {
    addiu sp, sp, -0x100
    sd ra, 0x90(sp)
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lbu v1, 0x904(a0)
    beqz v1, L_003DE6CC
    daddu s4, a0, zero
    b L_003DE6D8
    sb zero, 0x904(s4)
L_003DE6CC:
    addiu v1, zero, 0x1
    b L_003DE8FC
    sb v1, 0x904(s4)
L_003DE6D8:
    lwc1 $f0, -0x6058(gp)
    lui v0, 0x4400
    mtc1 v0, $f1
    lw a0, 0x2DC(s4)
    lwc1 $f21, -0x6054(gp)
    jal func_003432D0
    mul.s $f22, $f1, $f0
    jal func_003432D0
    lw a0, 0x2E0(s4)
    lw v1, 0x92C(s4)
    sltiu at, v1, 0x4
    beqz at, L_003DE710
    addiu s5, zero, 0x4
    daddu s5, v1, zero
L_003DE710:
    b L_003DE8F0
    daddu s3, zero, zero
L_003DE718:
    dsll32 v1, a0, 27
    dsrl32 v1, v1, 31
    beqz v1, L_003DE754
    nop
    dsll32 v1, a0, 26
    dsrl32 v1, v1, 31
    beqz v1, L_003DE74C
    nop
    addiu v1, s5, -0x1
    bne s3, v1, L_003DE754
    nop
    b L_003DE8F0
    addiu s3, s3, 0x1
L_003DE74C:
    beqz s3, L_003DE8EC
    nop
L_003DE754:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a3, s3, 0x1
    addiu a0, sp, 0xD0
    addiu a1, a1, 0x48F0
    jal func_00681230
    addiu a2, a2, 0x48A0
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a1, s4, 0x4FC
    addiu a2, sp, 0xD0
    jal func_00219E90
    addiu a3, a3, 0x4AF0
    lw s0, 0x918(s4)
    daddu a0, s4, zero
    jal func_003E43E0
    daddu a1, s0, zero
    daddu s6, v0, zero
    daddu a0, s4, zero
    jal func_003E43A0
    daddu a1, s0, zero
    jal func_00420340
    daddu s1, v0, zero
    lbu a2, 0x90C(s4)
    andi a3, s1, 0xFF
    daddu a1, v0, zero
    jal func_00420460
    addiu a0, sp, 0xA0
    lw s2, 0x90C(s4)
    daddu a0, s4, zero
    jal func_003E43A0
    daddu a1, s3, zero
    jal func_0047D8A0
    daddu s1, v0, zero
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L_003DE800
    lwc1 $f24, -0x609C(gp)
    lwc1 $f23, -0x60A8(gp)
    b L_003DE804
    lwc1 $f24, -0x60A4(gp)
L_003DE800:
    lwc1 $f23, -0x60A0(gp)
L_003DE804:
    bltzl s0, L_003DE888
    addiu a0, sp, 0xF8
    addiu v0, s0, 0x1
    bne s3, v0, L_003DE884
    nop
    addiu v0, zero, 0x2
    beq s6, v0, L_003DE884
    nop
    jal func_00317400
    addiu a0, sp, 0xF8
    sub.s $f20, $f0, $f22
    jal func_00317410
    addiu a0, sp, 0xF8
    sub.s $f13, $f0, $f21
    lw a0, 0x2E0(s4)
    daddu a1, s2, zero
    daddu a2, s1, zero
    daddu a3, zero, zero
    jal func_00348710
    mov.s $f12, $f20
    lw a0, 0x2E0(s4)
    mov.s $f12, $f23
    daddu a1, s2, zero
    jal func_00348E40
    daddu a2, s1, zero
    lw a0, 0x2E0(s4)
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_00348BB0
    mov.s $f12, $f24
    b L_003DE8E4
    addiu a0, sp, 0xF8
L_003DE884:
    addiu a0, sp, 0xF8
L_003DE888:
    jal func_00317400
    nop
    sub.s $f20, $f0, $f22
    jal func_00317410
    addiu a0, sp, 0xF8
    sub.s $f13, $f0, $f21
    lw a0, 0x2DC(s4)
    daddu a1, s2, zero
    daddu a2, s1, zero
    daddu a3, zero, zero
    jal func_00348710
    mov.s $f12, $f20
    lw a0, 0x2DC(s4)
    mov.s $f12, $f23
    daddu a1, s2, zero
    jal func_00348E40
    daddu a2, s1, zero
    lw a0, 0x2DC(s4)
    daddu a1, s2, zero
    daddu a2, s1, zero
    jal func_00348BB0
    mov.s $f12, $f24
    addiu a0, sp, 0xF8
L_003DE8E4:
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
L_003DE8EC:
    addiu s3, s3, 0x1
L_003DE8F0:
    sltu v1, s3, s5
    bnel v1, zero, L_003DE718
    lbu a0, 0x8D8(s4)
L_003DE8FC:
    ld ra, 0x90(sp)
    lwc1 $f24, 0x10(sp)
    lq s6, 0x80(sp)
    lwc1 $f23, 0xC(sp)
    lq s5, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s4, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x100
}
