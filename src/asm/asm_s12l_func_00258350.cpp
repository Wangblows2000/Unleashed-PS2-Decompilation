/* ASM FALLBACK: no C attempt: ldl/ldr unaligned doubleword loads */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void func_001F4400(void);
extern "C" void sq_getinteger_Wrapper5(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_002587D0(void);
extern "C" void func_00259BC0(void);
extern "C" void func_0030A7D0(void);
extern "C" void func_00539830(void);
extern "C" void func_006819D8(void);
extern "C" void func_00681AF0(void);
#pragma schedule off
extern "C" asm void func_00258350(void) {
    addiu sp, sp, -0x160
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a3, zero
    sq s6, 0x60(sp)
    daddu s7, a1, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, t1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a2, zero
    sw t0, 0xAC(sp)
    lui a2, 0x7D
    daddu a1, s0, zero
    jal func_00259BC0
    addiu a2, a2, -0x60C0
    beql v0, zero, L0025878C
    ld ra, 0x90(sp)
    jal SquirrelObject_Construct
    addiu a0, sp, 0x148
    jal SquirrelObject_Construct
    addiu a0, sp, 0x138
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s0, zero
    addiu a2, a2, -0x60B0
    daddiu s5, zero, 0x1
    jal func_00259BC0
    daddu s6, zero, zero
    beqz v0, L002584F0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x128
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, -0x60B0
    addiu a0, sp, 0x148
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x128
    addiu a0, sp, 0x128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x148
    jal func_00259BC0
    addiu a2, a2, -0x6110
    beqz v0, L00258480
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x118
    addiu a1, sp, 0x148
    jal func_001F5340
    addiu a2, a2, -0x6110
    ldr a1, 0x11C(sp)
    ldl a1, 0x123(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal func_001F4400
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    andi s1, v0, 0xFF
    addiu a0, sp, 0x118
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    andi s5, s1, 0xFF
L00258480:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x148
    jal func_00259BC0
    addiu a2, a2, -0x6100
    beqz v0, L002584F0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x108
    addiu a1, sp, 0x148
    jal func_001F5340
    addiu a2, a2, -0x6100
    ldr a1, 0x10C(sp)
    ldl a1, 0x113(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper5
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s6, v0, zero
    addiu a0, sp, 0x108
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L002584F0:
    lui a2, 0x7D
    daddu a1, s0, zero
    addiu a0, sp, 0xF8
    jal func_001F5340
    addiu a2, a2, -0x60C0
    addiu a0, sp, 0x148
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xF8
    addiu a0, sp, 0xF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal SqObject_GetSize
    addiu a0, sp, 0x148
    beqz s3, L00258564
    daddu s2, v0, zero
    sll v0, s2, 1
    sw s2, 0x9C(s3)
    addu v0, v0, s2
    sll v0, v0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x26
    daddu a0, v0, zero
    addiu a1, a1, -0x7840
    daddu a2, zero, zero
    addiu a3, zero, 0x18
    jal func_00539830
    daddu t0, s2, zero
    sw v0, 0x84(s3)
L00258564:
    b L00258764
    daddu s1, zero, zero
L0025856C:
    addiu a1, sp, 0x148
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    addiu a0, sp, 0x138
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xE8
    addiu a0, sp, 0xE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_0030A7D0
    addiu a1, sp, 0x138
    lw v0, 0xB4(sp)
    lwc1 $f0, 0xB8(sp)
    lbu v1, 0xB0(sp)
    lui a2, 0x7D
    lw a3, 0xBC(sp)
    daddu a0, s4, zero
    sw v0, 0xD4(sp)
    addiu a1, sp, 0x138
    lbu v0, 0xC1(sp)
    addiu a2, a2, -0x6110
    sb v1, 0xD0(sp)
    swc1 $f0, 0xD8(sp)
    lbu v1, 0xC0(sp)
    sb v0, 0xE1(sp)
    lw v0, 0xC4(sp)
    sw a3, 0xDC(sp)
    sb v1, 0xE0(sp)
    jal func_00259BC0
    sw v0, 0xE4(sp)
    bnez v0, L002585F4
    nop
    sb s5, 0xD0(sp)
L002585F4:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x6098
    bnez v0, L00258618
    nop
    addiu v0, zero, 0x3
    sw v0, 0xD4(sp)
L00258618:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x6090
    bnez v0, L0025863C
    nop
    lwc1 $f0, -0x7BD4(gp)
    swc1 $f0, 0xD8(sp)
L0025863C:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x60E8
    bnez v0, L0025865C
    nop
    sb zero, 0xE0(sp)
L0025865C:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x6088
    bnez v0, L0025867C
    nop
    sb zero, 0xE1(sp)
L0025867C:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x60D8
    bnez v0, L0025869C
    nop
    sw s6, 0xE4(sp)
L0025869C:
    lui a2, 0x7D
    daddu a0, s4, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x60C8
    lbu v0, 0x30(s4)
    bnez v0, L002586C0
    nop
    sb zero, 0xD0(sp)
L002586C0:
    bnel s3, zero, L002586E8
    sll v0, s1, 1
    lw a3, 0xAC(sp)
    daddu a0, s4, zero
    daddu a1, s7, zero
    daddu a2, fp, zero
    jal func_002587D0
    addiu t0, sp, 0xD0
    b L00258764
    addiu s1, s1, 0x1
L002586E8:
    lw v1, 0x84(s3)
    addu a0, v0, s1
    lbu v0, 0xD0(sp)
    sll s0, a0, 3
    addu v1, v1, s0
    sb v0, 0x0(v1)
    lw v0, 0xD4(sp)
    sw v0, 0x4(v1)
    lwc1 $f0, 0xD8(sp)
    swc1 $f0, 0x8(v1)
    lw v0, 0xDC(sp)
    sw v0, 0xC(v1)
    lbu v0, 0xE0(sp)
    sb v0, 0x10(v1)
    lbu v0, 0xE1(sp)
    sb v0, 0x11(v1)
    lw v0, 0xE4(sp)
    sw v0, 0x14(v1)
    jal func_00681AF0
    lw a0, 0xDC(sp)
    jal func_000D6BE0
    addiu a0, v0, 0x1
    lw v1, 0x84(s3)
    addu v1, v1, s0
    sw v0, 0xC(v1)
    lw v0, 0x84(s3)
    addu v0, v0, s0
    lw a0, 0xC(v0)
    jal func_006819D8
    lw a1, 0xDC(sp)
    addiu s1, s1, 0x1
L00258764:
    slt v0, s1, s2
    bnel v0, zero, L0025856C
    addiu a0, sp, 0xE8
    addiu a0, sp, 0x138
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x148
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x90(sp)
L0025878C:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

