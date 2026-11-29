/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0018A240(void);
#pragma schedule off
extern "C" asm void func_00207090(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    daddu s1, a0, zero
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lw v1, 0x8C(s1)
    daddu s0, v0, zero
    lui a0, 0x3F80
    addiu v0, zero, 0x4
    mtc1 a0, $f24
    beql v1, v0, L00207128
    lui v0, 0x4080
    addiu v0, zero, 0x3
    beql v1, v0, L00207118
    lui v0, 0x4040
    addiu v0, zero, 0x2
    beql v1, v0, L00207108
    lui v0, 0x4000
    addiu v0, zero, 0x1
    beql v1, v0, L00207130
    daddu a0, s0, zero
    b L0020712C
    nop
    lui v0, 0x4000
L00207108:
    mtc1 v0, $f24
    b L0020712C
    nop
    lui v0, 0x4040
L00207118:
    mtc1 v0, $f24
    b L0020712C
    nop
    lui v0, 0x4080
L00207128:
    mtc1 v0, $f24
L0020712C:
    daddu a0, s0, zero
L00207130:
    jal func_0018A240
    nop
    lw a0, 0x114(s0)
    mov.s $f23, $f0
    addiu a1, sp, 0x6C
    addiu a2, sp, 0x68
    jal func_00167510
    addiu a3, zero, 0x27
    beql v0, zero, L00207170
    lwc1 $f22, -0x4F24(gp)
    jal func_00167660
    lw a0, 0x6C(sp)
    lwc1 $f1, 0x68(sp)
    b L00207170
    mul.s $f22, $f1, $f0
    lwc1 $f22, -0x4F24(gp)
L00207170:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x64
    addiu a2, sp, 0x60
    jal func_00167510
    addiu a3, zero, 0x28
    beql v0, zero, L002071A4
    lwc1 $f21, -0x4F24(gp)
    jal func_00167660
    lw a0, 0x64(sp)
    lwc1 $f1, 0x60(sp)
    b L002071A4
    mul.s $f21, $f1, $f0
    lwc1 $f21, -0x4F24(gp)
L002071A4:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x5C
    addiu a2, sp, 0x58
    jal func_00167510
    addiu a3, zero, 0x25
    beql v0, zero, L002071D8
    lwc1 $f0, -0x4F24(gp)
    jal func_00167660
    lw a0, 0x5C(sp)
    lwc1 $f1, 0x58(sp)
    b L002071D8
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x4F24(gp)
L002071D8:
    mul.s $f20, $f24, $f0
    lw a0, 0x114(s0)
    addiu a1, sp, 0x54
    addiu a2, sp, 0x50
    jal func_00167510
    addiu a3, zero, 0x26
    beql v0, zero, L00207210
    lwc1 $f0, -0x4F24(gp)
    jal func_00167660
    lw a0, 0x54(sp)
    lwc1 $f1, 0x50(sp)
    b L00207210
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x4F24(gp)
L00207210:
    mul.s $f3, $f24, $f0
    lui v0, 0x3F80
    sub.s $f1, $f23, $f22
    sub.s $f0, $f21, $f22
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L00207248
    mov.s $f0, $f1
    b L00207248
    nop
    mov.s $f0, $f1
L00207248:
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f0
    bc1tl L00207268
    mov.s $f2, $f0
    b L0020726C
    sub.s $f1, $f3, $f20
    mov.s $f2, $f0
L00207268:
    sub.s $f1, $f3, $f20
L0020726C:
    ld ra, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f20
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    madd.s $f0, $f1, $f2
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

