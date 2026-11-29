/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_005165D0(void);
extern "C" void func_00516C70(void);
extern "C" void func_005182E0(void);
extern "C" void func_005184C0(void);
extern "C" void func_00518590(void);
extern "C" void func_00518850(void);
extern "C" void func_005188A0(void);
extern "C" void func_00518AB0(void);
extern "C" void func_0051A470(void);
extern "C" void func_0051CD00(void);
extern "C" void func_0051CD20(void);
extern "C" void func_0051CD90(void);
extern "C" void func_0051DE70(void);
extern "C" void func_0051E0E0(void);
#pragma schedule off
extern "C" asm void func_0051D6D0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sll v0, s3, 3
L0051D6F0:
    lw v1, -0x42F4(gp)
    addu a0, v0, s3
    sll v0, s3, 1
    sll a0, a0, 4
    addu s2, v1, a0
    addu v0, v0, s3
    sll a0, v0, 4
    lw v1, 0x0(s2)
    lw v0, -0x42F0(gp)
    addu s0, v0, a0
    andi v0, v1, 0x4000
    sltu v0, zero, v0
    xori v0, v0, 0x1
    bnel v0, zero, L0051D750
    andi v0, v1, 0x8000
    lw a0, -0x42EC(gp)
    jal func_0051CD20
    daddu a1, zero, zero
    jal func_0051DE70
    daddu a0, s3, zero
    jal func_0051CD90
    lw a0, -0x42EC(gp)
    b L0051D940
    nop
L0051D750:
    beql v0, zero, L0051D77C
    lw a0, -0x42EC(gp)
    lw a0, -0x42EC(gp)
    jal func_0051CD20
    daddu a1, zero, zero
    jal func_0051E0E0
    daddu a0, s3, zero
    jal func_0051CD90
    lw a0, -0x42EC(gp)
    b L0051D940
    nop
L0051D77C:
    jal func_0051CD20
    daddu a1, zero, zero
    jal func_0051CD00
    lw a0, -0x42EC(gp)
    lwc1 $f12, 0x0(s0)
    daddu s1, v0, zero
    lwc1 $f13, 0x4(s0)
    daddu a0, s1, zero
    lwc1 $f14, 0x8(s0)
    jal func_005188A0
    daddu a1, s1, zero
    lw v1, 0x0(s2)
    andi v0, v1, 0x1000
    beqz v0, L0051D7D0
    nop
    lw a1, -0x4310(gp)
    jal func_00518AB0
    daddu a0, s1, zero
    b L0051D840
    nop
    nop
L0051D7D0:
    lui v0, 0x1C
    and v0, v1, v0
    beqz v0, L0051D840
    nop
    lui v0, 0x4
    and v0, v1, v0
    beqz v0, L0051D800
    nop
    daddu a0, s1, zero
    jal func_0051A470
    daddu a1, zero, zero
    nop
L0051D800:
    lw v1, 0x0(s2)
    lui v0, 0x8
    and v0, v1, v0
    beqz v0, L0051D820
    nop
    daddu a0, s1, zero
    jal func_0051A470
    addiu a1, zero, 0x1
L0051D820:
    lw v1, 0x0(s2)
    lui v0, 0x10
    and v0, v1, v0
    beqz v0, L0051D840
    nop
    daddu a0, s1, zero
    jal func_0051A470
    addiu a1, zero, 0x2
L0051D840:
    daddu a0, s1, zero
    daddu a1, s1, zero
    jal func_00518590
    addiu a2, s0, 0x10
    lwc1 $f12, 0x20(s0)
    daddu a0, s1, zero
    lwc1 $f13, 0x24(s0)
    lwc1 $f14, 0x28(s0)
    jal func_00518850
    daddu a1, s1, zero
    lh v1, 0x4(s2)
    addiu v0, zero, -0x1
    beq v1, v0, L0051D8C0
    nop
    lw v0, 0x0(s2)
    andi v0, v0, 0x8
    beqz v0, L0051D8A8
    nop
    lw v0, -0x4300(gp)
    sll v1, v1, 6
    daddu a1, s1, zero
    jal func_005182E0
    addu a0, v0, v1
    b L0051D8C0
    nop
    nop
L0051D8A8:
    lw v0, -0x4300(gp)
    sll v1, v1, 6
    daddu a1, s1, zero
    addiu a2, s2, 0x30
    jal func_005184C0
    addu a0, v0, v1
L0051D8C0:
    lw v0, -0x42FC(gp)
    beqz v0, L0051D910
    nop
    bnez s3, L0051D8F0
    nop
    lw v0, -0x42F8(gp)
    beqz v0, L0051D8F0
    nop
    jal func_00516C70
    daddu a0, s1, zero
    swc1 $f0, -0x56F0(gp)
    nop
L0051D8F0:
    lw a0, -0x42FC(gp)
    lw a1, -0x42F4(gp)
    lwc1 $f12, -0x56F0(gp)
    lw t0, -0x42F8(gp)
    daddu a2, s3, zero
    jal func_005165D0
    daddu a3, s1, zero
    nop
L0051D910:
    lh a0, 0x8(s2)
    addiu v0, zero, -0x1
    beq a0, v0, L0051D928
    nop
    jal func_0051D6D0
    nop
L0051D928:
    jal func_0051CD90
    lw a0, -0x42EC(gp)
    lh s3, 0xA(s2)
    addiu v1, zero, -0x1
    bnel s3, v1, L0051D6F0
    sll v0, s3, 3
L0051D940:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

