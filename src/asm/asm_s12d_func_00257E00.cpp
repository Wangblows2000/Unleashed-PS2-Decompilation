/* ASM FALLBACK: no C attempt: ldl/ldr unaligned by-value struct loads */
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
extern "C" void func_00258210(void);
extern "C" void func_00259BC0(void);
extern "C" void func_0030A8D0(void);
extern "C" void func_00539830(void);
extern "C" void func_006819D8(void);
extern "C" void func_00681AF0(void);
#pragma schedule off
extern "C" asm void func_00257E00(void) {
    addiu sp, sp, -0x150
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a3, zero
    sq s6, 0x60(sp)
    daddu s7, a1, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    lui a2, 0x7D
    sw t0, 0xAC(sp)
    daddu s0, t1, zero
    daddu s1, a0, zero
    daddu a1, s2, zero
    jal func_00259BC0
    addiu a2, a2, -0x6128
    beql v0, zero, L002581CC
    ld ra, 0x90(sp)
    jal SquirrelObject_Construct
    addiu a0, sp, 0x138
    jal SquirrelObject_Construct
    addiu a0, sp, 0x128
    lui a2, 0x7D
    daddu a0, s1, zero
    daddu a1, s2, zero
    addiu a2, a2, -0x6120
    daddiu s4, zero, 0x1
    jal func_00259BC0
    daddu s6, zero, zero
    beqz v0, L00257FA0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x118
    daddu a1, s2, zero
    jal func_001F5340
    addiu a2, a2, -0x6120
    addiu a0, sp, 0x138
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x118
    addiu a0, sp, 0x118
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x6110
    beqz v0, L00257F30
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x108
    addiu a1, sp, 0x138
    jal func_001F5340
    addiu a2, a2, -0x6110
    ldr a1, 0x10C(sp)
    ldl a1, 0x113(sp)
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
    addiu a0, sp, 0x108
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    andi s4, s3, 0xFF
L00257F30:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x138
    jal func_00259BC0
    addiu a2, a2, -0x6100
    beqz v0, L00257FA0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xF8
    addiu a1, sp, 0x138
    jal func_001F5340
    addiu a2, a2, -0x6100
    ldr a1, 0xFC(sp)
    ldl a1, 0x103(sp)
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
    addiu a0, sp, 0xF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00257FA0:
    lui a2, 0x7D
    daddu a1, s2, zero
    addiu a0, sp, 0xE8
    jal func_001F5340
    addiu a2, a2, -0x6128
    addiu a0, sp, 0x138
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xE8
    addiu a0, sp, 0xE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal SqObject_GetSize
    addiu a0, sp, 0x138
    beqz s0, L0025800C
    daddu s5, v0, zero
    sll v0, s5, 4
    sw s5, 0x98(s0)
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x26
    daddu a0, v0, zero
    addiu a1, a1, -0x7E00
    daddu a2, zero, zero
    addiu a3, zero, 0x10
    jal func_00539830
    daddu t0, s5, zero
    sw v0, 0x80(s0)
L0025800C:
    b L002581A4
    daddu s3, zero, zero
L00258014:
    addiu a1, sp, 0x138
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    addiu a0, sp, 0x128
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xD8
    addiu a0, sp, 0xD8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_0030A8D0
    addiu a1, sp, 0x128
    lbu v1, 0xB0(sp)
    lwc1 $f0, 0xB4(sp)
    lbu v0, 0xB1(sp)
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x128
    sb v1, 0xC0(sp)
    addiu a2, a2, -0x60E8
    sb v0, 0xC1(sp)
    swc1 $f0, 0xC4(sp)
    lw v1, 0xB8(sp)
    lw v0, 0xBC(sp)
    sw v1, 0xC8(sp)
    jal func_00259BC0
    sw v0, 0xCC(sp)
    bnez v0, L00258090
    nop
    addiu v0, zero, 0x1
    sb v0, 0xC0(sp)
L00258090:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x128
    jal func_00259BC0
    addiu a2, a2, -0x6110
    bnez v0, L002580B0
    nop
    sb s4, 0xC1(sp)
L002580B0:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x128
    jal func_00259BC0
    addiu a2, a2, -0x60E0
    bnez v0, L002580D4
    nop
    lui v0, 0x4040
    sw v0, 0xC4(sp)
L002580D4:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x128
    jal func_00259BC0
    addiu a2, a2, -0x60D8
    bnez v0, L002580F4
    nop
    sw s6, 0xC8(sp)
L002580F4:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x128
    jal func_00259BC0
    addiu a2, a2, -0x60C8
    lbu v0, 0x30(s1)
    bnez v0, L00258118
    nop
    sb zero, 0xC1(sp)
L00258118:
    bnel s0, zero, L00258140
    lw v1, 0x80(s0)
    lw a3, 0xAC(sp)
    daddu a0, s1, zero
    daddu a1, s7, zero
    daddu a2, fp, zero
    jal func_00258210
    addiu t0, sp, 0xC0
    b L002581A4
    addiu s3, s3, 0x1
L00258140:
    sll s2, s3, 4
    lbu v0, 0xC0(sp)
    addu v1, v1, s2
    sb v0, 0x0(v1)
    lbu v0, 0xC1(sp)
    sb v0, 0x1(v1)
    lwc1 $f0, 0xC4(sp)
    swc1 $f0, 0x4(v1)
    lw v0, 0xC8(sp)
    sw v0, 0x8(v1)
    lw v0, 0xCC(sp)
    sw v0, 0xC(v1)
    jal func_00681AF0
    lw a0, 0xCC(sp)
    jal func_000D6BE0
    addiu a0, v0, 0x1
    lw v1, 0x80(s0)
    addu v1, v1, s2
    sw v0, 0xC(v1)
    lw v0, 0x80(s0)
    addu v0, v0, s2
    lw a0, 0xC(v0)
    jal func_006819D8
    lw a1, 0xCC(sp)
    addiu s3, s3, 0x1
L002581A4:
    slt v0, s3, s5
    bnel v0, zero, L00258014
    addiu a0, sp, 0xD8
    addiu a0, sp, 0x128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x138
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x90(sp)
L002581CC:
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
    addiu sp, sp, 0x150
}
#pragma schedule on

