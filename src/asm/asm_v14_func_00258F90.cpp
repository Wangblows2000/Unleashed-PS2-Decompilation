/* ASM FALLBACK: contains ldl/ldr unaligned struct load that C does not reproduce */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void func_001F4400(void);
extern "C" void SquirrelObject_Construct(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_002592D0(void);
extern "C" void func_00259BC0(void);
extern "C" void func_0030AA90(void);
extern "C" void func_00539830(void);
extern "C" void func_006819D8(void);
extern "C" void func_00681AF0(void);
#pragma schedule off
extern "C" asm void func_00258F90(void) {
    addiu sp, sp, -0x120
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t0, zero
    sq s6, 0x60(sp)
    daddu s7, a3, zero
    sq s5, 0x50(sp)
    daddu s6, a1, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    lui a2, 0x7D
    daddu s0, t1, zero
    daddu s1, a0, zero
    daddu a1, s2, zero
    jal func_00259BC0
    addiu a2, a2, -0x6008
    beql v0, zero, L00259290
    ld ra, 0x90(sp)
    jal SquirrelObject_Construct
    addiu a0, sp, 0x110
    jal SquirrelObject_Construct
    addiu a0, sp, 0x100
    lui a2, 0x7D
    daddu a0, s1, zero
    daddu a1, s2, zero
    addiu a2, a2, -0x6060
    jal func_00259BC0
    daddiu s4, zero, 0x1
    beqz v0, L002590BC
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xE0
    daddu a1, s2, zero
    jal func_001F5340
    addiu a2, a2, -0x6060
    addiu a0, sp, 0x110
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xE0
    addiu a0, sp, 0xE0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x110
    jal func_00259BC0
    addiu a2, a2, -0x6110
    beqz v0, L002590BC
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x110
    jal func_001F5340
    addiu a2, a2, -0x6110
    ldr a1, 0xD4(sp)
    ldl a1, 0xDB(sp)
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
    andi s3, v0, 0xFF
    addiu a0, sp, 0xD0
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    andi s4, s3, 0xFF
L002590BC:
    lui a2, 0x7D
    daddu a1, s2, zero
    addiu a0, sp, 0xC0
    jal func_001F5340
    addiu a2, a2, -0x6008
    addiu a0, sp, 0x110
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xC0
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal SqObject_GetSize
    addiu a0, sp, 0x110
    beqz s0, L00259130
    daddu s5, v0, zero
    sll v0, s5, 1
    sw s5, 0xA4(s0)
    addu v0, v0, s5
    sll v0, v0, 2
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x26
    daddu a0, v0, zero
    addiu a1, a1, -0x6D40
    daddu a2, zero, zero
    addiu a3, zero, 0xC
    jal func_00539830
    daddu t0, s5, zero
    sw v0, 0x90(s0)
L00259130:
    b L00259268
    daddu s3, zero, zero
L00259138:
    addiu a1, sp, 0x110
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    addiu a0, sp, 0x100
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xB0
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA0
    jal func_0030AA90
    addiu a1, sp, 0x100
    lw a3, 0xA0(sp)
    lui a2, 0x7D
    lbu v1, 0xA4(sp)
    daddu a0, s1, zero
    lw v0, 0xA8(sp)
    addiu a1, sp, 0x100
    addiu a2, a2, -0x5FF8
    sw a3, 0xF0(sp)
    sb v1, 0xF4(sp)
    jal func_00259BC0
    sw v0, 0xF8(sp)
    bnez v0, L002591A0
    nop
    sw zero, 0xF0(sp)
L002591A0:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x100
    jal func_00259BC0
    addiu a2, a2, -0x6110
    bnez v0, L002591C0
    nop
    sb s4, 0xF4(sp)
L002591C0:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x100
    jal func_00259BC0
    addiu a2, a2, -0x60C8
    lbu v0, 0x30(s1)
    bnez v0, L002591E4
    nop
    sb zero, 0xF4(sp)
L002591E4:
    bnel s0, zero, L0025920C
    sll v0, s3, 1
    daddu a0, s1, zero
    daddu a1, s6, zero
    daddu a2, s7, zero
    daddu a3, fp, zero
    jal func_002592D0
    addiu t0, sp, 0xF0
    b L00259268
    addiu s3, s3, 0x1
L0025920C:
    lw v1, 0x90(s0)
    addu a0, v0, s3
    lw v0, 0xF0(sp)
    sll s2, a0, 2
    addu v1, v1, s2
    sw v0, 0x0(v1)
    lbu v0, 0xF4(sp)
    sb v0, 0x4(v1)
    lw v0, 0xF8(sp)
    sw v0, 0x8(v1)
    jal func_00681AF0
    lw a0, 0xF8(sp)
    jal func_000D6BE0
    addiu a0, v0, 0x1
    lw v1, 0x90(s0)
    addu v1, v1, s2
    sw v0, 0x8(v1)
    lw v0, 0x90(s0)
    addu v0, v0, s2
    lw a0, 0x8(v0)
    jal func_006819D8
    lw a1, 0xF8(sp)
    addiu s3, s3, 0x1
L00259268:
    slt v0, s3, s5
    bnel v0, zero, L00259138
    addiu a0, sp, 0xB0
    addiu a0, sp, 0x100
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x90(sp)
L00259290:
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
    addiu sp, sp, 0x120
}
#pragma schedule on

