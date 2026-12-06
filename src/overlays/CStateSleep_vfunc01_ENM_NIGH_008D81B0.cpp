/* ASM FALLBACK: case 3/0xA vs default block merge (redundant beq) not reproduced in C */
#include "common.h"
extern "C" void func_0023B0D0(void);
extern "C" void func_008D0BB0(void);
extern "C" void func_008D2FA0(void);
extern "C" void func_008D4910(void);
extern "C" void func_008D4FB0(void);
extern "C" void func_008D4FD0(void);
extern "C" void func_008D59C0(void);
extern "C" void func_008D5A90(void);
#pragma schedule off
extern "C" asm void CStateSleep_vfunc01_ENM_NIGH(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lwc1 f1, 0xA54(a1)
    lwc1 f0, 0x4(a0)
    add.s f1, f0, f1
    swc1 f1, 0x4(a0)
    lwc1 f0, 0x8(a0)
    c.le.s f1, f0
    bc1t L008D83C8
    daddu s1, a1, zero
    lui v0, 0x88
    lhu v1, -0x7C8(v0)
    addiu v0, zero, 0x14
    bne v1, v0, L008D8220
    addiu s0, zero, 0x15
    addiu v0, zero, 0x1
    daddu a0, s1, zero
    sb v0, 0xA0D(s1)
    addiu s0, zero, 0xA
    jal func_008D2FA0
    sb v0, 0xA1F(s1)
    jal func_008D0BB0
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    b L008D8390
    sb v0, 0xA0C(s1)
L008D8220:
    lw v1, 0x9E0(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L008D8294
    addiu s0, zero, 0x1
    addiu v0, zero, 0xB
    beql v1, v0, L008D8284
    daddu a0, s1, zero
    addiu v0, zero, 0x4
    beq v1, v0, L008D8280
    nop
    addiu v0, zero, 0x1
    beq v1, v0, L008D8280
    nop
    addiu v0, zero, 0xA
    beql v1, v0, L008D8270
    daddu a0, s1, zero
    addiu v0, zero, 0x3
    beq v1, v0, L008D826C
    nop
L008D826C:
    daddu a0, s1, zero
L008D8270:
    jal func_008D4910
    addiu a1, zero, 0x5
    b L008D82B8
    daddu a0, s1, zero
L008D8280:
    daddu a0, s1, zero
L008D8284:
    jal func_008D4910
    addiu a1, zero, 0x4
    b L008D82B4
    nop
L008D8294:
    daddu a0, s1, zero
    sb s0, 0xA0D(s1)
    jal func_008D2FA0
    sb s0, 0xA1F(s1)
    jal func_008D0BB0
    daddu a0, s1, zero
    daddu v0, s0, zero
    sb v0, 0xA0C(s1)
L008D82B4:
    daddu a0, s1, zero
L008D82B8:
    jal func_008D4FB0
    nop
    sltiu at, v0, 0x8
    beql at, zero, L008D8394
    addiu v0, zero, 0x15
    lui v1, 0x97
    sll v0, v0, 2
    addiu v1, v1, 0x39D0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0xB
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x1
    b L008D8390
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0xB
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x6
    b L008D8390
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0xB
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x8
    b L008D8390
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x8
    b L008D8390
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x8
    b L008D8390
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x6
    b L008D8390
    nop
    addiu a0, s1, 0x109C
    jal func_008D59C0
    addiu a1, zero, 0x7
L008D8390:
    addiu v0, zero, 0x15
L008D8394:
    beql s0, v0, L008D83AC
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_008D4910
    daddu a0, s1, zero
    daddu a0, s1, zero
L008D83AC:
    jal func_008D4FD0
    nop
    beql v0, zero, L008D83CC
    daddu a0, s1, zero
    addiu a0, s1, 0x109C
    jal func_008D5A90
    addiu a1, zero, 0x1
L008D83C8:
    daddu a0, s1, zero
L008D83CC:
    jal func_0023B0D0
    daddu a1, zero, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
