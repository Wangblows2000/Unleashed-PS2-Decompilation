/* ASM FALLBACK: C reproduces instruction order but not FPU temp/saved register colouring (4 C attempts) */
#include "common.h"
extern "C" void func_000D7AF0(void);
extern "C" void func_000D8000(void);
extern "C" void func_0029E110(void);
extern "C" void func_00517F30(void);
extern "C" void func_00518920(void);
extern "C" void func_005189C0(void);
extern "C" void func_0067B358(void);
#pragma schedule off
extern "C" asm void func_0029DA80(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f26, 0x18(sp)
    daddu s0, a0, zero
    swc1 $f25, 0x14(sp)
    addiu a0, sp, 0x40
    swc1 $f24, 0x10(sp)
    addiu a1, s0, 0x100
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_0029E110
    swc1 $f20, 0x0(sp)
    jal func_000D7AF0
    addiu a0, sp, 0x40
    jal func_005189C0
    ori a0, zero, 0x8000
    mov.s $f20, $f0
    jal func_00518920
    ori a0, zero, 0x8000
    mov.s $f12, $f20
    addiu a0, sp, 0x40
    mov.s $f13, $f0
    jal func_000D8000
    addiu a1, zero, 0x2
    lwc1 $f1, 0x60(sp)
    lui v0, 0xBF80
    mtc1 v0, $f2
    lwc1 $f0, -0x7ED4(gp)
    swc1 $f1, 0xC(s0)
    lwc1 $f1, 0x64(sp)
    swc1 $f1, 0x10(s0)
    lwc1 $f1, 0x68(sp)
    swc1 $f1, 0x14(s0)
    lwc1 $f3, 0xA4(s0)
    lwc1 $f1, 0x60(sp)
    mul.s $f1, $f1, $f3
    swc1 $f1, 0x0(s0)
    lwc1 $f1, 0x64(sp)
    mul.s $f1, $f1, $f3
    swc1 $f1, 0x4(s0)
    lwc1 $f1, 0x68(sp)
    mul.s $f1, $f1, $f3
    swc1 $f1, 0x8(s0)
    lwc1 $f3, 0x0(s0)
    lwc1 $f1, 0x70(sp)
    add.s $f1, $f3, $f1
    swc1 $f1, 0x0(s0)
    lwc1 $f3, 0x4(s0)
    lwc1 $f1, 0x74(sp)
    add.s $f1, $f3, $f1
    swc1 $f1, 0x4(s0)
    lwc1 $f3, 0x8(s0)
    lwc1 $f1, 0x78(sp)
    add.s $f1, $f3, $f1
    swc1 $f1, 0x8(s0)
    lwc1 $f1, 0x60(sp)
    mul.s $f1, $f1, $f2
    swc1 $f1, 0x84(s0)
    lwc1 $f1, 0x64(sp)
    mul.s $f1, $f1, $f2
    swc1 $f1, 0x88(s0)
    lwc1 $f1, 0x68(sp)
    mul.s $f1, $f1, $f2
    swc1 $f1, 0x8C(s0)
    lwc1 $f2, 0xA8(s0)
    lwc1 $f1, 0x60(sp)
    mul.s $f1, $f1, $f2
    swc1 $f1, 0x78(s0)
    lwc1 $f1, 0x64(sp)
    mul.s $f1, $f1, $f2
    swc1 $f1, 0x7C(s0)
    lwc1 $f1, 0x68(sp)
    mul.s $f1, $f1, $f2
    swc1 $f1, 0x80(s0)
    lwc1 $f2, 0x78(s0)
    lwc1 $f1, 0x70(sp)
    add.s $f1, $f2, $f1
    swc1 $f1, 0x78(s0)
    lwc1 $f2, 0x7C(s0)
    lwc1 $f1, 0x74(sp)
    add.s $f1, $f2, $f1
    swc1 $f1, 0x7C(s0)
    lwc1 $f2, 0x80(s0)
    lwc1 $f1, 0x78(sp)
    add.s $f1, $f2, $f1
    swc1 $f1, 0x80(s0)
    lw v0, 0x9C(s0)
    sra v0, v0, 1
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    mov.s $f20, $f0
    lui v0, 0x3F80
    lwc1 $f0, 0xA0(s0)
    addiu a0, s0, 0x24
    mtc1 v0, $f3
    daddu a1, a0, zero
    lwc1 $f6, 0x60(sp)
    mul.s $f8, $f0, $f20
    mul.s $f7, $f8, $f8
    add.s $f3, $f3, $f7
    div.s $f7, $f7, $f3
    div.s $f3, $f8, $f3
    lwc1 $f2, 0x40(sp)
    lwc1 $f0, 0x48(sp)
    lwc1 $f5, 0x64(sp)
    lwc1 $f1, 0x44(sp)
    mul.s $f24, $f6, $f7
    lwc1 $f4, 0x68(sp)
    mul.s $f21, $f2, $f3
    mul.s $f23, $f0, $f3
    sub.s $f0, $f24, $f21
    mul.s $f25, $f5, $f7
    mul.s $f22, $f1, $f3
    swc1 $f0, 0x24(s0)
    sub.s $f0, $f25, $f22
    mul.s $f26, $f4, $f7
    swc1 $f0, 0x28(s0)
    sub.s $f0, $f26, $f23
    jal func_00517F30
    swc1 $f0, 0x2C(s0)
    lwc1 $f3, 0x70(sp)
    addiu a0, s0, 0x3C
    add.s $f2, $f24, $f21
    daddu a1, a0, zero
    swc1 $f3, 0x18(s0)
    lwc1 $f3, 0x74(sp)
    add.s $f1, $f25, $f22
    swc1 $f3, 0x1C(s0)
    lwc1 $f3, 0x78(sp)
    add.s $f0, $f26, $f23
    swc1 $f3, 0x20(s0)
    swc1 $f2, 0x3C(s0)
    swc1 $f1, 0x40(s0)
    jal func_00517F30
    swc1 $f0, 0x44(s0)
    lwc1 $f0, 0x70(sp)
    addiu a0, s0, 0x6C
    mul.s $f1, $f20, $f20
    lui v0, 0x3F80
    daddu a1, a0, zero
    swc1 $f0, 0x30(s0)
    mtc1 v0, $f0
    nop
    add.s $f0, $f0, $f1
    div.s $f6, $f1, $f0
    lwc1 $f2, 0x74(sp)
    div.s $f3, $f20, $f0
    swc1 $f2, 0x34(s0)
    lwc1 $f1, 0x78(sp)
    swc1 $f1, 0x38(s0)
    lwc1 $f0, 0x60(sp)
    lwc1 $f2, 0x50(sp)
    lwc1 $f5, 0x64(sp)
    mul.s $f20, $f0, $f6
    lwc1 $f0, 0x58(sp)
    lwc1 $f1, 0x54(sp)
    lwc1 $f4, 0x68(sp)
    mul.s $f23, $f2, $f3
    mul.s $f25, $f0, $f3
    sub.s $f0, $f20, $f23
    mul.s $f21, $f5, $f6
    mul.s $f24, $f1, $f3
    swc1 $f0, 0x6C(s0)
    sub.s $f0, $f21, $f24
    mul.s $f22, $f4, $f6
    swc1 $f0, 0x70(s0)
    sub.s $f0, $f22, $f25
    jal func_00517F30
    swc1 $f0, 0x74(s0)
    lwc1 $f3, 0x70(sp)
    addiu a0, s0, 0x54
    add.s $f2, $f20, $f23
    daddu a1, a0, zero
    swc1 $f3, 0x60(s0)
    lwc1 $f3, 0x74(sp)
    add.s $f1, $f21, $f24
    swc1 $f3, 0x64(s0)
    lwc1 $f3, 0x78(sp)
    add.s $f0, $f22, $f25
    swc1 $f3, 0x68(s0)
    swc1 $f2, 0x54(s0)
    swc1 $f1, 0x58(s0)
    jal func_00517F30
    swc1 $f0, 0x5C(s0)
    lwc1 $f0, 0x70(sp)
    swc1 $f0, 0x48(s0)
    lwc1 $f0, 0x74(sp)
    swc1 $f0, 0x4C(s0)
    lwc1 $f0, 0x78(sp)
    swc1 $f0, 0x50(s0)
    ld ra, 0x30(sp)
    lwc1 $f26, 0x18(sp)
    lq s0, 0x20(sp)
    lwc1 $f25, 0x14(sp)
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

