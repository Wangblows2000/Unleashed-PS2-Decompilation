/* ASM FALLBACK: C attempt matched except batched lwc1/swc1 order of two 12-byte vector copies (6+ attempts) */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002181F0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_004E7B50(void);
#pragma schedule off
extern "C" asm void func_004EC910(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddiu s2, zero, 0x1
    sq s0, 0x0(sp)
    daddu s1, zero, zero
    sll v0, s1, 1
@L004EC938:
    lui a2, 0x81
    addu v0, v0, s1
    addiu a2, a2, 0x4920
    sll v0, v0, 4
    addu v0, s3, v0
    lw a0, 0x40C(v0)
    lw a1, 0x3E0(v0)
    jal func_00217440
    addiu s0, v0, 0x3E0
    beql v0, zero, @L004ECA00
    lw a0, 0x2C(s0)
    lw a0, 0x2C(s0)
    lui a2, 0x81
    lw a1, 0x0(s0)
    addiu a2, a2, 0x4920
    jal func_00217530
    daddu s2, zero, zero
    beqz v0, @L004EC9FC
    nop
    lbu v0, 0x24(s0)
    beql v0, zero, @L004EC9CC
    lw a1, 0x2C(s0)
    lw a1, 0x2C(s0)
    lui a3, 0x81
    lw a2, 0x0(s0)
    addiu a0, sp, 0x68
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    b @L004EC9FC
    nop
@L004EC9CC:
    lui a3, 0x81
    lw a2, 0x0(s0)
    addiu a0, sp, 0x60
    addiu a3, a3, 0x4940
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
@L004EC9FC:
    lw a0, 0x2C(s0)
@L004ECA00:
    lui a2, 0x81
    lw a1, 0x28(s0)
    jal func_00217440
    addiu a2, a2, 0x4920
    beql v0, zero, @L004ECABC
    addiu s1, s1, 0x1
    lw v1, 0x8(s3)
    addiu v0, zero, -0x1
    bne v1, v0, @L004ECA68
    daddu s2, zero, zero
    lw a1, 0x28(s0)
    jal func_002181F0
    lw a0, 0x2C(s0)
    lui v0, 0x4248
    mtc1 v0, f1
    nop
    c.lt.s f0, f1
    bc1tl @L004ECA6C
    lw a0, 0x2C(s0)
    lui v0, 0x27
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    sw v0, 0x8(s3)
@L004ECA68:
    lw a0, 0x2C(s0)
@L004ECA6C:
    lui a2, 0x81
    lw a1, 0x28(s0)
    jal func_00217530
    addiu a2, a2, 0x4920
    beqz v0, @L004ECAB8
    nop
    lw a1, 0x2C(s0)
    lui a3, 0x81
    lw a2, 0x28(s0)
    addiu a0, sp, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
@L004ECAB8:
    addiu s1, s1, 0x1
@L004ECABC:
    slti v0, s1, 0x3
    bnel v0, zero, @L004EC938
    sll v0, s1, 1
    lw v0, 0x678(s3)
    blez v0, @L004ECB28
    nop
    lwc1 f1, 0x674(s3)
    lui v0, 0x4180
    mtc1 v0, f0
    nop
    c.lt.s f1, f0
    bc1tl @L004ECB1C
    lwc1 f1, 0x690(s3)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x44A4(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw v0, 0x678(s3)
    addiu v0, v0, -0x1
    sw v0, 0x678(s3)
    sw zero, 0x674(s3)
    lwc1 f1, 0x690(s3)
@L004ECB1C:
    lwc1 f0, 0x674(s3)
    add.s f0, f0, f1
    swc1 f0, 0x674(s3)
@L004ECB28:
    beql s2, zero, @L004ECB78
    daddu a0, s3, zero
    addiu v0, zero, -0x1
    lui v1, 0x8A
    sw v0, 0x8(s3)
    addiu v1, v1, 0x4618
    lwc1 f2, 0x7C4(s3)
    lui v0, 0x8A
    lwc1 f1, 0x7C8(s3)
    lwc1 f0, 0x7CC(s3)
    swc1 f2, 0x7B8(s3)
    swc1 f1, 0x7BC(s3)
    swc1 f0, 0x7C0(s3)
    lwc1 f2, 0x4618(v0)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    swc1 f2, 0x7C4(s3)
    swc1 f1, 0x7C8(s3)
    swc1 f0, 0x7CC(s3)
    daddu a0, s3, zero
@L004ECB78:
    jal func_004E7B50
    daddu a1, zero, zero
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
