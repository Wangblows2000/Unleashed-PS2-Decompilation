/* ASM FALLBACK: large stack-local collision query objects and scoped locks not reproduced in C */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_000FEA60(void);
extern "C" void func_00194480(void);
extern "C" void func_00194770(void);
extern "C" void func_001F1180(void);
extern "C" void func_001F12E0(void);
extern "C" void func_001F1AE0(void);
extern "C" void func_001FACF0(void);
extern "C" void func_001FD810(void);
extern "C" void func_001FDD40(void);
extern "C" void func_001FE1E0(void);
extern "C" void func_0054A410(void);
extern "C" void func_0054A4D0(void);
extern "C" void func_005F38B0(void);
extern "C" void func_005F38C0(void);
#pragma schedule off
extern "C" asm void func_001FD8A0(void) {
    addiu sp, sp, -0x450
    lui v0, 0x3400
    sd ra, 0x60(sp)
    lwc1 $f0, -0x7E90(gp)
    sq s5, 0x50(sp)
    lwc1 $f1, -0x7EE4(gp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    sw v0, 0x410(sp)
    lui a3, 0x86
    sw v0, 0x414(sp)
    addiu a3, a3, -0xF30
    addiu v0, sp, 0x270
    daddu s0, t0, zero
    addiu a2, v0, 0x10
    daddu a1, s1, zero
    lui v0, 0x8000
    ori v1, v0, 0x8
    addiu v0, sp, 0xD0
    lwc1 $f3, 0x3C(a0)
    addiu v0, v0, 0x10
    lwc1 $f2, 0x40(a0)
    add.s $f2, $f3, $f2
    sw a3, 0x260(sp)
    sw a3, 0xC0(sp)
    addiu a0, sp, 0xB0
    swc1 $f0, 0x264(sp)
    swc1 $f0, 0xC4(sp)
    sw a2, 0x270(sp)
    sw v0, 0xD0(sp)
    swc1 $f1, 0x410(sp)
    sw zero, 0x274(sp)
    swc1 $f2, 0x414(sp)
    sw zero, 0xD4(sp)
    sw v1, 0x278(sp)
    sw v1, 0xD8(sp)
    sw zero, 0x274(sp)
    sw zero, 0xD4(sp)
    swc1 $f0, 0x264(sp)
    jal func_001F1180
    swc1 $f0, 0xC4(sp)
    lwc1 $f0, 0xB8(sp)
    lwc1 $f2, 0xB0(sp)
    lwc1 $f1, 0xB4(sp)
    swc1 $f0, 0x408(sp)
    lwc1 $f0, 0xBC(sp)
    swc1 $f2, 0x400(sp)
    swc1 $f1, 0x404(sp)
    beqz s0, L001FDA3C
    swc1 $f0, 0x40C(sp)
    jal func_001FACF0
    daddu a0, s4, zero
    lw a0, 0x8(v0)
    beqz a0, L001FD9A0
    sw a0, 0x44C(sp)
    jal func_005F38B0
    nop
L001FD9A0:
    jal func_001FACF0
    daddu a0, s4, zero
    lw s5, 0x8(v0)
    beqz s5, L001FD9C8
    sw s5, 0x448(sp)
    jal func_0054A410
    addiu a0, s5, 0x98
    lw v0, 0x54(s5)
    jal func_0054A410
    addiu a0, v0, 0x8
L001FD9C8:
    jal func_001FACF0
    daddu a0, s4, zero
    daddu s5, v0, zero
    addiu a0, sp, 0xA0
    jal func_001F1180
    daddu a1, s2, zero
    lw t9, 0x0(s5)
    daddu a0, s5, zero
    addiu a1, sp, 0xA0
    addiu a2, sp, 0x400
    addiu a3, sp, 0x260
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0xC0
    lw s5, 0x448(sp)
    beql s5, zero, L001FDA24
    lw a0, 0x44C(sp)
    lw v0, 0x54(s5)
    jal func_0054A4D0
    addiu a0, v0, 0x8
    jal func_0054A4D0
    addiu a0, s5, 0x98
    lw a0, 0x44C(sp)
L001FDA24:
    beql a0, zero, L001FDA78
    lw v0, 0x274(sp)
    jal func_005F38C0
    nop
    b L001FDA74
    nop
L001FDA3C:
    jal func_001FACF0
    daddu a0, s4, zero
    daddu s5, v0, zero
    addiu a0, sp, 0x90
    jal func_001F1180
    daddu a1, s2, zero
    lw t9, 0x0(s5)
    daddu a0, s5, zero
    addiu a1, sp, 0x90
    addiu a2, sp, 0x400
    addiu a3, sp, 0x260
    lw t9, 0x3C(t9)
    jalr ra, t9
    daddu t0, zero, zero
L001FDA74:
    lw v0, 0x274(sp)
L001FDA78:
    slt v0, zero, v0
    beql v0, zero, L001FDACC
    daddu a0, s3, zero
    daddu a1, s1, zero
    daddu a2, s2, zero
    jal func_000ED2F0
    addiu a0, sp, 0x70
    lw s2, 0x274(sp)
    addiu a0, sp, 0x80
    lw s1, 0x270(sp)
    jal func_001F1180
    addiu a1, sp, 0x70
    daddu a0, s4, zero
    daddu a1, s1, zero
    daddu a2, s2, zero
    jal func_001FE1E0
    addiu a3, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    daddu a0, s3, zero
L001FDACC:
    jal func_001F12E0
    addiu a1, sp, 0x270
    beqz s0, L001FDB44
    nop
    addiu a0, sp, 0x428
    addiu a1, sp, 0x43C
    jal func_00194770
    addiu a2, sp, 0x438
    addiu a0, sp, 0x428
    jal func_001F12E0
    addiu a1, sp, 0xD0
    lw v0, 0x430(sp)
    addiu s0, sp, 0x42C
    b L001FDB1C
    sw v0, 0x440(sp)
L001FDB08:
    addiu a0, sp, 0x420
    jal func_001F1AE0
    daddu a1, s3, zero
    jal func_000FEA60
    addiu a0, sp, 0x440
L001FDB1C:
    lw v1, 0x440(sp)
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001FDB08
    addiu a2, v1, 0x10
    lw a1, 0x42C(sp)
    beqz a1, L001FDB44
    nop
    jal func_00194480
    addiu a0, sp, 0x428
L001FDB44:
    lui v0, 0x86
    addiu a0, sp, 0xD0
    addiu v0, v0, -0xF30
    addiu a1, zero, -0x1
    jal func_001FDD40
    sw v0, 0xC0(sp)
    addiu a0, sp, 0xC0
    jal func_001FD810
    daddu a1, zero, zero
    lui v0, 0x86
    addiu a0, sp, 0x270
    addiu v0, v0, -0xF30
    addiu a1, zero, -0x1
    jal func_001FDD40
    sw v0, 0x260(sp)
    addiu a0, sp, 0x260
    jal func_001FD810
    daddu a1, zero, zero
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x450
}
#pragma schedule on

