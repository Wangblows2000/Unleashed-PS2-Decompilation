/* ASM FALLBACK: nested sparse switches with cross-jumped case blocks not reproduced in C */
#include "common.h"
extern "C" void func_004FC220(void);
extern "C" void func_004FD360(void);
extern "C" void func_006FF190(void);
#pragma schedule off
extern "C" asm void func_004FBF00(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x18(a0)
    lw v0, 0x14(a0)
    bne v0, a1, L004FC018
    daddu s0, a0, zero
    addiu v1, zero, 0x4000
    beql v0, v1, L004FBFE4
    lw a0, -0x4564(gp)
    addiu v1, zero, 0x1000
    beq v0, v1, L004FBFE0
    nop
    addiu v1, zero, 0x6000
    beq v0, v1, L004FBFE0
    nop
    addiu v1, zero, 0x5000
    beq v0, v1, L004FBFE0
    nop
    addiu v1, zero, 0x400
    beql v0, v1, L004FBFB8
    lbu v0, -0x4568(gp)
    addiu v1, zero, 0x300
    beq v0, v1, L004FBFB4
    nop
    addiu v1, zero, 0x200
    beq v0, v1, L004FBFB4
    nop
    addiu v1, zero, 0x100
    beq v0, v1, L004FBFB4
    nop
    addiu v1, zero, 0x40
    beq v0, v1, L004FBFB4
    nop
    addiu v1, zero, 0x30
    beq v0, v1, L004FBFB4
    nop
    addiu v1, zero, 0x20
    beq v0, v1, L004FBFB4
    nop
    addiu v1, zero, 0x10
    beq v0, v1, L004FBFB4
    nop
    b L004FC008
    daddu a0, s0, zero
L004FBFB4:
    lbu v0, -0x4568(gp)
L004FBFB8:
    bnez v0, L004FBFE0
    nop
    addiu v0, zero, 0xD
    daddu a0, s0, zero
    sw v0, 0x8(s0)
    addiu a1, zero, 0x5
    jal func_004FC220
    sw zero, 0xC(s0)
    b L004FC208
    ld ra, 0x10(sp)
L004FBFE0:
    lw a0, -0x4564(gp)
L004FBFE4:
    jal func_004FD360
    addiu a1, zero, -0x1
    jal func_006FF190
    daddu a0, v0, zero
    beqz v0, L004FC004
    nop
    addiu v0, zero, 0x1
    sb v0, -0x4568(gp)
L004FC004:
    daddu a0, s0, zero
L004FC008:
    jal func_004FC220
    addiu a1, zero, 0x6
    b L004FC204
    nop
L004FC018:
    lui v1, 0x10
    beql a1, v1, L004FC1E0
    addiu v1, zero, 0xD
    addiu v1, zero, 0x6000
    beql a1, v1, L004FC170
    addiu v1, zero, 0x4000
    addiu v1, zero, 0x5000
    beq a1, v1, L004FC16C
    nop
    lui v1, 0x4
    beql a1, v1, L004FC154
    addiu v0, zero, 0x6000
    lui v1, 0x3
    beq a1, v1, L004FC150
    nop
    lui v1, 0x2
    beq a1, v1, L004FC150
    nop
    lui v1, 0x1
    beql a1, v1, L004FC13C
    addiu v0, zero, 0x10
    addiu v1, zero, 0x40
    beql a1, v1, L004FC12C
    addiu a1, zero, 0x8
    addiu v1, zero, 0x30
    beql a1, v1, L004FC104
    addiu v1, zero, 0x3000
    addiu v1, zero, 0x20
    beql a1, v1, L004FC0DC
    addiu v1, zero, 0x2000
    addiu v1, zero, 0x10
    beql a1, v1, L004FC0A4
    addiu v1, zero, 0x1000
    b L004FC1FC
    sw v0, 0x18(s0)
L004FC0A4:
    beql v0, v1, L004FC0BC
    daddu a0, s0, zero
    addiu v1, zero, 0x100
    bnel v0, v1, L004FC0CC
    sw v0, 0x18(s0)
    daddu a0, s0, zero
L004FC0BC:
    jal func_004FC220
    addiu a1, zero, 0x8
    b L004FC204
    nop
L004FC0CC:
    jal func_004FC220
    addiu a1, zero, 0x3
    b L004FC204
    nop
L004FC0DC:
    bnel v0, v1, L004FC0F4
    sw v0, 0x18(s0)
    jal func_004FC220
    addiu a1, zero, 0x8
    b L004FC204
    nop
L004FC0F4:
    jal func_004FC220
    addiu a1, zero, 0x3
    b L004FC204
    nop
L004FC104:
    bnel v0, v1, L004FC11C
    sw v0, 0x18(s0)
    jal func_004FC220
    addiu a1, zero, 0x8
    b L004FC204
    nop
L004FC11C:
    jal func_004FC220
    addiu a1, zero, 0x3
    b L004FC204
    nop
L004FC12C:
    jal func_004FC220
    nop
    b L004FC204
    nop
L004FC13C:
    addiu a1, zero, 0x3
    jal func_004FC220
    sw v0, 0x18(s0)
    b L004FC204
    nop
L004FC150:
    addiu v0, zero, 0x6000
L004FC154:
    daddu a0, s0, zero
    sw v0, 0x18(s0)
    jal func_004FC220
    addiu a1, zero, 0x3
    b L004FC204
    nop
L004FC16C:
    addiu v1, zero, 0x4000
L004FC170:
    beql v0, v1, L004FC194
    lw a0, -0x4564(gp)
    addiu v1, zero, 0x5000
    beq v0, v1, L004FC190
    nop
    addiu v1, zero, 0x6000
    bnel v0, v1, L004FC1C8
    lw v0, 0x14(s0)
L004FC190:
    lw a0, -0x4564(gp)
L004FC194:
    jal func_004FD360
    addiu a1, zero, -0x1
    jal func_006FF190
    daddu a0, v0, zero
    beql v0, zero, L004FC1B8
    daddu a0, s0, zero
    addiu v0, zero, 0x1
    sb v0, -0x4568(gp)
    daddu a0, s0, zero
L004FC1B8:
    jal func_004FC220
    addiu a1, zero, 0x6
    b L004FC204
    nop
L004FC1C8:
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    jal func_004FC220
    sw v0, 0x18(s0)
    b L004FC204
    nop
L004FC1E0:
    addiu v0, zero, 0x6
    sw v1, 0x8(s0)
    addiu a1, zero, 0x5
    jal func_004FC220
    sw v0, 0xC(s0)
    b L004FC204
    nop
L004FC1FC:
    jal func_004FC220
    addiu a1, zero, 0x3
L004FC204:
    ld ra, 0x10(sp)
L004FC208:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

