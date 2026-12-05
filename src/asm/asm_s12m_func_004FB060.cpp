/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001ED970(void);
extern "C" void func_004FBDF0(void);
extern "C" void func_004FBE00(void);
extern "C" void func_004FBE20(void);
extern "C" void func_004FC220(void);
extern "C" void func_004FD360(void);
extern "C" void func_00513A60(void);
extern "C" void func_006FF080(void);
#pragma schedule off
extern "C" asm void func_004FB060(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x10(a0)
    beqz v1, L004FB4CC
    daddu s0, a0, zero
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    beql a0, zero, L004FB098
    lw v1, 0x8(s0)
    jal func_00513A60
    nop
    lw v1, 0x8(s0)
L004FB098:
    sltiu at, v1, 0xD
    beql at, zero, L004FB4D0
    ld ra, 0x10(sp)
    lui a0, 0x81
    sll v1, v1, 2
    addiu a0, a0, 0x55D0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    lw a0, 0x10(s0)
    addiu v1, zero, 0x2
    beql a0, v1, L004FB0F4
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    beql a0, v1, L004FB0E4
    daddu a0, s0, zero
    b L004FB4CC
    nop
L004FB0E4:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
L004FB0F4:
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
    lw a0, 0x10(s0)
    addiu v1, zero, 0x3
    beql a0, v1, L004FB154
    daddu a0, s0, zero
    addiu v1, zero, 0x2
    beql a0, v1, L004FB144
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    beql a0, v1, L004FB134
    daddu a0, s0, zero
    b L004FB4CC
    nop
L004FB134:
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB144:
    jal func_004FBDF0
    lui a1, 0x10
    b L004FB4CC
    nop
L004FB154:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw a0, 0x10(s0)
    addiu v1, zero, 0x2
    beql a0, v1, L004FB198
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    beql a0, v1, L004FB188
    daddu a0, s0, zero
    b L004FB4CC
    nop
L004FB188:
    jal func_004FC220
    addiu a1, zero, 0xB
    b L004FB4CC
    nop
L004FB198:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw a0, 0x10(s0)
    addiu v1, zero, 0x2
    beql a0, v1, L004FB204
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    beql a0, v1, L004FB1CC
    lw v1, -0x4564(gp)
    b L004FB4CC
    nop
L004FB1CC:
    addiu v0, zero, 0x6
    lw v1, 0x18(v1)
    bne v1, v0, L004FB1F0
    sw v1, 0x1C(s0)
    daddu a0, s0, zero
    jal func_004FBDF0
    addiu a1, zero, 0x10
    b L004FB4CC
    nop
L004FB1F0:
    daddu a0, s0, zero
    jal func_004FBDF0
    addiu a1, zero, 0x30
    b L004FB4CC
    nop
L004FB204:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw a0, 0x10(s0)
    addiu v1, zero, 0x2
    beql a0, v1, L004FB248
    daddu a0, s0, zero
    addiu v1, zero, 0x1
    beql a0, v1, L004FB238
    daddu a0, s0, zero
    b L004FB4CC
    nop
L004FB238:
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB248:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw a0, 0x10(s0)
    addiu v1, zero, 0x3
    beql a0, v1, L004FB2D0
    daddu a0, s0, zero
    addiu v1, zero, 0x2
    beql a0, v1, L004FB298
    lw v1, -0x4564(gp)
    addiu v1, zero, 0x1
    beql a0, v1, L004FB288
    daddu a0, s0, zero
    b L004FB4CC
    nop
L004FB288:
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB298:
    addiu v0, zero, 0x6
    lw v1, 0x18(v1)
    bne v1, v0, L004FB2BC
    sw v1, 0x1C(s0)
    daddu a0, s0, zero
    jal func_004FBDF0
    lui a1, 0x1
    b L004FB4CC
    nop
L004FB2BC:
    daddu a0, s0, zero
    jal func_004FBDF0
    lui a1, 0x3
    b L004FB4CC
    nop
L004FB2D0:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw v0, 0x10(s0)
    addiu a1, zero, 0x1
    bnel v0, a1, L004FB38C
    daddu a0, s0, zero
    lw v1, 0x14(s0)
    addiu v0, zero, 0x4000
    beql v1, v0, L004FB31C
    lw a0, -0x4564(gp)
    addiu v0, zero, 0x5000
    beq v1, v0, L004FB318
    nop
    addiu v0, zero, 0x6000
    bnel v1, v0, L004FB35C
    lbu v0, 0x2D(s0)
L004FB318:
    lw a0, -0x4564(gp)
L004FB31C:
    addiu a1, zero, -0x1
    jal func_004FD360
    sb zero, -0x4568(gp)
    jal func_006FF080
    daddu a0, v0, zero
    beql v0, zero, L004FB34C
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FBDF0
    addiu a1, zero, 0x6000
    b L004FB4CC
    nop
L004FB34C:
    jal func_004FC220
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
L004FB35C:
    beql v0, zero, L004FB378
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FBE20
    sb zero, -0x4568(gp)
    b L004FB384
    sb zero, 0x2D(s0)
L004FB378:
    jal func_004FC220
    addiu a1, zero, 0x7
    sb zero, 0x2D(s0)
L004FB384:
    b L004FB4CC
    nop
L004FB38C:
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L004FB3C0
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB3C0:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L004FB3F4
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB3F4:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L004FB428
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB428:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L004FB45C
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB45C:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L004FB490
    daddu a0, s0, zero
    lw a1, 0x18(s0)
    jal func_004FBDF0
    daddu a0, s0, zero
    b L004FB4CC
    nop
L004FB490:
    jal func_004FBE00
    addiu a1, zero, 0x6
    b L004FB4CC
    nop
    lw v1, 0x10(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L004FB4C4
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_004FC220
    addiu a1, zero, 0xA
    b L004FB4CC
    nop
L004FB4C4:
    jal func_004FBE00
    addiu a1, zero, 0x6
L004FB4CC:
    ld ra, 0x10(sp)
L004FB4D0:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

