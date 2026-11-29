/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002C2510(void);
extern "C" void func_002C4FC0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_002C5D30(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00327F90(void) {
    addiu sp, sp, -0x50
    sltiu at, a1, 0x8
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, t1, zero
    sq s1, 0x10(sp)
    addiu s2, zero, 0x1
    sq s0, 0x0(sp)
    beqz at, L00328298
    daddu s0, a2, zero
    sll v1, a1, 2
    lui a1, 0x7D
    addiu a1, a1, 0x46A0
    addu v1, v1, a1
    lw v1, 0x0(v1)
    jr v1
    nop
    sltu v0, zero, t0
    daddu a1, a3, zero
    daddu a0, s0, zero
    daddu a2, zero, zero
    jal func_002C5D30
    daddu a3, v0, zero
    b L00328298
    nop
    daddu a2, zero, zero
    b L00328024
    addiu v1, zero, -0x1
    sll a1, a2, 3
L00328008:
    addu s1, a0, a1
    lw a1, 0x0(s1)
    bnel a1, v1, L00328024
    addiu a2, a2, 0x1
    b L00328030
    nop
    addiu a2, a2, 0x1
L00328024:
    blezl a2, L00328008
    sll a1, a2, 3
    daddu s1, zero, zero
L00328030:
    beql s1, zero, L0032829C
    ld ra, 0x40(sp)
    sltu v0, zero, t0
    daddu a1, a3, zero
    daddu a0, s0, zero
    daddu a2, zero, zero
    jal func_002C5D30
    daddu a3, v0, zero
    addiu v1, zero, -0x1
    beq v0, v1, L00328298
    nop
    sw v0, 0x4(s1)
    b L00328298
    sw s0, 0x0(s1)
    sltu a2, zero, s3
    sltu a3, zero, t0
    daddu a0, s0, zero
    jal func_002C5C30
    daddu a1, zero, zero
    b L00328298
    nop
    daddu a2, zero, zero
    b L003280B0
    addiu v1, zero, -0x1
    sll a1, a2, 3
L00328094:
    addu s1, a0, a1
    lw a1, 0x0(s1)
    bnel a1, v1, L003280B0
    addiu a2, a2, 0x1
    b L003280BC
    nop
    addiu a2, a2, 0x1
L003280B0:
    blezl a2, L00328094
    sll a1, a2, 3
    daddu s1, zero, zero
L003280BC:
    beqz s1, L00328298
    nop
    sltu a2, zero, s3
    sltu a3, zero, t0
    daddu a0, s0, zero
    jal func_002C5C30
    daddu a1, zero, zero
    addiu v1, zero, -0x1
    beq v0, v1, L00328298
    nop
    sw v0, 0x4(s1)
    b L00328298
    sw s0, 0x0(s1)
    daddu s2, zero, zero
    beqz s0, L00328298
    nop
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00328154
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00328144
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x68D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00328144:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00328154:
    beqz a0, L00328298
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00328298
    nop
    lw a0, 0x4(a0)
    beqz a0, L00328298
    nop
    sltu t0, zero, s2
    sltu t1, zero, s3
    daddu a1, s0, zero
    addiu a2, zero, 0x64
    jal func_002C4FC0
    daddu a3, zero, zero
    b L00328298
    nop
    daddu s2, zero, zero
    daddu a2, zero, zero
    b L003281C4
    addiu v1, zero, -0x1
    sll a1, a2, 3
L003281A8:
    addu s1, a0, a1
    lw a1, 0x0(s1)
    bnel a1, v1, L003281C4
    addiu a2, a2, 0x1
    b L003281D0
    nop
    addiu a2, a2, 0x1
L003281C4:
    blezl a2, L003281A8
    sll a1, a2, 3
    daddu s1, zero, zero
L003281D0:
    beqz s1, L00328298
    nop
    bnel s0, zero, L003281EC
    lw v1, -0x4D0C(gp)
    b L00328284
    addiu a0, zero, -0x1
    lw v1, -0x4D0C(gp)
L003281EC:
    bnel v1, zero, L00328240
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00328230
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x68D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00328230:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00328240:
    beql a0, zero, L00328284
    addiu a0, zero, -0x1
    lbu v1, 0x0(a0)
    beqz v1, L00328280
    nop
    lw a0, 0x4(a0)
    beqz a0, L00328280
    nop
    sltu t0, zero, s2
    sltu t1, zero, s3
    daddu a1, s0, zero
    addiu a2, zero, 0x64
    jal func_002C4FC0
    daddu a3, zero, zero
    b L00328284
    daddu a0, v0, zero
L00328280:
    addiu a0, zero, -0x1
L00328284:
    addiu v1, zero, -0x1
    beq a0, v1, L00328298
    nop
    sw a0, 0x4(s1)
    sw s0, 0x0(s1)
L00328298:
    ld ra, 0x40(sp)
L0032829C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

