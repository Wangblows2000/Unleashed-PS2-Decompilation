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
extern "C" void func_00258E50(void);
extern "C" void func_00259BC0(void);
extern "C" void func_0030A990(void);
extern "C" void func_00539830(void);
extern "C" void func_006819D8(void);
extern "C" void func_00681AF0(void);
#pragma schedule off
extern "C" asm void func_00258910(void) {
    addiu sp, sp, -0x180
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
    addiu a2, a2, -0x6078
    beql v0, zero, L00258DE8
    ld ra, 0x90(sp)
    jal SquirrelObject_Construct
    addiu a0, sp, 0x168
    jal SquirrelObject_Construct
    addiu a0, sp, 0x158
    lui a2, 0x7D
    daddu a0, s1, zero
    daddu a1, s2, zero
    addiu a2, a2, -0x6060
    daddiu s4, zero, 0x1
    jal func_00259BC0
    daddu s6, zero, zero
    beqz v0, L00258AB0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x148
    daddu a1, s2, zero
    jal func_001F5340
    addiu a2, a2, -0x6050
    addiu a0, sp, 0x168
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x148
    addiu a0, sp, 0x148
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x168
    jal func_00259BC0
    addiu a2, a2, -0x6110
    beqz v0, L00258A40
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x138
    addiu a1, sp, 0x168
    jal func_001F5340
    addiu a2, a2, -0x6110
    ldr a1, 0x13C(sp)
    ldl a1, 0x143(sp)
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
    addiu a0, sp, 0x138
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    andi s4, s3, 0xFF
L00258A40:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x168
    jal func_00259BC0
    addiu a2, a2, -0x6100
    beqz v0, L00258AB0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x128
    addiu a1, sp, 0x168
    jal func_001F5340
    addiu a2, a2, -0x6100
    ldr a1, 0x12C(sp)
    ldl a1, 0x133(sp)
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
    addiu a0, sp, 0x128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00258AB0:
    lui a2, 0x7D
    daddu a1, s2, zero
    addiu a0, sp, 0x118
    jal func_001F5340
    addiu a2, a2, -0x6078
    addiu a0, sp, 0x168
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x118
    addiu a0, sp, 0x118
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal SqObject_GetSize
    addiu a0, sp, 0x168
    beqz s0, L00258B50
    daddu s5, v0, zero
    sll v0, s5, 1
    sw s5, 0xA0(s0)
    addu v0, v0, s5
    sll v0, v0, 3
    addiu s2, v0, 0x10
    jal func_000D6BE0
    daddu a0, s2, zero
    lui a1, 0x26
    daddu a0, v0, zero
    addiu a1, a1, -0x71C0
    daddu a2, zero, zero
    addiu a3, zero, 0x18
    jal func_00539830
    daddu t0, s5, zero
    daddu a0, s2, zero
    jal func_000D6BE0
    sw v0, 0x88(s0)
    lui a1, 0x26
    daddu a0, v0, zero
    addiu a1, a1, -0x71E0
    daddu a2, zero, zero
    addiu a3, zero, 0x18
    jal func_00539830
    daddu t0, s5, zero
    sw v0, 0x8C(s0)
L00258B50:
    b L00258DC0
    daddu s3, zero, zero
L00258B58:
    addiu a1, sp, 0x168
    jal SquirrelObject_GetValueInt
    daddu a2, s3, zero
    addiu a0, sp, 0x158
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x108
    addiu a0, sp, 0x108
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_0030A990
    addiu a1, sp, 0x158
    lw v0, 0xB4(sp)
    lwc1 $f2, 0xB8(sp)
    lbu a3, 0xB0(sp)
    lwc1 $f1, 0xBC(sp)
    lbu v1, 0xB1(sp)
    lwc1 $f0, 0xC0(sp)
    sw v0, 0xF4(sp)
    lui a2, 0x7D
    lw v0, 0xC4(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    addiu a2, a2, -0x6110
    sb a3, 0xF0(sp)
    swc1 $f2, 0xF8(sp)
    sb v1, 0xF1(sp)
    swc1 $f1, 0xFC(sp)
    swc1 $f0, 0x100(sp)
    jal func_00259BC0
    sw v0, 0x104(sp)
    bnez v0, L00258BE0
    nop
    sb s4, 0xF0(sp)
L00258BE0:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    jal func_00259BC0
    addiu a2, a2, -0x60E8
    bnez v0, L00258C00
    nop
    sb zero, 0xF1(sp)
L00258C00:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    jal func_00259BC0
    addiu a2, a2, -0x60D8
    bnez v0, L00258C20
    nop
    sw s6, 0x104(sp)
L00258C20:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    jal func_00259BC0
    addiu a2, a2, -0x60C8
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    addiu a2, a2, -0x6038
    sb zero, 0xD0(sp)
    sw zero, 0xD4(sp)
    sb zero, 0xD8(sp)
    sw zero, 0xDC(sp)
    sb zero, 0xE0(sp)
    jal func_00259BC0
    sw zero, 0xE4(sp)
    beqz v0, L00258C78
    nop
    lwc1 $f0, 0xF8(sp)
    addiu v0, zero, 0x1
    sb v0, 0xD0(sp)
    swc1 $f0, 0xD4(sp)
L00258C78:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    jal func_00259BC0
    addiu a2, a2, -0x6028
    beqz v0, L00258CA4
    nop
    lwc1 $f0, 0xFC(sp)
    addiu v0, zero, 0x1
    sb v0, 0xD8(sp)
    swc1 $f0, 0xDC(sp)
L00258CA4:
    lui a2, 0x7D
    daddu a0, s1, zero
    addiu a1, sp, 0x158
    jal func_00259BC0
    addiu a2, a2, -0x6018
    beql v0, zero, L00258CD4
    lbu v0, 0x30(s1)
    lwc1 $f0, 0x100(sp)
    addiu v0, zero, 0x1
    sb v0, 0xE0(sp)
    swc1 $f0, 0xE4(sp)
    lbu v0, 0x30(s1)
L00258CD4:
    bnez v0, L00258CE0
    nop
    sb zero, 0xF0(sp)
L00258CE0:
    bnel s0, zero, L00258D0C
    sll v0, s3, 1
    lw a3, 0xAC(sp)
    daddu a0, s1, zero
    daddu a1, s7, zero
    daddu a2, fp, zero
    addiu t0, sp, 0xF0
    jal func_00258E50
    addiu t1, sp, 0xD0
    b L00258DC0
    addiu s3, s3, 0x1
L00258D0C:
    lw v1, 0x8C(s0)
    addu a0, v0, s3
    lbu v0, 0xD0(sp)
    sll s2, a0, 3
    addu v1, v1, s2
    sb v0, 0x0(v1)
    lwc1 $f0, 0xD4(sp)
    swc1 $f0, 0x4(v1)
    lbu v0, 0xD8(sp)
    sb v0, 0x8(v1)
    lwc1 $f0, 0xDC(sp)
    swc1 $f0, 0xC(v1)
    lbu v0, 0xE0(sp)
    sb v0, 0x10(v1)
    lwc1 $f0, 0xE4(sp)
    swc1 $f0, 0x14(v1)
    lw v1, 0x88(s0)
    lbu v0, 0xF0(sp)
    addu v1, v1, s2
    sb v0, 0x0(v1)
    lbu v0, 0xF1(sp)
    sb v0, 0x1(v1)
    lw v0, 0xF4(sp)
    sw v0, 0x4(v1)
    lwc1 $f0, 0xF8(sp)
    swc1 $f0, 0x8(v1)
    lwc1 $f0, 0xFC(sp)
    swc1 $f0, 0xC(v1)
    lwc1 $f0, 0x100(sp)
    swc1 $f0, 0x10(v1)
    lw v0, 0x104(sp)
    sw v0, 0x14(v1)
    jal func_00681AF0
    lw a0, 0xF4(sp)
    jal func_000D6BE0
    addiu a0, v0, 0x1
    lw v1, 0x88(s0)
    addu v1, v1, s2
    sw v0, 0x4(v1)
    lw v0, 0x88(s0)
    addu v0, v0, s2
    lw a0, 0x4(v0)
    jal func_006819D8
    lw a1, 0xF4(sp)
    addiu s3, s3, 0x1
L00258DC0:
    slt v0, s3, s5
    bnel v0, zero, L00258B58
    addiu a0, sp, 0x108
    addiu a0, sp, 0x158
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x168
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x90(sp)
L00258DE8:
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
    addiu sp, sp, 0x180
}
#pragma schedule on

