/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_0051E640(void);
extern "C" void func_00522D50(void);
extern "C" void func_00523060(void);
extern "C" void func_00523300(void);
extern "C" void func_00523900(void);
extern "C" void func_0052F940(void);
#pragma schedule off
extern "C" asm void func_005327C0(void) {
    addiu sp, sp, -0x70
    lui v1, 0x8A
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, zero, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    lui a0, 0x8A
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu a2, zero, zero
    lw s0, 0x8(a1)
    daddu s1, a3, zero
    sw zero, -0x3754(a0)
    sw zero, -0x377C(v1)
    lw v1, 0x4(a1)
    slt at, a2, v1
    beqz at, L00532A18
    daddu s3, a1, zero
    lw v1, 0x10(s0)
L0053281C:
    lui v0, 0x8A
    beqz s1, L00532838
    sw v1, -0x3780(v0)
    sll v0, v1, 2
    addu v0, s1, v0
    lw s5, 0x0(v0)
    nop
L00532838:
    lw a1, 0x0(s3)
    jal func_00523900
    daddu a0, s5, zero
    bnez v0, L005329D8
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x3790(v0)
    lui t0, 0x8A
    lui a2, 0x8A
    lui a3, 0x8A
    lui a1, 0x8A
    sw a0, -0x378C(v1)
    lui v0, 0x8A
    lw t2, 0x18(s0)
    lui a0, 0x8A
    lw t1, -0x3788(v0)
    lui v1, 0x8A
    addiu a0, a0, -0x3790
    sw t2, -0x3790(t0)
    lw t0, 0x14(s4)
    sll t2, t2, 3
    lui v0, 0x8A
    sw t1, -0x3784(a2)
    addu a2, t0, t2
    sw a2, -0x3774(a3)
    lw a2, 0x1C(s0)
    sw a2, -0x3788(a1)
    lw a1, 0x1C(s4)
    sll a2, a2, 3
    addu a1, a1, a2
    sw zero, -0x3758(v0)
    jal func_00522D50
    sw a1, -0x3770(v1)
    beqz v0, L005329D8
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x36C8(v0)
    lw a1, -0x36CC(v1)
    lui v0, 0x8A
    lw v0, -0x3968(v0)
    lui v1, 0x8A
    or a0, a1, a0
    beqz v0, L00532900
    sw a0, -0x36CC(v1)
    lui a0, 0x8A
    jal func_00523300
    addiu a0, a0, -0x1270
    nop
L00532900:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    addiu a1, zero, 0x2
    andi v1, v0, 0x1F
    beq v1, a1, L00532988
    nop
    addiu v0, zero, 0x3
    beq v1, v0, L00532970
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L00532960
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L00532948
    nop
    b L00532998
    nop
    nop
L00532948:
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s2, zero
    b L00532998
    nop
    nop
L00532960:
    jal func_0051E640
    daddu a0, s2, zero
    b L00532998
    nop
L00532970:
    daddu a1, v0, zero
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s2, zero
    b L00532998
    nop
L00532988:
    daddu a0, s2, zero
    jal func_0051E640
    addiu a1, zero, 0x3
    nop
L00532998:
    lui v0, 0x8A
    lw a0, -0x3770(v0)
    lw v1, 0x0(a0)
    lui v0, 0xFF
    and v0, v1, v0
    beqz v0, L005329D0
    nop
    lw v1, 0x20(s0)
    lw v0, 0x24(s4)
    sll v1, v1, 3
    jal func_0052F940
    addu a1, v0, v1
    b L005329D8
    nop
L005329D0:
    jal func_00523060
    nop
L005329D8:
    lui v1, 0x8A
    lw v1, -0x3754(v1)
    bnez v1, L00532A00
    nop
    lui a0, 0x8A
    lui v1, 0x8A
    lw a0, -0x377C(a0)
    addiu s0, s0, 0x24
    addiu a0, a0, 0x1
    sw a0, -0x377C(v1)
L00532A00:
    lui v1, 0x8A
    lw a0, -0x377C(v1)
    lw v1, 0x4(s3)
    slt v1, a0, v1
    bnel v1, zero, L0053281C
    lw v1, 0x10(s0)
L00532A18:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

