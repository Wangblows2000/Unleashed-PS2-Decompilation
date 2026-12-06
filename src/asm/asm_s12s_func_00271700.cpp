/* ASM FALLBACK: 4 C attempts did not reproduce the original (best 140/319 words; branch polarity in state 3) */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F9760(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C400(void);
extern "C" void func_0024ECA0(void);
extern "C" void func_00250BC0(void);
extern "C" void func_002676B0(void);
extern "C" void func_002745C0(void);
extern "C" void Message_MsgPlayCSD_MakeSharedPtr_2(void);
extern "C" void func_002F89E0(void);
extern "C" void func_003D3890(void);
extern "C" void func_00518920(void);
extern "C" void func_005189C0(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_00271700(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, zero, zero
    swc1 $f20, 0x0(sp)
    lw a0, 0x8(a0)
    bnez a0, L002717C8
    daddu s0, zero, zero
    addiu v0, a0, 0x1
    sw v0, 0x8(s3)
    daddu a0, s2, zero
    sw zero, 0x24(s3)
    sw zero, 0x20(s3)
    sw zero, 0x14(s3)
    sb zero, 0x52(s3)
    jal func_0024C400
    sw zero, 0x1AC(s3)
    addiu v1, zero, 0x28
    beql v0, v1, L002717A0
    addiu v0, zero, 0x1
    addiu v1, zero, 0x26
    beq v0, v1, L0027179C
    nop
    addiu a1, zero, 0x27
    beq v0, a1, L0027179C
    nop
    addiu v1, zero, 0x25
    beq v0, v1, L0027179C
    nop
    daddu a0, s2, zero
    daddu a2, zero, zero
    jal func_0024BF30
    nop
L0027179C:
    addiu v0, zero, 0x1
L002717A0:
    daddu a0, s2, zero
    jal func_00250BC0
    sb v0, 0x47(s3)
    lw v1, 0x18(s3)
    addiu v0, zero, 0x1
    bnel v1, v0, L00271A1C
    lui v0, 0x4000
    lui v0, 0x3F80
    b L00271A18
    sw v0, 0x24(s3)
L002717C8:
    addiu v1, zero, 0x1
    bnel a0, v1, L00271920
    addiu v0, zero, 0x2
    lwc1 $f2, 0x3E0(s2)
    lui v0, 0x4000
    lwc1 $f1, 0x24(s3)
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1t L00271A18
    swc1 $f1, 0x24(s3)
    lw v0, 0x8(s3)
    addiu v0, v0, 0x1
    sw v0, 0x8(s3)
    sw zero, 0x24(s3)
    lw v0, 0x18(s3)
    bnez v0, L00271A18
    nop
    lw v1, -0x5028(gp)
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, sp, 0x88
    addiu a1, a1, -0x57A8
    addiu a2, a2, -0x57A0
    lw v0, 0x164(v1)
    addiu v0, v0, -0x1
    jal Message_MsgPlayCSD_MakeSharedPtr_2
    sw v0, 0x164(v1)
    lw v1, 0x88(sp)
    lw v0, 0x8C(sp)
    sw v1, 0x80(sp)
    beqz v0, L00271860
    sw v0, 0x84(sp)
    lw v1, 0x84(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00271860:
    lw v0, -0x5028(gp)
    lui a1, 0x7D
    addiu a0, s2, 0x20
    addiu a1, a1, -0x57D0
    addiu a2, zero, 0x1854
    lw a3, 0x17C(v0)
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x80
    lw s4, 0x84(sp)
    beql s4, zero, L002718D0
    lw s4, 0x8C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002718CC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002718CC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002718CC:
    lw s4, 0x8C(sp)
L002718D0:
    beqz s4, L00271A18
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00271A18
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00271A18
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
    b L00271A18
    nop
L00271920:
    bnel a0, v0, L00271970
    addiu v0, zero, 0x3
    lwc1 $f2, 0x3E0(s2)
    lui v0, 0x4040
    lwc1 $f1, 0x24(s3)
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1t L00271968
    swc1 $f1, 0x24(s3)
    lw v1, 0x8(s3)
    lui v0, 0x12
    ori a1, v0, 0x3A9
    daddu a0, s2, zero
    addiu v0, v1, 0x1
    jal func_0024ADA0
    sw v0, 0x8(s3)
L00271968:
    b L00271A18
    addiu s1, zero, 0x1
L00271970:
    bnel a0, v0, L002719CC
    daddu s1, v1, zero
    jal func_0024C400
    daddu a0, s2, zero
    addiu v1, zero, 0x26
    beql v0, v1, L002719A8
    daddu a0, s2, zero
    addiu v1, zero, 0x25
    daddu a0, s2, zero
    addiu a1, zero, 0xA6
    jal func_0024BF30
    daddu a2, zero, zero
    b L002719B8
    lw v0, 0x8(s3)
L002719A8:
    addiu a1, zero, 0xA7
    jal func_0024BF30
    daddu a2, zero, zero
    lw v0, 0x8(s3)
L002719B8:
    addiu s1, zero, 0x1
    addiu v0, v0, 0x1
    sw v0, 0x8(s3)
    b L00271A18
    sw zero, 0x24(s3)
L002719CC:
    daddu s0, v1, zero
    jal func_0024C300
    daddu a0, s2, zero
    beqz v0, L00271A18
    nop
    jal func_0024ECA0
    daddu a0, s2, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s2, zero
    lwc1 $f12, -0x7C48(gp)
    daddu a0, s3, zero
    jal func_002745C0
    sw zero, 0x144(s3)
    daddu v1, s0, zero
    sb v1, 0x381(s2)
    b L00271BD8
    sb zero, 0x47(s3)
L00271A18:
    lui v0, 0x4000
L00271A1C:
    sw zero, 0x140(s3)
    mtc1 v0, $f12
    jal func_002F89E0
    sw zero, 0x148(s3)
    beqz s1, L00271BC8
    nop
    lwc1 $f2, 0x3E0(s2)
    lwc1 $f1, 0x1AC(s3)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L00271BC8
    swc1 $f1, 0x1AC(s3)
    jal func_00680488
    nop
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    lui v0, 0x3000
    mtc1 v0, $f0
    nop
    mul.s $f2, $f0, $f1
    lwc1 $f1, -0x7C48(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f1, $f2
    jal func_00680488
    swc1 $f0, 0x1AC(s3)
    mtc1 v0, $f0
    lui v1, 0x4000
    cvt.s.w $f1, $f0
    lui a0, 0x3000
    lui v0, 0x4040
    mtc1 a0, $f0
    nop
    mul.s $f3, $f0, $f1
    mtc1 v0, $f1
    mtc1 zero, $f0
    mtc1 v1, $f2
    adda.s $f0, $f1
    jal func_00680488
    madd.s $f20, $f2, $f3
    mtc1 v0, $f2
    lui v1, 0x3000
    cvt.s.w $f2, $f2
    mtc1 v1, $f1
    nop
    mul.s $f1, $f1, $f2
    lui v1, 0x4780
    mtc1 v1, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 s1, $f0
    jal func_001EF220
    daddu a0, s2, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x7C(sp)
    jal func_00518920
    daddu a0, s1, zero
    lwc1 $f2, 0x70(sp)
    daddu a0, s1, zero
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f0, $f20, $f0
    jal func_005189C0
    swc1 $f0, 0x70(sp)
    lwc1 $f2, 0x78(sp)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f0, $f20, $f0
    jal func_00680488
    swc1 $f0, 0x78(sp)
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x4300
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_00518920
    mult a0, s1, v0
    lui v0, 0x3F00
    addiu a0, zero, 0x1
    mtc1 v0, $f2
    addiu a1, sp, 0x70
    add.s $f0, $f2, $f0
    lwc1 $f1, 0x74(sp)
    add.s $f0, $f1, $f0
    jal func_003D3890
    swc1 $f0, 0x74(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
L00271BC8:
    beql s0, zero, L00271BD8
    sb zero, 0x52(s3)
    addiu v1, zero, 0x1
    sb v1, 0x52(s3)
L00271BD8:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

